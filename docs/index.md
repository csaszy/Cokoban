# Cokoban {#mainpage}

**Készítette:** Császár Bálint  
**Forráskód:** <https://github.com/csaszy/Cokoban>

## Áttekintés

_Cokoban_ egy terminálos megjelnenítésű megvalósítása a _Sokoban_ nevezetű játéknak. A játékos egy raktárost irányít, akinek a feladata, hogy a pályán szétszórt dobozokat a célmezőkre tolja. A pályák egyszerű szöveges fájlokból töltődnek be, a játékosok eredményei pedig pályánként külön dicsőséglistára kerülnek.

A program főbb jellemzői:
* a játék teljes egészében a terminálban fut, több, egymást váltó „ablakból” áll (kezdőképernyő, pályaválasztó, játék, győzelem, dicsőséglista)
* a pályák szöveges (`.xsb`) fájlokban vannak, így új pálya a program módosítása nélkül is hozzáadható a `levels.txt` bővítésével és egy új `.xsb` fájllal
* a játékos megadja a nevét, kiválaszthatja a pályát, és a pálya megoldása után az eredménye (a lépések száma) automatikusan mentésre kerül
* minden pályához külön dicsőséglista tartozik
* maga a felület egy önálló, a játéktól független TUI-könyvtárra épül

## A projekt moduljai

A projekt négy saját modulból és egy külső könyvtárból áll. Mindegyik modul külön CMake *targetként* van kivitelezve.

| Modul | Mappa | Feladata |
|-------|-------|----------|
| vec2 | `libs/vec2` | 2 dimenziós, egész vektor |
| darr | `libs/darr` | dinamikus lista |
| tui | `libs/tui` | UI elemek fája, renderelés, események |
| játék | `src` | játéklogika és az ablakok |
| econio | `libs/econio` | terminálkezelés |

Az *econio* könyvtár az infoc-ről lett beszerezve.

## Mappaszerkezet

```
.
  CMakeLists.txt
  assets/            pályák és dicsőséglisták (fordításkor a bin/assets mappába másolódik)
  bin/               ide kerül a lefordított program és az assets másolata
  build/             CMake build mappája
  docs/              dokumentáció Markdown fájljai
  docs_out/          generált dokumentáció
  libs/
    vec2/            vektor könyvtár
    darr/            dinamikus lista könyvtár
    tui/             TUI könyvtár
    econio/          külső terminálkezelő könyvtár
  src/
    main.c           belépési pont, főciklus
    game.c, game.h   a játék logikája külön fájlokban
    tui_windows/     az egyes ablakok helye
```

## A dokumentáció felépítése

1. @subpage user_docs_page, a játék használata és irányítása
2. @subpage build_page, a program lefordítása és elindítása
3. @subpage vec2_doc, a vektor könyvtár
4. @subpage darr_doc, a dinamikus lista könyvtár
5. @subpage tui_doc, a TUI könyvtár
6. @subpage architecture_page, a program felépítése
7. @subpage windows_page, az ablakok és az ablakkezelő
8. @subpage game_page, a játéklogika