
# A játéklogika {#game_page}

A játéklogika, az átláthatóság érdekében, külön fájlokban (`src/game.c`, `src/game.h`) foglal helyet. A logika a megjelenítéstől és a TUI-tól független: a `game.c` csak a pálya adatait és a lépések szabályait ismeri, kirajzolni a @ref windows_page "játék ablak" rajzolja ki.

## Az adatmodell

A játék teljes állapota a `Game_State` struktúra:

| Mező | Jelentése |
|------|-----------|
| `map` | a pálya |
| `size` | a pálya szélessége (`x`) és magassága (`y`) |
| `player` | a játékos pozíciója |
| `wallcount` | a falak száma a pályán |
| `boxcount` | a dobozok száma a pályán |
| `move_count` | az eddigi sikeres lépések száma |
| `p_player_name`, `p_level_name` | a játékos és a pálya neve (a `window_context` állapotára mutatnak, nem másolatok) |

A cellák típusa a Sokoban szabványos (`.xsb`) jelölését követi, amit a `Game_CellType` enum ad:

| Jel | Név | Jelentése |
|-----|-----|-----------|
| `#` | `CT_WALL` | fal |
| `@` | `CT_MAN` | a játékos |
| `+` | `CT_MAN_ON_GOAL` | a játékos célmezőn |
| `$` | `CT_BOX` | doboz |
| `*` | `CT_BOX_ON_GOAL` | doboz célmezőn |
| `.` | `CT_GOAL` | célmező |
| (szóköz) | `CT_FLOOR` | padló |

**A map tárolása.** A `map` egy `char **` típusú, két dimenziós tömb, melyben az adatok egy folytonos memóriablokkban helyezkednek el. Ennek egyik előnye, hogy a map egyetlen `free`-vel felszabadítható (a sorpointerek tömbjén kívül), és egyetlen `memcpy`-val másolható, ami a lépések kezelése miatt fontos.

A map[i][j] eleme karakter típusú, így a map a fájlbeli formájával azonos, nincs külön konverziós lépés a betöltéskor és a megjelenítéskor.

## A pálya betöltése

A `game_setup_game_state` az `assets/levels/<pályanév>.xsb` fájlt két pass-ben olvassa be. Az elsőben megszámolja a sorokat, illetve megkeresi a leghosszabb sort. Így tudja meg a map szélességét es magasságát. A másodikban karakterenként tölti ki a map-et. A leghosszabbnál rövidebb sorokat *padlóval* egészíti ki. Közben megszámolja a falakat és a dobozokat, és megjegyzi a játékos helyét.

A betöltendő pályafájlal szemben vannak elvárások, amiket ez a beolvasó függvény nem kezel/ellenőriz (pl.: a pálya körben zárt). Utóbbiakat egy publikus GitHub repozitoriból töltöttem le (https://github.com/patrickTingen/Sokoban/tree/master/levels). 

Az újraindítás (R) ugyanezt a betöltést futtatja le újra a map felszabadítása után, így a pálya mindig a fájlból épül újra, a lépésszám pedig nullázódik.

## Lépés és ütközéskezelés

A lépést a `game_move_player` végzi. Visszatérési értéke 0, ha a lépés megtörtént, és 1, ha a falak miatt nem történt meg.

A szokásos megoldás az lenne, hogy a lépés előtt megvizsgáljuk, mi van a célmezőn, és mi van mögötte, minden irányra külön. Ehelyett a függvény **kipróbálja a lépést egy másolaton, és ellenőrzi az eredményt**:

1. **Másolat készítése** a játékállapotról (`create_copy_state`), amihez a térkép egyetlen blokkos tárolása miatt elég egyetlen `memcpy`.
2. **Virtuális lépés** a másolaton (`virtual_move_player`): a játékos oda lép, ahová szeretne, mindenféle ellenőrzés nélkül. A régi helyére padló kerül (vagy célmező, ha célmezőn állt), az új helyére a játékos (célmezőn állva `+`). Ha ott doboz vagy fal volt, azt a játékos felülírja.
3. **Dobozok ellenőrzése.** Ha a lépés után kevesebb doboz van a másolaton, mint ahány a pályán volt, a játékos felülírt egy dobozt, vagyis **tolt**. Ekkor a `resolve_box_collision` a haladási irányban végigmegy az összefüggő dobozsoron, és a sor utáni első cellára új dobozt tesz (célmezőre `*`, máshova `$`). Ez az elvet követi: a sor első dobozát a játékos felülírta, az utolsó mögé pedig egy újat teszünk, így a teljes sor eggyel odébb kerül.
4. **Falak ellenőrzése.** Ha a másolaton a falak száma eltér az eredetitől, a lépés falba ütközött, és a másolatot eldobjuk, a lépés nem történik meg. Ez két esetet fed le: a játékos falra lépett (és felülírta), vagy a doboz (illetve a dobozsor vége) falba ütközött (és felülírta).
5. **Elfogadás.** Különben a másolat tartalma átkerül az eredeti állapotba (`copy_state`), és a lépésszám eggyel nő.

## Egy pálya megnyerése 

A pálya akkor van megoldva, ha a célmezőn álló dobozok (`CT_BOX_ON_GOAL`) száma megegyezik az összes doboz számával (`game_won`). A célmezők számát nem kell ismerni: ha minden doboz célmezőn áll, a pálya megoldott.

A játék ablak minden billentyű feldolgozása után meghívja a `game_won` függvényt, és ha igaz, @ref EVENT_WONGAME eseményt küld a lépésszámmal. Az eredmény elmentése a győzelem ablak létrehozásakor történik (lásd @ref windows_page).