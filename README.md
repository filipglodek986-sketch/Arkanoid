# Arkanoid – projekt z Informatyki 2 (C++, SFML 3)

Prosta gra zręcznościowa typu Arkanoid napisana obiektowo w C++17 z biblioteką graficzną SFML 3.

## Sterowanie

| Klawisz | Akcja |
|---|---|
| ← / → lub A / D | ruch paletki |
| Spacja | wypuszczenie piłki |
| P | pauza |
| Enter | nowa gra po przegranej / wygranej |
| Esc | wyjście |

## Uruchomienie

Visual Studio z obsługą CMake: `Plik → Otwórz → Folder…`, element startowy `Arkanoid.exe`, F5.
Testy: element startowy `ArkanoidTests.exe`.

## Postęp

- etap 1: okno, paletka, piłka, odbicia od ścian i paletki, testy paletki i piłki
- etap 2: cegły, poziomy, punkty, życia, HUD, pauza, koniec gry
