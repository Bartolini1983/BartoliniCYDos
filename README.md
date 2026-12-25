# BartoliniCYDos v0.1.1 - poprawka dla Twojej CYD

## Instalacja
1. Rozpakuj ZIP do `Dokumenty/Arduino`, otwórz `BartoliniCYDos/BartoliniCYDos.ino`.
2. Wybierz `ESP32 Dev Module`, swój port COM i Upload Speed 115200.
3. Pozostaw **swój działający** `TFT_eSPI/User_Setup.h` z `ST7789_DRIVER`. Niczego w nim nie zmieniaj.
4. Biblioteki: `TFT_eSPI` i `XPT2046_Touchscreen`, które masz z działającego testu. Nie trzeba LVGL.
5. Kliknij **Weryfikuj**. Jeśli przejdzie, wgraj szkic.
6. Na pierwszym uruchomieniu dotknij oznaczonych punktów TOP LEFT i BOTTOM RIGHT. To zapisze kalibrację dla orientacji.
7. `System` pokazuje wynik wykrywania SD; na karcie powinien powstać `/bartolini/test.txt`.

## Ważne
- microSD i dotyk mają osobne przewody, ale używają tego samego kontrolera VSPI. Dlatego **w tej wersji karta jest sprawdzana przy starcie**, a później kontroler oddajemy dotykowi. Lista zakupów zapisuje się w pamięci NVS ESP32. Stały dostęp SD + dotyk dopracujemy później.
- `Settings` pozwala zmienić orientację, ponownie skalibrować dotyk i ręcznie wejść w Deep Sleep. Wybudzanie BOOT/GPIO0 należy sprawdzić na USB; RST zawsze restartuje płytkę.
- Ekrany Flight/Storm Radar, BartoliniMap, Smart Home, Spotify i Games są **szkieletami**. Nie pobierają jeszcze danych online, nie uruchamiają Doom ani synchronizacji.
- Wi-Fi: Monitor portu szeregowego 115200, polecenie `WIFI:ssid|password`. Nie udostępniaj hasła w rozmowie ani repozytorium.
- Lokalizacja: `CITY:0` do `CITY:4`, albo przycisk w BartoliniMap. Pełne wyszukiwanie dowolnego miejsca jest zaplanowane.
- Bezpieczny stan: nie ma automatycznego Deep Sleep. Po 2 minutach ekran robi się czarny, dotknięcie przywraca menu.

## Archiwizacja
Zachowuj **cały** folder projektu, nie tylko `.ino`. Do udostępnienia spakuj folder jako ZIP. Git skonfigurujemy później. Nie zapisuj sekretów w kodzie.

## Jeśli coś nie działa
Prześlij pierwszy czerwony komunikat kompilatora i wersję ESP32 core. Na Twoim zdjęciu widać Arduino ESP32 core 4.0.0; ta wersja może wymagać dalszych poprawek. Kod nie został skompilowany na fizycznym CYD w tym środowisku.
