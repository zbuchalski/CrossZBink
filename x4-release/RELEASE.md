**Xteink X4 first generation only** · ESP32-C3 · 16 MiB flash · two compatible 6.25 MiB application slots. X3, X4 Pro, BOOX and other models are unsupported.

**[Download firmware.bin](https://github.com/zbuchalski/CrossZBink/releases/download/v1.0.2/firmware.bin)** · [Instructions / Instrukcja](https://github.com/zbuchalski/CrossZBink/blob/8d46f15/INSTALL.md) · [SHA-256](https://github.com/zbuchalski/CrossZBink/releases/download/v1.0.2/SHA256SUMS.txt)

### Install without compiling

1. Back up the entire internal flash and the microSD card. Check the partition layout and USB recovery access first. See [CrossPoint backup tools](https://crosspointreader.com/debug). Stop if the model, layout or recovery access is uncertain.
2. Download `firmware.bin` from Assets and verify its SHA-256. This is an application image only. Never use it as a full flash backup or bootloader.
3. On a compatible X4 running CrossFade or CrossZBink, copy the file to microSD. Choose **Settings → System → SD Card Firmware Update** and select the file. Confirm after validation, keep the device powered and wait for restart. Verify CrossZBink 1.0.2.
4. Stock firmware users should read the installation notes first. Copying the file alone will not install it.

### Co się zmieniło

- X4 sprawdza pozycję EPUB-a w KoSync przy wybudzeniu z otwartą książką. Przy usypianiu porównuje i wysyła postęp według tej samej skali.
- Przełącznik **Reader-Specific Buttons** zachowuje stan po restarcie. Po aktualizacji może wymagać jednorazowego włączenia.
- Pełne odświeżenie ekranu przed wygaszaczem ogranicza przebijanie poprzedniej treści. Nowe profile domyślnie ukrywają dolny pasek czytania.

**Instalacja po polsku** · Pobierz `firmware.bin`, sprawdź sumę, zrób kopie i przeczytaj [instrukcję dla X4](https://github.com/zbuchalski/CrossZBink/blob/8d46f15/INSTALL.md). W obsługiwanej wersji CrossFade lub CrossZBink wybierz **Ustawienia → System → Uaktualnienie oprogramowania z karty SD**. Własne książki, słowniki, grafiki i konfigurację KoSync dodajesz osobno.

**Testing and risk** · The 1.0.2 code ran on one X4 via USB. This separate clean build from tag v1.0.2 passed image validation. The SD update path with this exact binary has not been tested on hardware. Experimental community firmware provided as is, without warranty. Installation can cause data loss or permanently disable the reader. Use at your own risk.

**Ostrzeżenie** · Niezależny projekt eksperymentalny bez gwarancji. Instalacja na własne ryzyko może spowodować utratę danych lub trwałe uszkodzenie czytnika.

SHA-256 · `7ce2bf9dc356d05fb11a3666619692697e1c9a22eda99e14bc9dd04be46d93a2`
