#include "KindleRemote.h"

#include <Arduino.h>
#include <Logging.h>
#include <NimBLEDevice.h>
#include <NimBLEHIDDevice.h>
#include <Preferences.h>

#include <atomic>
#include <memory>
#include <string>

namespace kindleremote {
namespace {

constexpr const char* kLogTag = "KINDLE";

// NVS keys. The Bluetooth bonds themselves live in NimBLE's own store; here we
// only remember which bond is the reader's, so forgetting it leaves the
// page-turner remotes CrossPoint paired alone.
constexpr const char* kPrefsNamespace = "kindleremote";
constexpr const char* kPrefKeySet = "keys";
constexpr const char* kPrefPeerAddr = "peer";
constexpr const char* kPrefPeerType = "peerType";

// Long enough for the Kindle to see the key go down before it comes back up.
constexpr uint32_t kKeyHoldMs = 12;

// HID Information flags: remote wake + normally connectable.
constexpr uint8_t kHidInfoFlags = 0x03;
constexpr uint8_t kHidCountryNone = 0x00;

// Advertisement flags: LE General Discoverable, BR/EDR not supported.
constexpr uint8_t kAdvertisingFlags = 0x06;

constexpr uint16_t kNoConnection = BLE_HS_CONN_HANDLE_NONE;

std::unique_ptr<NimBLEHIDDevice> hid;
NimBLECharacteristic* inputReport = nullptr;

std::atomic<bool> isRunning{false};
std::atomic<bool> isConnected{false};
std::atomic<bool> isEncrypted{false};
std::atomic<uint16_t> connection{kNoConnection};
KeySet currentKeys = KeySet::PageKeys;

void rememberPeer(const NimBLEAddress& address) {
  Preferences prefs;
  if (!prefs.begin(kPrefsNamespace, false)) return;
  prefs.putString(kPrefPeerAddr, address.toString().c_str());
  prefs.putUChar(kPrefPeerType, address.getType());
  prefs.end();
}

// Runs on the NimBLE host task: only atomics and the stack's own calls here.
class ServerCallbacks final : public NimBLEServerCallbacks {
  void onConnect(NimBLEServer*, NimBLEConnInfo& info) override {
    connection = info.getConnHandle();
    isEncrypted = info.isEncrypted();
    isConnected = true;
    LOG_DBG(kLogTag, "reader connected");
  }

  void onDisconnect(NimBLEServer*, NimBLEConnInfo&, int reason) override {
    isConnected = false;
    isEncrypted = false;
    connection = kNoConnection;
    LOG_DBG(kLogTag, "reader disconnected (reason %d)", reason);
    // advertiseOnDisconnect() brings the advertisement back by itself.
  }

