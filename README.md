# BartoliniCYDos v0.2.0 - duża paczka integracyjna

## Instalacja
- Rozpakuj cały folder `BartoliniCYDos` i **zastąp wszystkie stare pliki** w folderze projektu (po zapisaniu kopii w Git).
- Otwórz `BartoliniCYDos.ino` w Arduino IDE. Płytka `ESP32 Dev Module`, port swojej CYD, Upload Speed 115200.
- Biblioteki: Twoje już działające `TFT_eSPI` (ST7789 w `User_Setup.h`) oraz `XPT2046_Touchscreen`. Nie zmieniaj `User_Setup.h`, LVGL nie jest wymagane.
- Najpierw kliknij **Weryfikuj**. Kod nie został skompilowany na Twojej wersji ESP32 core ani przetestowany fizycznie w tym środowisku.

## Nowe funkcje
- Dwa motywy (CYD Modern / Amber Cockpit), zapamiętywanie w NVS.
- Wi-Fi: skan na ekranie, wybór sieci, ekranowa klawiatura, próba połączenia (9 s), zapamiętanie do 3 ostatnich udanych sieci. Po starcie automatyczna próba połączenia z ostatnią. `Usun` czyści zapisane sieci.
- Zakupy: dodawanie produktów przez ekranową klawiaturę, zaznaczanie, zapis w NVS (do 12 produktów; widoczne pierwsze 6).
- Lokalizacje: Gdynia, Sopot, Warszawa, Kraków, Gdańsk. Mapę można przełączać przyciskiem.
- Nadal: orientacja, osobna kalibracja dla obu orientacji, SD test na starcie, Deep Sleep/BOOT wake.

## Znane ograniczenia
- **Klawiatura v0.2.0 jest wersją wstępną**: litery, cyfry, wybrane znaki specjalne (`123` / `ABC`), spacja, kasowanie i wielkie litery. Nie obsługuje jeszcze wszystkich znaków ani polskich liter.
- Zapisane hasła Wi-Fi są w NVS bez gwarancji szyfrowania; nie udostępniaj zrzutów pamięci Flash.
- Połączenie z zapisanymi sieciami: obecnie automatycznie tylko z ostatnią siecią. Pozostałe zapisane profile są zachowane, ale automatyczne przełączanie wymaga dalszej logiki.
- Dotyk i SD mają różne przewody, ale współdzielą VSPI. SD jest testowana na starcie, a potem kontroler należy do dotyku. Lista zakupów zapisuje się w NVS.
- Ekrany pogody, FlightTracker, StormTracker, BartoliniMap online, Smart Home, Spotify, BartoliniLink i Doom nadal nie mają rzeczywistych integracji. Brak fikcyjnych danych LIVE.
- Długie nazwy sieci i produktów mogą wykraczać poza kafelki; to element do dopracowania w następnej iteracji.
- Interfejs jest **nową wersją wizualną opartą na wspólnej palecie i przyciskach**, ale jeszcze nie odpowiada w pełni makietom. Grafiki i ikony będą kolejnym etapem.

## GitHub Desktop
Zachowaj działającą wersję `v0.1.1` w historii Git. Po weryfikacji nowego projektu zrób commit `BartoliniCYDos v0.2.0`, a po udanym wgraniu `Push origin`. Nie dodawaj sekretów do repozytorium.
