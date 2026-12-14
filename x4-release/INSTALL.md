# CrossZBink 1.0.2 na Xteink X4

[Pobierz firmware.bin](https://github.com/zbuchalski/CrossZBink/releases/download/v1.0.2/firmware.bin) · [SHA256SUMS.txt](https://github.com/zbuchalski/CrossZBink/releases/download/v1.0.2/SHA256SUMS.txt) · [Wydanie i kod źródłowy](https://github.com/zbuchalski/CrossZBink/releases/tag/v1.0.2)

Nie musisz kompilować kodu. Do instalacji służy wyłącznie plik `firmware.bin` z sekcji **Assets**. GitHub dodaje też archiwa z kodem źródłowym.

## Zgodność

- **Xteink X4 pierwszej generacji**, ESP32-C3, 16 MiB wewnętrznej pamięci flash, sprawny czytnik microSD i zgodny układ dwóch partycji aplikacji. Na testowanym urządzeniu każda miała 6,25 MiB. To rozmiar partycji wewnętrznej, niezależny od pojemności karty.
- Wersję 1.0.2 uruchomiono na jednym X4 przez USB. Publiczny plik to osobna kompilacja tego samego kodu z usuniętymi lokalnymi ścieżkami kompilatora. Instalacja z karty jest funkcją programu bazowego. Nie przetestowano jej z tym konkretnym plikiem na urządzeniu.
- **Nie instaluj na X3, X4 Pro, BOOX ani innych modelach.** Sam typ procesora nie wystarcza do potwierdzenia zgodności.
- Plik zawiera aplikację. Nie zawiera bootloadera ani tablicy partycji. Nie używaj go w funkcji przywracania pełnej pamięci flash ani jako bootloadera.

## Przed instalacją

To niezależny, eksperymentalny port na [licencji MIT](https://github.com/zbuchalski/CrossZBink/blob/v1.0.2/LICENSE), bez gwarancji. Instalujesz go na własne ryzyko. Przerwanie zapisu, blokada USB lub niezgodny sprzęt mogą spowodować utratę danych albo trwałe unieruchomienie czytnika.

1. Naładuj czytnik. Zrób kopię karty microSD razem z ukrytym katalogiem `.crosspoint`.
2. W Chrome lub Edge na komputerze podłącz X4 przewodem USB do transmisji danych. W [narzędziach CrossPoint](https://crosspointreader.com/debug) sprawdź układ partycji w **Read partition table** i zapisz pełną kopię urządzenia przez **Back up full flash**. Zachowaj ją prywatnie. Jeżeli nie możesz potwierdzić modelu, odczytać pamięci lub odzyskać urządzenia przez USB, przerwij instalację.
3. Porównaj SHA-256 pobranego pliku z `SHA256SUMS.txt`. W folderze pobierania na macOS użyj `shasum -a 256 firmware.bin`, na Linuksie `sha256sum firmware.bin`, a w PowerShell `Get-FileHash .\firmware.bin -Algorithm SHA256`. Jeżeli suma jest inna, nie wgrywaj pliku.

## Aktualizacja z microSD

Ta ścieżka wymaga działającego CrossFade lub CrossZBink z opcją **SD Card Firmware Update** i zgodnym układem partycji.

1. Skopiuj `firmware.bin` do głównego katalogu karty przez czytnik kart lub funkcję **File Transfer**. Poczekaj na zakończenie kopiowania i zamknij transfer. Jeżeli wyjmujesz kartę, rób to przy wyłączonym urządzeniu.
2. Na X4 wybierz **Settings → System → SD Card Firmware Update** (po polsku **Ustawienia → System → Uaktualnienie oprogramowania z karty SD**).
3. Wskaż `firmware.bin`. Po pomyślnej weryfikacji sprawdź nazwę pliku i potwierdź instalację. Jeśli urządzenie odrzuci plik, zatrzymaj się.
4. Poczekaj na samoczynny restart. Podczas zapisu nie wyjmuj karty, nie resetuj urządzenia ani nie odłączaj zasilania.
5. Sprawdź wersję **CrossZBink 1.0.2** i otwórz książkę. W ustawieniach przycisków włącz **Reader-Specific Buttons**, jeśli chcesz używać oddzielnego układu podczas czytania. Po aktualizacji ze starszej wersji przełącznik może wymagać jednorazowego włączenia.

**Masz fabryczny system lub nie widzisz aktualizacji z karty?** Samo skopiowanie pliku na kartę nie uruchomi instalacji. Sprawdź [instrukcję pierwszej instalacji CrossFade](https://github.com/Chuckthe5th/crossfade/tree/v1.3.2#installing) i [instalator CrossPoint](https://crosspointreader.com/install). Wybieraj tylko zwykły X4. Jeżeli instalator nie oferuje obsługi własnego obrazu aplikacji dla X4 lub układ partycji jest inny, nie wymuszaj zapisu. Ten pakiet nie przebudowuje partycji.

## Powrót do poprzedniego systemu

Jeśli menu działa, możesz zainstalować zgodny obraz wcześniejszej wersji tym samym mechanizmem. Jeśli X4 nie startuje, skorzystaj z procedury odzyskiwania dla swojego modelu i własnej kopii pełnej pamięci. Przywracanie pełnej pamięci nadpisuje jej zawartość. Kopię microSD przywracaj osobno.

## Co trzeba skonfigurować osobno

Wydanie nie zawiera książek, słowników, osobistych grafik, danych kont ani poprawek KOReadera. KoSync wymaga sieci Wi-Fi, własnego konta i tej samej wersji książki na obu czytnikach. Różne programy mogą inaczej wyliczyć położenie akapitu.

Pochodzenie kodu i autorów opisuje [NOTICE](https://github.com/zbuchalski/CrossZBink/blob/v1.0.2/NOTICE).