  void onAuthenticationComplete(NimBLEConnInfo& info) override {
    isEncrypted = info.isEncrypted();
    if (info.isEncrypted()) {
      rememberPeer(info.getIdAddress());
      LOG_DBG(kLogTag, "paired");
    } else {
      LOG_ERR(kLogTag, "pairing failed");
    }
  }
};

ServerCallbacks serverCallbacks;

KeySet loadKeySet() {
  Preferences prefs;
  if (!prefs.begin(kPrefsNamespace, true)) return KeySet::PageKeys;
  const uint8_t stored = prefs.getUChar(kPrefKeySet, static_cast<uint8_t>(KeySet::PageKeys));
  prefs.end();
  return keySetFromStored(stored);
}

void setUpHidService(NimBLEServer* server) {
  hid.reset(new NimBLEHIDDevice(server));
  hid->setManufacturer("Xteink Kindle Remote");
  // The Kindle checks the PnP ID: write the exact bytes of KindleClickProtocol.h.
  constexpr auto pnp = pnpId();
  hid->getPnp()->setValue(pnp.data(), pnp.size());
  hid->setHidInfo(kHidCountryNone, kHidInfoFlags);
  hid->setReportMap(const_cast<uint8_t*>(kReportMap), sizeof(kReportMap));
  inputReport = hid->getInputReport(kReportId);
  hid->setBatteryLevel(100);
}

// Built by hand to fit 31 bytes: flags, HID service, the Kindle Click
// manufacturer data and the name (advertisementSize() checks the total).
// The battery service goes in the scan response.
void startAdvertising() {
  NimBLEAdvertising* advertising = NimBLEDevice::getAdvertising();

  NimBLEAdvertisementData data;
  data.setFlags(kAdvertisingFlags);
  data.setCompleteServices(NimBLEUUID(kHidServiceUuid));
  constexpr auto mfg = manufacturerData();
  data.setManufacturerData(mfg.data(), mfg.size());
  data.setName(kDeviceName);
  advertising->setAdvertisementData(data);

  NimBLEAdvertisementData scanResponse;
  scanResponse.setCompleteServices(NimBLEUUID(kBatteryServiceUuid));
  scanResponse.setName(kDeviceName);
  advertising->setScanResponseData(scanResponse);
  advertising->enableScanResponse(true);

  advertising->start();
}

void sendReport(const Report& report) {
  inputReport->setValue(report.data(), report.size());
  inputReport->notify();
}

}  // namespace

bool start() {
  if (isRunning) return true;
  const uint32_t heapBefore = ESP.getFreeHeap();
  currentKeys = loadKeySet();

  if (!NimBLEDevice::init(kDeviceName)) {
    LOG_ERR(kLogTag, "Bluetooth did not start (free heap %u)", static_cast<unsigned>(heapBefore));
    NimBLEDevice::deinit(true);
    return false;
  }

  // "Just Works" pairing with bonding and secure connections: the remote has
  // no screen-to-screen code to confirm, exactly like a Kindle Click.
  NimBLEDevice::setSecurityAuth(true, false, true);
  NimBLEDevice::setSecurityIOCap(BLE_HS_IO_NO_INPUT_OUTPUT);

  NimBLEServer* server = NimBLEDevice::createServer();
  server->setCallbacks(&serverCallbacks, false);
  server->advertiseOnDisconnect(true);
  setUpHidService(server);
  server->start();
  startAdvertising();

  isRunning = true;
  LOG_DBG(kLogTag, "advertising as \"%s\", heap %u -> %u", kDeviceName, static_cast<unsigned>(heapBefore),
          static_cast<unsigned>(ESP.getFreeHeap()));
  return true;
}

void stop() {
  if (!isRunning) return;
  isRunning = false;
  inputReport = nullptr;
  hid.reset();
  NimBLEDevice::deinit(true);
  isConnected = false;
  isEncrypted = false;
  connection = kNoConnection;
  LOG_DBG(kLogTag, "Bluetooth stopped, free heap %u", static_cast<unsigned>(ESP.getFreeHeap()));
}

bool running() { return isRunning; }

Link link() { return linkFor(isRunning, isConnected, isEncrypted); }

void turn(const Turn turn) {
  if (!isRunning || !isConnected || inputReport == nullptr) return;
  sendReport(keyDownReport(keyFor(currentKeys, turn)));
  delay(kKeyHoldMs);
  sendReport(keysUpReport());
}

KeySet keySet() { return currentKeys; }

void setKeySet(const KeySet set) {
  currentKeys = set;
  Preferences prefs;
  if (!prefs.begin(kPrefsNamespace, false)) return;
  prefs.putUChar(kPrefKeySet, static_cast<uint8_t>(set));
  prefs.end();
}

void forgetPairings() {
  if (!isRunning) return;

  const uint16_t handle = connection;
  if (handle != kNoConnection) {
    NimBLEConnInfo info = NimBLEDevice::getServer()->getPeerInfoByHandle(handle);
    NimBLEDevice::deleteBond(info.getIdAddress());
    NimBLEDevice::getServer()->disconnect(handle);
  }

  Preferences prefs;
  if (prefs.begin(kPrefsNamespace, false)) {
    const String addr = prefs.getString(kPrefPeerAddr, "");
    if (addr.length() > 0) {
      NimBLEDevice::deleteBond(NimBLEAddress(std::string(addr.c_str()), prefs.getUChar(kPrefPeerType, 0)));
    }
    prefs.remove(kPrefPeerAddr);
    prefs.remove(kPrefPeerType);
    prefs.end();
  }
  LOG_DBG(kLogTag, "pairings forgotten");
}

}  // namespace kindleremote
