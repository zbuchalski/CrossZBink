# CrossZBink

A personal port of [CrossFade 1.3.2](https://github.com/Chuckthe5th/crossfade/tree/v1.3.2) for the **Xteink X4**. I wanted to put down my BOOX, wake the X4 and keep reading the same paragraph without opening a sync menu.

## Pobierz CrossZBink 1.0.2

**[Gotowy firmware.bin](https://github.com/zbuchalski/CrossZBink/releases/download/v1.0.2/firmware.bin)** · [Instalacja bez kompilowania](INSTALL.md) · [Wydanie i suma SHA-256](https://github.com/zbuchalski/CrossZBink/releases/tag/v1.0.2)

Tylko dla **Xteink X4 pierwszej generacji** z ESP32-C3, 16 MiB flash i zgodnym układem dwóch partycji aplikacji po 6,25 MiB. Wersję 1.0.2 sprawdzono na jednym takim X4. X3, X4 Pro, BOOX i inne modele są poza zakresem tego wydania.

> **Przed aktualizacją** przeczytaj [instrukcję i ostrzeżenia](INSTALL.md). Zrób kopię pamięci flash i karty microSD. Projekt eksperymentalny, bez gwarancji. Instalacja na własne ryzyko może spowodować utratę danych lub unieruchomienie sprzętu. Plik zawiera tylko aplikację.

## Po co powstał ten port

W domu czytam na **BOOX Note Air4 C** w KOReaderze. Poza domem zabieram kieszonkowego **Xteinka X4**. Zacząłem od jednego EPUB-a, tej samej wersji pliku na obu urządzeniach i wspólnego konta KoSync. Na obu ekranach wybrałem Literatę. Na małym ekranie mieści się jednak znacznie mniej tekstu, więc numer strony z BOOX-a niewiele mi mówi.

Chciałem zostawić książkę otwartą. W CrossFade sprawdzenie postępu przy otwieraniu EPUB-a nie obejmowało mojego zwykłego powrotu do książki po wybudzeniu. Musiałem z niej wyjść i wejść ponownie.

## Co się zmieniło

- **Wybudzenie z otwartą książką.** Przy włączonym `Auto-Sync on Sleep/Open` X4 sprawdza KoSync również po wznowieniu EPUB-a. Pobiera dalszą pozycję. Bez sieci wraca do zapisu lokalnego. Po uśpieniu nie odsyła właśnie pobranej strony jako nowego postępu tylko dlatego, że wypada na niej inny podział tekstu.
- **Szukanie akapitu.** Gdy KOReader poda pozycję w tekście, X4 szuka pasującego fragmentu na pobliskich stronach. Jeśli dopasowanie jest niejednoznaczne, zostaje przy oszacowaniu. Początek akapitu może wypaść w środku ekranu.
- **Więcej miejsca na tekst.** Na świeżej instalacji dolny pasek jest ukryty. Na ekranie 480 × 800 px oddaje to miejsce książce. Kto woli widzieć procent, tytuł lub baterię, może ponownie włączyć te elementy w ustawieniach paska. Aktualizacja zachowuje wcześniejszy wybór.
- **Wygaszacz.** Po transferze plików pod grafiką bywał widoczny adres strony. X4 wykonuje teraz pełne odświeżenie białego ekranu przed grafiką lub okładką. Kosztem jest dodatkowe mignięcie przy usypianiu. Obraz bazowy i szarości nadal pojawiają się kolejno. Zwykłe przewracanie stron pozostaje bez zmian.

## Jak odtworzyć konfigurację

1. Skopiuj identyczny EPUB na oba urządzenia. KoSync przenosi postęp, samą książkę trzeba skopiować osobno.
2. Ustaw ten sam serwer, konto i sposób identyfikacji książki. Na X4 zapisz sieć Wi-Fi i włącz `Auto-Sync on Sleep/Open`. W KOReaderze włącz automatyczną synchronizację postępu.
3. Po wysłaniu postępu z BOOX-a wybudź X4 z otwartą książką. Daj mu chwilę na połączenie. Aby sprawdzić drugi kierunek, przeczytaj kolejną stronę na X4 i uśpij go z otwartym EPUB-em.

**Ograniczenie:** X4 preferuje większy procent. Świadome cofnięcie się może się nie przenieść. W moim testowym EPUB-ie czytniki liczyły procent inaczej. Na BOOX-ie korzystam też z lokalnej poprawki KOReadera, która dla tego wydania przelicza postęp według rozmiaru rozdziałów i wysyła go po przerwie w czytaniu. Repozytorium zawiera firmware X4. Samo jego wgranie nie zmienia zachowania KOReadera.

## Jak sprawdzić wysyłkę w 1.0.2

Nazwa urządzenia trafia do KoSync wraz z wysyłanym postępem. Samo otwarcie książki pobiera stan z serwera. Po uśpieniu X4 wyświetla wygaszacz i dopiero wtedy łączy się z Wi-Fi. Na połączenie ma do 7 sekund, a wymiana danych z serwerem zajmuje dodatkowy czas. X4 porównuje pozycje i wysyła postęp według tej samej skali. Ustawiona własna nazwa ma pierwszeństwo, z wyjątkiem dawnej domyślnej nazwy `CrossFade X4`, którą port zastępuje przy wysyłce nazwą `CrossZBink X4`.

Na wybudzonym czytniku w terminalu szeregowym USB (115200, koniec linii LF) wyślij `CMD:SYNCSTATUS`. Polecenie odczytuje stan konfiguracji i lokalną pozycję w otwartej lub ostatniej książce. Nie uruchamia synchronizacji. Pola `spine` i `page` liczą od zera. Wartość `last` dotyczy ostatniego usypiania urządzenia i może pochodzić z innej książki. Wynik pozostaje w pamięci RTC przez głęboki sen. Po restarcie może wrócić do `unknown`.

- `sent` oznacza przyjęcie wysyłki przez serwer. Odbiór na drugim urządzeniu odbywa się osobno.
- `received_page` oznacza, że X4 nadal pokazuje stronę pobraną z serwera. Przy `not_ahead` serwer ma równie daleki lub dalszy zapis.
- `wifi_timeout`, `cancelled`, `fetch_failed` i `upload_failed` wskazują odpowiednio na problem z połączeniem Wi-Fi, przerwanie przyciskiem, nieudany odczyt lub nieudaną wysyłkę. Pole `http` podaje kod odpowiedzi, jeśli był dostępny.

## Kompilacja i testy

Port rozwijam na X4. Przed instalacją sprawdź model i możliwość odzyskania urządzenia przez USB. Zachowaj pełną kopię pamięci flash i osobną kopię karty microSD. Projekt jest eksperymentalny. Wgranie niewłaściwego obrazu może uniemożliwić uruchomienie czytnika.

Poniższe polecenia zakładają zainstalowane Git, uv i kompilator C++20.

```sh
git clone --recurse-submodules https://github.com/zbuchalski/CrossZBink.git
cd CrossZBink
uv venv --python 3.11
source .venv/bin/activate
uv pip install platformio==6.1.18 'cmake<4' ninja pyyaml pillow
pio run -e gh_release -j 8
```

Wynik `.pio/build/gh_release/firmware.bin` jest obrazem aplikacji dla ESP32-C3. Nie zawiera bootloadera ani tablicy partycji.

```sh
cmake -S test -B .pio/host-tests -G Ninja
cmake --build .pio/host-tests
ctest --test-dir .pio/host-tests --output-on-failure
```

Aby sprawdzić wygaszacz na panelu X4, ustaw własną grafikę BMP z jasnym tłem, wyświetl adres w File Transfer i uśpij urządzenie. Po zakończeniu odświeżania sprawdź, czy pod tłem nadal widać adres. Powtórz próbę po lekturze strony z dużą ilością tekstu.

## Pochodzenie

Bazą jest [CrossFade autorstwa Chuckthe5th](https://github.com/Chuckthe5th/crossfade/commit/da3bf10a4702ea20e6bd00982bbfbc7c58580546), rozwijany na podstawie [CrossPoint](https://github.com/crosspoint-reader/crosspoint-reader). Dziękuję autorom obu projektów i [FreeInk SDK](https://github.com/Free-Ink/freeink-sdk). [Licencja MIT](LICENSE) i [informacje o autorach](NOTICE). [Instrukcja użytkownika](USER_GUIDE.md) pochodzi z CrossFade i opisuje także ustawienia wersji bazowej.
