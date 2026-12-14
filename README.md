# CrossZBink

A personal port of [CrossFade 1.3.2](https://github.com/Chuckthe5th/crossfade/tree/v1.3.2) for the **first-generation Xteink X4**. I wanted to put down my BOOX, wake the X4 and keep reading the same paragraph without opening a sync menu.

## Download CrossZBink 1.0.2

**[Download firmware.bin](https://github.com/zbuchalski/CrossZBink/releases/download/v1.0.2/firmware.bin)** · [Installation guide](INSTALL.md) · [SHA-256 checksum](https://github.com/zbuchalski/CrossZBink/releases/download/v1.0.2/SHA256SUMS.txt) · [Release notes](https://github.com/zbuchalski/CrossZBink/releases/tag/v1.0.2)

No build tools required. This release targets the **Xteink X4 with an ESP32-C3, 16 MiB of internal flash and two 6.25 MiB application slots**. The X3, X4 Pro, BOOX and other models are unsupported.

> **Before you install**, read the [compatibility and recovery instructions](INSTALL.md). Back up the entire internal flash and the microSD card. This experimental firmware comes without warranty. Installation can cause data loss or leave your reader unable to boot. The download contains only the application.

## Why I made this port

At home I read in KOReader on a BOOX Note Air4 C. When I go out, I carry the pocket-sized X4. I started with the same EPUB, the same KoSync account and the Literata font on both devices. A page on the BOOX holds much more text, so its page number tells me little about where to resume on the X4.

I usually leave the book open. In the version of CrossFade I started with, waking the X4 with an open EPUB skipped the progress check that runs when opening a book from the library. I had to close and reopen the book to pick up where I left off.

## What changes on the X4

- **Resume on wake.** With `Auto-Sync on Sleep/Open` enabled, the X4 checks KoSync when it wakes with an EPUB open. It picks up the further position if available and keeps the local one offline. It skips uploading a page it just received if you have stayed on that page.
- **Find the paragraph.** When KOReader supplies a text location, the X4 looks for matching text on nearby pages. If the match is ambiguous, it keeps the estimated position. The paragraph may start partway down the screen.
- **More room for text.** New profiles hide the bottom status bar so more of the 480 × 800 display is available for reading. You can turn the percentage, title or battery indicator back on. Updates preserve your existing choice.
- **Reader controls.** The `Reader-Specific Buttons` switch now survives a restart along with your button assignments. You may need to enable it once after upgrading.
- **Cleaner sleep images.** A full white refresh helps remove ghosting such as the File Transfer address behind a cover or sleep image. This adds one flash at sleep time. The base image and grayscale still appear in sequence. Normal page turns are unchanged.

## Set up two readers

1. Copy the same EPUB file to both devices. KoSync transfers the reading position. You supply the book separately.
2. Use the same server, account and document matching method on both readers. Save a Wi-Fi network on the X4 and enable `Auto-Sync on Sleep/Open`. In KOReader, enable automatic progress sync.
3. After the BOOX uploads progress, wake the X4 with the book open and allow time for it to connect. To test the other direction, turn a page on the X4 and put it to sleep with the EPUB open.

**Limitations.** The X4 favors the higher percentage, so deliberately moving back may have no effect on the other reader. The two apps calculated progress differently for my test EPUB. On the BOOX I use a separate KOReader patch that calculates progress from chapter sizes for that edition and uploads after a pause in reading. This repository contains the X4 firmware only. Installing it leaves KOReader unchanged.

## Check a KoSync upload

Opening a book fetches the server position. The device name goes to KoSync when the X4 uploads progress. The X4 displays the sleep image before connecting to Wi-Fi. It allows up to seven seconds to connect, plus time for the server requests. Version 1.0.2 uses the same scale to compare and upload positions. It preserves custom names and replaces the old default `CrossFade X4` with `CrossZBink X4` when sending progress.

With the reader awake, send `CMD:SYNCSTATUS` from a USB serial terminal at 115200 baud with an LF line ending. This read-only command reports the configuration and the local position in the open or most recent book. It does not start a sync.

The `spine` and `page` fields start at zero. The `last` field describes the most recent sleep event, which may concern a different book. The result survives deep sleep in RTC memory and may revert to `unknown` after a restart. The `http` field reports the response code when available.

| Result | Meaning |
| --- | --- |
| `sent` | The server accepted the upload. The other reader still needs to fetch it. |
| `received_page` | The X4 is still on the page it received from the server. |
| `not_ahead` | The server position is equal to or further than the local position. |
| `wifi_timeout` | The Wi-Fi connection timed out. |
| `cancelled` | A button press interrupted the attempt. |
| `fetch_failed` | The X4 could not read the server position. |
| `upload_failed` | The upload failed. |

## Build and test from source

These optional steps require Git, uv and a C++20 compiler.

```sh
git clone --recurse-submodules https://github.com/zbuchalski/CrossZBink.git
cd CrossZBink
uv venv --python 3.11
source .venv/bin/activate
uv pip install platformio==6.1.18 'cmake<4' ninja pyyaml pillow
pio run -e gh_release -j 8
```

The output at `.pio/build/gh_release/firmware.bin` is an ESP32-C3 application image. It excludes the bootloader and partition table.

Run the host tests with the following commands.

```sh
cmake -S test -B .pio/host-tests -G Ninja
cmake --build .pio/host-tests
ctest --test-dir .pio/host-tests --output-on-failure
```

To check ghosting on an X4, choose a light-background BMP as the sleep image. Display the File Transfer address, put the reader to sleep and check whether the address remains visible after the refresh finishes. Repeat from a page of dense text.

## Credits

CrossZBink builds on [CrossFade by Chuckthe5th](https://github.com/Chuckthe5th/crossfade/commit/da3bf10a4702ea20e6bd00982bbfbc7c58580546), a fork of [CrossPoint](https://github.com/crosspoint-reader/crosspoint-reader). Thanks to both projects and the [FreeInk SDK](https://github.com/Free-Ink/freeink-sdk) contributors. See the [MIT license](LICENSE) and [attribution notices](NOTICE). The [user guide](USER_GUIDE.md) comes from CrossFade and also covers the base firmware.
