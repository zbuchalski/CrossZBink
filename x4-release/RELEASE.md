**First-generation Xteink X4 only** · ESP32-C3 · 16 MiB internal flash · two compatible 6.25 MiB application slots. The X3, X4 Pro, BOOX and other models are unsupported.

**[Download firmware.bin](https://github.com/zbuchalski/CrossZBink/releases/download/v1.0.2/firmware.bin)** · [Installation guide](https://github.com/zbuchalski/CrossZBink/blob/3c6120c453d83ad4ceaa157daf6b9636abbf5ab9/INSTALL.md) · [SHA-256 checksum](https://github.com/zbuchalski/CrossZBink/releases/download/v1.0.2/SHA256SUMS.txt)

### What changed

- When you wake the X4 with an EPUB open, it checks KoSync for a later reading position. At sleep time it uses the same scale to compare and upload progress.
- The **Reader-Specific Buttons** switch now survives a restart. You may need to enable it once after upgrading.
- A full white refresh reduces ghosting behind sleep images. New profiles hide the bottom status bar to leave more room for text.

### Install without compiling

1. Confirm the model, partition layout and USB recovery access. Back up the entire internal flash and the microSD card. See the [CrossPoint backup tools](https://crosspointreader.com/debug). Stop if you cannot confirm compatibility or recovery access.
2. Download `firmware.bin` from **Assets** and verify its SHA-256. This file contains only the application. Never use it as a full flash backup or bootloader.
3. On a compatible X4 running CrossFade or CrossZBink, copy the file to the root of the microSD card. Choose **Settings → System → SD Card Firmware Update** and select the file. Confirm after validation, keep the device powered and wait for it to restart.
4. Verify that **CrossZBink 1.0.2** appears on the reader. Add your own books, dictionaries, sleep images and KoSync account separately.

If you have stock firmware, read the [first-install guidance](https://github.com/zbuchalski/CrossZBink/blob/3c6120c453d83ad4ceaa157daf6b9636abbf5ab9/INSTALL.md#if-you-have-stock-firmware-or-no-sd-update-option) before proceeding. Copying the file alone will not install it.

### Testing and risk

Version 1.0.2 ran on one X4 after installation over USB. This separate clean build from tag `v1.0.2` passed image validation. The microSD update with this exact binary has not been tested on hardware.

**Use at your own risk.** This experimental community firmware comes without warranty. Installation can cause data loss or permanently disable your reader.

SHA-256 · `7ce2bf9dc356d05fb11a3666619692697e1c9a22eda99e14bc9dd04be46d93a2`
