#pragma once

#include "KindleClickProtocol.h"

// The Xteink as a Bluetooth LE Kindle Click: a HID keyboard peripheral that
// sends Page Down / Page Up. A Kindle with software 5.20.1 or newer pairs with
// it in Settings > Bluetooth; nothing is installed on the Kindle.
//
// The radio belongs to the Kindle Remote screen: start() when it opens, stop()
// when it closes, so CrossPoint's own Bluetooth page turner gets it back.
// Main loop only, except where noted.
namespace kindleremote {

// Starts advertising. False when the Bluetooth stack could not start (for
// example, not enough free memory). Calling it while running does nothing.
bool start();

// Disconnects and frees the Bluetooth stack and its memory.
void stop();

// Safe from any task.
bool running();
Link link();

// Sends one key press and release for the turn. Does nothing unless a reader
// is connected.
void turn(Turn turn);

KeySet keySet();
void setKeySet(KeySet set);  // remembered across restarts

// Drops the current connection and forgets the readers paired with this
// remote. Bonds of other Bluetooth devices (CrossPoint's page-turner remotes)
// are kept.
void forgetPairings();

}  // namespace kindleremote
