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

Gra ma 3 poziomy. Cegły zielone mają 1 punkt życia, żółte 2, czerwone 3, szare są niezniszczalne.
Z rozbitej cegły może wypaść bonus: niebieski (szersza paletka), różowy (dodatkowe życie), zielony (wolniejsza piłka).

## Uruchomienie w Visual Studio

1. Visual Studio 2022 lub nowsze z pakietem „Programowanie aplikacji klasycznych w języku C++” (zawiera CMake).
2. `Plik → Otwórz → Folder…` i wybrać folder projektu.
3. VS sam skonfiguruje CMake i pobierze SFML 3 z GitHuba (pierwszy raz trwa kilka minut).
4. Na górnym pasku wybrać element startowy `Arkanoid.exe` i nacisnąć F5.

Testy: element startowy `ArkanoidTests.exe`. Można uruchomić tylko wybrane testy, podając fragment nazwy jako argument, np. `ArkanoidTests.exe Ball`.
Testy działają też przez `Test → Uruchom testy CTest` w Visual Studio.

## Struktura projektu

```
src/
  main.cpp            punkt wejścia
  Game.h/.cpp         pętla gry, stany gry, współpraca obiektów
  Entity.h/.cpp       abstrakcyjna klasa bazowa obiektów na planszy
  Paddle.h/.cpp       paletka gracza
  Ball.h/.cpp         piłka i odbicia
  Brick.h/.cpp        cegły (zwykła i niezniszczalna)
  Bonus.h/.cpp        bonusy (klasa abstrakcyjna + 3 rodzaje)
  BonusFactory.h/.cpp tworzenie losowych bonusów
  Level.h/.cpp        plansza z cegłami
  LevelLibrary.h/.cpp układy poziomów
  Player.h/.cpp       punkty i życia
  Hud.h/.cpp          pasek informacji i komunikaty
  Config.h            stałe gry
tests/
  TestRunner.h/.cpp   prosty mechanizm testów automatycznych
  tests.cpp           testy jednostkowe klas
```

## Model obiektowy

```
              Entity (abstrakcyjna)
     ┌────────┬───────┼──────────┐
   Paddle    Ball   Brick      Bonus (abstrakcyjna)
                      │          ├── WidenBonus
            UnbreakableBrick     ├── ExtraLifeBonus
                                 └── SlowBallBonus

Game ──posiada──> Paddle, Ball, Level, Hud, Player, BonusFactory, vector<Bonus>
Level ──posiada──> vector<unique_ptr<Brick>>
```

## Decyzje projektowe

- **Entity** – wspólny interfejs `update()` i `draw()` dla wszystkiego, co jest na planszy. Pozycja i rozmiar są prywatne, klasy pochodne zmieniają je tylko przez metody.
- **Polimorfizm** – `Brick` i `Bonus` mają metody wirtualne. Nowy rodzaj cegły albo bonusu to nowa klasa pochodna, bez zmian w klasie `Game`.
- **Bonus::collect** – publiczna metoda niewirtualna wywołuje prywatną wirtualną `apply()`, dzięki czemu bonus nie zadziała dwa razy.
- **Dynamiczne obiekty** – cegły, bonusy, plansza, paletka i piłka są tworzone przez `std::make_unique`. Bonusy powstają w trakcie gry i są usuwane po złapaniu albo wypadnięciu z planszy, zniszczone cegły są usuwane z poziomu. Pamięć zwalnia się automatycznie (RAII).
- **BonusFactory** – jedno miejsce tworzenia bonusów; ziarno i szansa są parametrami, więc da się ją przetestować.
- **LevelLibrary** – poziomy zapisane tekstowo (`1-9` wytrzymałość, `#` niezniszczalna, `.` puste), nowy poziom to nowy blok napisów.
- **Testowalność** – logika (ruch, odbicia, kolizje, punkty, bonusy) nie wymaga otwartego okna, więc klasy są testowane w izolacji w osobnym programie `ArkanoidTests`.
