# Projekt 1 – Arkanoid (C++ / SFML 3.1.0)

Klasyczna gra zręcznościowa typu Arkanoid zaimplementowana obiektowo w języku C++ z wykorzystaniem biblioteki graficznej **SFML 3.1.0**. Projekt obejmuje maszynę stanów aplikacji, menu główne, system detekcji kolizji oraz serializację i deserializację stanu rozgrywki do pliku tekstowego.

---

## Architektura projektu

Kod źródłowy został podzielony na niezależne moduły odpowiadające za poszczególne warstwy logiki i prezentacji:

* **`tydzien6.cpp`** – punkt wejścia aplikacji, główna pętla zdarzeń oraz maszyna stanów (`AppState`: `Menu`, `Playing`, `Scores`, `GameOver`, `Exiting`). Zarządza oknem renderowania (`640x480`), warstwą tła oraz powiadomieniami ekranowymi.
* **`Game.h` / `Game.cpp`** – główny kontroler rozgrywki. Zarządza cyklem życia obiektów na planszy, ruchem paletki i piłki, usuwaniem zbitych bloków, warunkami wygranej/przegranej oraz wywołaniem zapisu i odczytu stanu gry.
* **`GameState.h` / `GameState.cpp`** – kontener przechowujący migawkę (*snapshot*) aktualnego stanu rozgrywki (pozycja paletki, pozycja i wektor prędkości piłki oraz lista struktur `BlockData` z współrzędnymi i punktami życia bloków). Odpowiada za zapis (`saveToFile`) i odczyt (`loadFromFile`) stanu gry.
* **`Menu.h` / `Menu.cpp`** – obsługa menu głównego (`Nowa gra`, `Wczytaj gre`, `Wyniki`, `Wyjscie`) oraz generowanie tekstur napisów z wykorzystaniem Windows GDI (`CreateDIBSection` / `DrawTextA`).
* **`Paletka.h`** – reprezentacja paletki gracza wraz z ograniczeniem ruchu do krawędzi ekranu.
* **`Pilka.h`** – reprezentacja piłki wraz z obsługą odbić od ścian, paletki oraz bloków (detekcja kolizji z rozstrzyganiem osi najmniejszego przenikania).
* **`Stone.h` / `Stone.cpp`** – klasa bloku dziedzicząca po `sf::RectangleShape`, przechowująca punkty życia (`HP` od 1 do 3) i aktualizująca kolor na podstawie tablicy `m_colorLUT`.
* **`run.bat`** – skrypt automatyzujący kompilację i linkowanie projektu pod Windows (MinGW-w64).

---

## Sterowanie

| Klawisz | Działanie |
| :--- | :--- |
| `Strzałki Góra / Dół` lub `W / S` | Nawigacja po menu głównym |
| `Enter` | Zatwierdzenie opcji w menu / restart po zakończeniu gry |
| `Strzałki Lewo / Prawo` lub `A / D` | Ruch paletką podczas gry |
| `F5` | Zapis aktualnego stanu gry do pliku `zapis.txt` |
| `R` | Szybki restart rozgrywki na ekranie końca gry |
| `Esc` | Powrót do menu głównego |

---

## Format pliku zapisu (`zapis.txt`)

Stan gry zapisywany jest w czytelnym formacie tekstowym:

```text
PADDLE <x> <y>
BALL <x> <y> <vx> <vy>
BLOCKS_COUNT <liczba_aktywnych_blokow>
<blok_1_x> <blok_1_y> <blok_1_hp>
...