# Xteink Kindle Remote

**Turn your Xteink X4 into a page-turn remote for your Kindle.**

[![CI](https://github.com/gfabrizio/xteink-kindle-remote/actions/workflows/ci.yml/badge.svg)](https://github.com/gfabrizio/xteink-kindle-remote/actions/workflows/ci.yml)
[![Latest release](https://img.shields.io/github/v/release/gfabrizio/xteink-kindle-remote?label=firmware)](https://github.com/gfabrizio/xteink-kindle-remote/releases/latest)
[![Downloads](https://img.shields.io/github/downloads/gfabrizio/xteink-kindle-remote/total)](https://github.com/gfabrizio/xteink-kindle-remote/releases)
[![Built on CrossPoint 2.1.0](https://img.shields.io/badge/CrossPoint-2.1.0-1a1a1a)](https://github.com/crosspoint-reader/crosspoint-reader)
[![Kindle jailbreak: not needed](https://img.shields.io/badge/Kindle_jailbreak-not_needed-brightgreen)](#no-jailbreak-nothing-to-install-on-the-kindle)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)
[![Buy Me a Coffee](https://img.shields.io/badge/Buy_me_a_coffee-FFDD00?logo=buymeacoffee&logoColor=black)](https://buymeacoffee.com/gfabrizio)

## Download and install

**[⬇️ Download the firmware (xteink-kindle-remote.bin)](https://github.com/gfabrizio/xteink-kindle-remote/releases/latest/download/xteink-kindle-remote.bin)**

**Xteink already runs CrossPoint** (easiest, no computer cable needed):

1. Download the file above.
2. Copy it to the Xteink's SD card (any folder).
3. On the Xteink: **Settings → System → SD Card Firmware Update**, pick the file.
4. Wait for it to restart. Your books and settings are kept.

**Xteink still on the stock firmware:**

1. Download the file above.
2. On a computer, open <https://crosspointreader.com/#flash-tools> in Chrome or Edge.
3. Connect the Xteink with a USB-C cable, choose your device, click **Custom .bin** and select the file.

> [!WARNING]
> Some Xteink units from third-party stores have USB flashing locked. Read CrossPoint's
> [note on USB-locked devices](https://github.com/crosspoint-reader/crosspoint-reader#usb-locked-devices-xteink-unlocker) **before** you flash.

To go back to plain CrossPoint, install an official CrossPoint `.bin` the same way.

```
 ┌───────────┐   Bluetooth    ┌──────────────────────┐
 │  Xteink   │ ─────────────▶ │        Kindle        │
 │  [◀] [▶]  │  "next page"   │  comics, manga, PDFs │
 └───────────┘                └──────────────────────┘
   in your hand                 on the stand / pillow
```

## Why
Amazon sells a dedicated Bluetooth page turner for that, the **Kindle Click**. **If you already own an Xteink, you
don't need to buy one:** this firmware turns the Xteink into that remote.

- 💸 **Save money**: no extra gadget to buy, charge or lose.
- 🤝 **Your Xteink becomes your Kindle's partner**: read on the Xteink when you're out, use it as the Kindle's remote at home.
- 📚 **Still a full e-reader**: this is CrossPoint with one extra screen. Your books, settings and the rest of CrossPoint stay
  as they are.

## No jailbreak, nothing to install on the Kindle

> [!IMPORTANT]
> **Your Kindle does not need a jailbreak, and you don't install anything on it.**
>
> The Xteink introduces itself to the Kindle as a Kindle Click, Amazon's own Bluetooth page turner, so the Kindle
> pairs with it from its normal **Settings → Bluetooth** menu. Your Kindle's software and Amazon account stay exactly
> as they are.

## What you need

| | |
|---|---|
| **Xteink** | Xteink X4 (tested). The X3 runs the same firmware build but has not been tested yet. |
| **Kindle** | A Kindle that supports the Kindle Click, up to date. See [Compatible Kindles](#compatible-kindles). |
| **Firmware** | [`xteink-kindle-remote.bin`](https://github.com/gfabrizio/xteink-kindle-remote/releases/latest/download/xteink-kindle-remote.bin): CrossPoint 2.1.0 + Kindle Remote. |

## Compatible Kindles

The Kindles that support Amazon's Kindle Click
([list](https://blog.the-ebook-reader.com/2026/10/27/how-to-setup-kindle-click-plus-kindle-compatibility-list/)):

- Kindle 2024 and 2026
- Kindle Paperwhite 2024 and 2026
- Kindle Colorsoft 2024 and 2026 (tested on a Colorsoft)
- Kindle Scribe 2024 Release, Scribe (without Front Light), Scribe 3rd Generation, Scribe Colorsoft
- Reported working, not on Amazon's list: Kindle Scribe 2022

Older Kindles (e.g. Kindle 2022, Paperwhite 11th generation) don't support page-turner remotes.

### Enable it on the Kindle

1. Update the Kindle: **Settings → Device Options → Advanced Options → Update Your Kindle** (if offered).
2. Turn on Bluetooth: **Settings → Wireless → Bluetooth**.
3. Pair as described below. Page-turn button options appear under **Settings → Accessories** once paired.

## Pair it with your Kindle (once)

1. On the Xteink: **Settings → Connectivity → Kindle Remote**. The screen says *Waiting for your Kindle*.
2. On the Kindle: **Settings → Bluetooth → Pair new device**.
3. Pick **Xteink Remote**. No code to type: it pairs like a Kindle Click.
4. The Xteink screen turns black and says **Connected · Ready to turn pages**.

Next time, just open **Kindle Remote** on the Xteink and the Kindle reconnects on its own.

## Use it

Open **Settings → Connectivity → Kindle Remote** and keep that screen open while you read.

| Xteink button | What it does |
|---|---|
| **Right** or **lower side button** | Next page |
| **Left** or **upper side button** | Previous page |
| **Confirm** | Switch the keys sent: *Page Down / Page Up* (Kindle) ↔ *arrow keys* (other readers and apps) |
| **Hold Confirm 3 seconds** | Forget the paired Kindle |
| **Back** | Leave the screen (Bluetooth turns off) |

Good to know:

- Page turns never wait for the e-ink screen: the Xteink only redraws when the connection changes.
- While a Kindle is connected, the Xteink does not fall asleep on its own: a comic page can take a while to read.
  When the Kindle sleeps it drops the link, and the Xteink's normal sleep timer applies again.
- CrossPoint's own **Bluetooth Page Turner** (a remote turning the Xteink's pages) keeps working. The two take turns
  with the radio: Kindle Remote has it while its screen is open.

## Troubleshooting

<details>
<summary><b>The Kindle doesn't list "Xteink Remote"</b></summary>

- Check that your Kindle is on the [compatible list](#compatible-kindles) and up to date.
- Make sure the **Kindle Remote** screen is open on the Xteink. It is only visible while that screen is open.
- Turn the Kindle's Bluetooth off and on again, then search again.
</details>

<details>
<summary><b>It connects, but the pages don't turn</b></summary>

- The status must say **Ready to turn pages**. If it stays on *Pairing...*, forget the device on the Kindle, hold
  **Confirm** for 3 seconds on the Xteink, and pair again.
- Press **Confirm** once to switch the keys. Kindles want *Page Down / Page Up*. Some apps want arrow keys.
</details>

<details>
<summary><b>"Bluetooth is off"</b></summary>

Bluetooth could not start, usually because there was not enough free memory left after a long reading session.
Restart the Xteink and open **Kindle Remote** first.
</details>

<details>
<summary><b>Pair with a different Kindle</b></summary>

Hold **Confirm** for 3 seconds on the Kindle Remote screen. The Xteink forgets the old Kindle (your CrossPoint
page-turner remotes stay paired). Then pair the new Kindle as above.
</details>

## How it works

The Xteink's ESP32-C3 chip has Bluetooth Low Energy. CrossPoint already uses it the other way around, to *receive*
key presses from a remote. Kindle Remote adds the opposite role: the Xteink *becomes* a Bluetooth keyboard (a HID
peripheral) and sends **Page Down** / **Page Up**.

A Kindle only lists remotes that look like Amazon's Kindle Click, so the Xteink advertises the same identity:
Amazon's Bluetooth company ID (`0x0171`) and the Kindle Click's product ID (`0x0443`), in the advertisement and in
the PnP ID characteristic, plus a keyboard report with report ID 1. Every byte of that is in
[`src/kindle_remote/KindleClickProtocol.h`](src/kindle_remote/KindleClickProtocol.h), and the tests check it
against the bytes proven on a real Kindle.

### Project layout

```
src/kindle_remote/
  KindleClickProtocol.h     what the Kindle sees + the screen's button logic (pure C++, unit-tested)
  KindleRemote.{h,cpp}      the Bluetooth keyboard (NimBLE-Arduino)
  KindleRemoteActivity.*    the "Kindle Remote" screen
patches/crosspoint.patch    the only changes to CrossPoint's own files: the menu entry, and
                            turning on NimBLE's peripheral role
i18n/                       screen texts (English, Português do Brasil)
scripts/apply.sh            adds all of the above to a CrossPoint source tree
scripts/build.sh            downloads CrossPoint at CROSSPOINT_VERSION, applies, builds the .bin
test/                       GoogleTest unit tests + translation checks
```

## Build it yourself

You need `git` and [PlatformIO](https://platformio.org/install/cli).

```sh
git clone https://github.com/gfabrizio/xteink-kindle-remote.git
cd xteink-kindle-remote
scripts/build.sh
# → dist/xteink-kindle-remote-<version>-crosspoint-2.1.0.bin
```

The first build takes a while: CrossPoint rebuilds the ESP32 Arduino core with its memory tuning.

**Already have a CrossPoint checkout** (or a fork such as CrossInk or INX)? Add Kindle Remote to it:

```sh
scripts/apply.sh path/to/crosspoint-reader
cd path/to/crosspoint-reader && pio run -e gh_release
```

The patch targets CrossPoint 2.1.0. Forks and other versions may need small adjustments to
`patches/crosspoint.patch`; the files in `src/kindle_remote/` usually work as they are.

## Tests

```sh
cmake -S test -B test/build && cmake --build test/build && ctest --test-dir test/build
python3 -m unittest discover -s test -p 'test_*.py'
```

The tests cover the Kindle identity bytes, the HID report map (read back by a small descriptor parser and checked
against the 10-byte report the firmware sends), the advertisement size, the key sets, the button logic, the
connection states and the translation files. CI runs them in C++17 and C++20 on every push, then builds the
firmware.

## Support the project

If this saved you from buying another gadget, you can buy me a coffee:

[![Buy Me a Coffee](https://img.shields.io/badge/Buy_me_a_coffee-FFDD00?style=for-the-badge&logo=buymeacoffee&logoColor=black)](https://buymeacoffee.com/gfabrizio)

Issues and pull requests are welcome, and so are reports of which Kindle models you tested.

## Credits

- [CrossPoint Reader](https://github.com/crosspoint-reader/crosspoint-reader) (MIT): the firmware this builds on.
  Please consider supporting it too.
- [Open-Kindle-Click-Android](https://github.com/zuyan9/Open-Kindle-Click-Android) (Apache-2.0), based on
  [BLE-HID-Peripheral-for-Android](https://github.com/kshoji/BLE-HID-Peripheral-for-Android): the HID report layout
  of the Kindle Click.
- [Kindlemodding: Kindle Click](https://kindlemodding.org/kindle-hacking/pageturner.html): notes on how the Kindle
  talks to its page turner.
- [NimBLE-Arduino](https://github.com/h2zero/NimBLE-Arduino) (Apache-2.0): the Bluetooth stack.

## License

[MIT](LICENSE). The firmware you download also contains CrossPoint and its libraries, each under its own license.

Kindle is a trademark of Amazon.com, Inc. Xteink is a trademark of its owner. This is an independent community
project, not affiliated with or endorsed by Amazon, Xteink or the CrossPoint project.
