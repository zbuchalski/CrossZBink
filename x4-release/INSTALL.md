# Install CrossZBink 1.0.2 on an Xteink X4

[Download firmware.bin](https://github.com/zbuchalski/CrossZBink/releases/download/v1.0.2/firmware.bin) · [SHA256SUMS.txt](https://github.com/zbuchalski/CrossZBink/releases/download/v1.0.2/SHA256SUMS.txt) · [Release and source code](https://github.com/zbuchalski/CrossZBink/releases/tag/v1.0.2)

No compilation is required. Download `firmware.bin` from **Assets**. The ZIP and tar archives that GitHub adds contain source code.

## Check compatibility

This release is for the **first-generation Xteink X4** with an ESP32-C3, 16 MiB of internal flash, a working microSD slot and two compatible 6.25 MiB application partitions. These partitions are in the reader’s internal flash. The capacity of your microSD card has no bearing on their size.

**Do not install this release on an X3, X4 Pro, BOOX or any other model.** A matching processor alone does not establish compatibility.

The file contains only the application. It excludes the bootloader and partition table. **Never use `firmware.bin` as a bootloader or as a full flash restore image.**

Version 1.0.2 ran on one X4 after installation over USB. The public file is a separate clean build of the same code, with local compiler paths removed. It passed image validation. The microSD installation process with this exact binary has not been tested on hardware.

## Before you install

> **Use at your own risk.** This independent, experimental port is provided under the [MIT license](https://github.com/zbuchalski/CrossZBink/blob/v1.0.2/LICENSE) without warranty. Incompatible hardware or an interrupted write can cause data loss or permanently disable your reader. A USB flashing lock may prevent recovery.

1. Charge the reader. Back up the entire microSD card, including the hidden `.crosspoint` folder.
2. Connect the X4 to a computer with a USB data cable. In Chrome or Edge, open the [CrossPoint backup tools](https://crosspointreader.com/debug). Use **Read partition table** to check the layout, then **Back up full flash** to save a complete device backup. Keep the backup private. Stop if you cannot confirm the model, read the flash or recover the device over USB.
3. Download `firmware.bin` and `SHA256SUMS.txt` to the same folder. Run the command for your system in that folder and compare the result with the checksum in `SHA256SUMS.txt`. Stop if the values differ.

| System | Command |
| --- | --- |
| macOS | `shasum -a 256 firmware.bin` |
| Linux | `sha256sum firmware.bin` |
| Windows PowerShell | `Get-FileHash .\firmware.bin -Algorithm SHA256` |

## Update from a microSD card

This method requires a working installation of CrossFade or CrossZBink with **SD Card Firmware Update** and a compatible partition layout.

1. Copy `firmware.bin` to the root of the microSD card using a card reader or **File Transfer**. Wait for the copy to finish and close the transfer session. Turn the X4 off before removing or reinserting the card.
2. Choose **Settings → System → SD Card Firmware Update** on the X4.
3. Select `firmware.bin`. After validation, check the filename and confirm the update. If the reader rejects the image, stop.
4. Wait for the reader to restart automatically. Keep the power connected and the card in place. Do not reset the device during the update.
5. Check that the reader shows **CrossZBink 1.0.2** and open a book. If you use a separate button layout for reading, check **Settings → Controls → Reader-Specific Buttons**. You may need to enable it once after upgrading from an older version.

## If you have stock firmware or no SD update option

Copying the file to the card alone will not install it. Read the [CrossFade first-install instructions](https://github.com/Chuckthe5th/crossfade/tree/v1.3.2#installing) and check the [CrossPoint installer](https://crosspointreader.com/install). Select the standard X4 only. Stop if the installer does not support a custom application image for the X4 or if the partition layout differs. This package cannot rebuild partitions.

## Return to an earlier version

If the menu still works, use the same update process with a compatible earlier application image. If the X4 cannot boot, follow the recovery procedure for your model using your own full flash backup. Restoring a full backup overwrites internal flash. Restore the microSD card separately.

## Set up your reading environment

Books, dictionaries, personal images, account details and KOReader patches are separate from this release. KoSync requires Wi-Fi, your own account and the same edition of the book on both readers. Reading apps may calculate paragraph positions differently.

See [NOTICE](https://github.com/zbuchalski/CrossZBink/blob/v1.0.2/NOTICE) for credits and attribution.
