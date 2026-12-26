# BartoliniCYDos v0.4.0 - pakiet UI / Arcade / Power

**Baza:** v0.3.0 potwierdzona przez Bartka. Nie zmieniaj TFT_eSPI/User_Setup.h. Płytka ESP32 Dev Module, ST7789, osobny XPT2046. Biblioteki bez zmian.

## Zmiany
- Osobne Menu aplikacji i Ustawienia; nawigacja dolna prowadzi do Menu.
- Prawdziwe ikony pogody rysowane według kodów WMO z Open-Meteo.
- Ręczna jasność 10-100% (GPIO21) i AUTO na GPIO34. Włącz AUTO dopiero po sprawdzeniu reakcji fotorezystora.
- ACTIVE: RGB zielona. STANDBY: podświetlenie 0%, RGB czerwona oddycha. Deep Sleep: BOOT wybudza, RGB nie pulsuje.
- Gry Snake, Pong, Memory, dotykowe sterowanie. Ograniczenia FPS wynikają z TFT_eSPI.
- Zakupy: przycisk X z prawej strony pozycji usuwa ją. Pozostałe funkcje zapisu NVS zachowane.
- Radar: graficzna siatka i skan, **bez wymyślonych obiektów**. Integracja rzeczywistych samolotów i wyładowań pozostaje w planie.
- Dwa pulpity: Modern i Amber, różne kompozycje oraz palety.

## Uwaga
- Nie twierdzimy, że radar pokazuje rzeczywiste samoloty i burze. Do tego potrzebne są działające źródła API i sprawdzony format danych.
- Wgrywanie: rozpakuj ZIP, skopiuj wszystkie pliki do folderu repozytorium, Weryfikuj, wgraj. Nie rób Push przed testem.
- Kod wymaga kompilacji na Twojej instalacji Arduino ESP32 core 4.0.0; nie był testowany fizycznie w tym środowisku.

# BartoliniCYDos v0.3.0

**Paczka oparta na v0.2.0 z zachowaniem WiFi Manager, NVS, dotyku, SD test i Deep Sleep.**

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

## Pogoda na zywo i nowy interfejs
- Dwa rozne uklady pulpitu: CYD Modern (turkus) i Amber Cockpit (bursztyn), osobne ulozenie paneli, a nie tylko kolory.
- Pogoda pobierana z Open-Meteo przez HTTPS, co 15 minut, z aktualna temperatura, odczuwalna, wilgotnoscia, wiatrem i dziennym max/min. Ekran Pogoda: dotkniecie panelu odswieza dane.
- NTP synchronizuje zegar po uzyskaniu Wi-Fi. Domyslna strefa Europe/Warsaw. Dane Open-Meteo sa prognoza modelowa, nie odczytem stacji na dachu.
- Miasta: Gdynia, Sopot, Warszawa, Krakow, Gdansk; zmiana miasta w BartoliniMap resetuje dane pogodowe.
- Wymaga biblioteki HTTPClient/WiFiClientSecure z pakietu ESP32, nie wymaga ArduinoJson ani LVGL.
- **Uwaga bezpieczenstwa:** dla uproszczenia prototypu klient HTTPS uzywa `setInsecure()` (brak weryfikacji certyfikatu serwera). Przed wdrozeniem danych wrazliwych nalezy wdrozyc weryfikacje certyfikatow. Nie wysylamy hasel WiFi do Open-Meteo.
- Nie ma jeszcze rzeczywistych danych lotniczych, burzowych, Tuya, Spotify ani Doom. Te moduly nie udaja, ze sa aktywne.
- Kod wymaga kompilacji i testu na Twojej CYD. Nie usuwaj dzialajacej wersji z historii Git.
