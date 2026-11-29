
# Fordítás és futtatás {#build_page}

## Rendszerkövetelmények 

A program csak Windowson fordítható és futtatható, mert pl. a terminál méretének lekérdezése a `windows.h` headerben definiált utilitiken alapul, és az _econio_ könyvtár is Windows specifikus.

Használt technológiák:
* Fordító: `gcc`
* Build system: CMake 4.4.3
* Dokumentáció: Doxygen és MiKTeX

A fejlesztés során a MSYS2 UCRT64 "környezetet" használtam, így itt felsoroltam a szükséges csomagokat:

```
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-make
```

## Buildelés

A projekt gyökérmappájában állva:

```
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
```

(Elméletben a "MinGW Makefiles" helyett más generátor is használható (pl. `Ninja`), de fejlesztés során ezt használtam, ezzel van tesztelve.)

A fordítás eredménye a `bin` mappában keletkezik:
* `bin/game.exe`, a lefordított program;
* `bin/assets/`, az `assets` mappa másolata. Ezt a `copy_assets` target készíti el, a fő *game* target minden fordításakor.

## Futtatás

A program a pályákat és a dicsőséglistákat az aktuális munkakönyvtárhoz képest, relatív útvonalon keresi (`assets/ ...`). Ezért a programot a **`bin` mappából** kell indítani:

```
cd bin
game.exe
```

Ha a program nem az `assets` mappát tartalmazó könyvtárból indul, a pályalista nem tölthető be.

A terminál méretét a program **induláskor** olvassa le, és ehhez igazítja a felületet. Ha a terminálablak legalább 60x25 karakteres, ezt a méretet használja, különben egy 60x25-ös alapméretet. 

## Megjegyzés - Az assets mappa

```
assets/
  levels.txt          a pályák listája, soronként egy fájlnév
  levels/             a pályák: [pálya neve].xsb
  scoreboard/         pályánként egy eredményfájl: [pálya neve].txt
```

* A `levels.txt` a pályaválasztó listáját adja meg. A listában a fájlnév (kiterjesztés nélkül) jelenik meg, és ezen a néven keresi a  `levels/` mappában a hozzá tartozó `.xsb` fájlt. Fontos, hogy minden fájl UTF-8 kódolással legyenek mentve.
* A `scoreboard/` mappának **léteznie kell**.
* A dicsőséglisták a **`bin/assets/scoreboard`** mappába, azon belül a megfelelő [pályanév].txt fájlba íródnak.

## A dokumentáció generálása

A dokumentáció a Doxygen és a MiKTeX segítségével készül, a `docs` CMake target buildelésével. 

```
cmake --build build --target docs
cd docs_out/latex
make.bat
```

Az eredmény a `docs_out/latex/refman.pdf`. A `docs` target csak a LaTeX-es dolgokat állítja elő, a PDF generálásához a `docs_out/latex/make.bat` scriptet kell használni.