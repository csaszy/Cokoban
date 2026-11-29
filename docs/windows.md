
# Az ablakok {#windows_page}

## Mi is egy "ablak" 

Az „ablak” ebben a projektben egy olyan UI részfa, amely **az egész képernyőt kitölti**, és egyszerre mindig csak egy létezik belőle. Az ablakok a `src/tui_windows` mappában vannak, mindegyik egy `window_<név>.c` és `window_<név>.h` fájlpár, amelyek egy `w_<név>_init` függvényt adnak. Ez a függvény felépíti az ablak UI részfáját a megadott szülő alatt, beállítja a renderelő és eseménykezelő függvényeket, és létrehozza az ablak állapotát.

Az ablak megszüntetése nem az ablak dolga: ezt a `window_context` végzi a @ref tui_remove_and_free_all_child hívásával, ami rekurzívan felszabadítja az ablak összes elemét és azok állapotát (a @ref TuiObject::state_free_action függvényeken keresztül).

**Fontos megjegyzés:** Az ablakok `.c` fájljaiban lévő belső függvények (a renderelő és az eseménykezelő callbackek, a segédfüggvények) nincsenek külön dokumentálva az API-referenciában: ezek csak az adott ablak felületét írják le (milyen elemek vannak, hogyan rajzolódnak ki, melyik billentyűre mit csinálnak). Az ablakok működését az alábbi ablakleírások mutatják be, a referencia (@ref windows_module) pedig csak a `w_*_init` belépési pontokat és a közös elemeket tartalmazza.

## A window_context

A `window_context` (@ref w_context_init) egyetlen @ref TuiObject, amely a UI fában közvetlenül a gyökér alatt van, a méretét a gyökértől kapja, és az aktív ablak az ő gyermeke. Két feladata van:

1. **Ablakot vált.** Feliratkozik az ablakváltó eseményekre, és ha egy ilyen megérkezik, felszabadítja az aktív ablakot, és létrehozza a következőt.
2. **Globális állapotot tárol.** Állapota (`WindowContextState`) a játékos nevét és a kiválasztott pálya nevét tartalmazza. Ezekre azért van szükség, mert az ablakok megszűnnek, de az adatnak tovább kell élnie (pl.: a játékos nevét a kezdőképernyő kéri be, de a játék és a győzelem ablak használja).

Az ablakváltás szabályai:

| Esemény | Ki küldi | Mit csinál a context |
|---------|----------|----------------------|
| @ref EVENT_FINISHED_START | kezdőképernyő | elmenti a játékos nevét, megnyitja a pályaválasztót |
| @ref EVENT_GOTOLEVELSELECET | játék, dicsőséglista, győzelem | megnyitja a pályaválasztót |
| @ref EVENT_GOTOSCOREBOARD | pályaválasztó | elmenti a pálya nevét, megnyitja a dicsőséglistát |
| @ref EVENT_STARTGAME | pályaválasztó | elmenti a pálya nevét, elindítja a játékot |
| @ref EVENT_WONGAME | játék | megnyitja a győzelem ablakot a lépésszámmal |

Minden váltás ugyanazt a mintát követi: 1) a küldő által hordozott adatok átmásolása a context állapotába, 2) az aktív ablak felszabadítása, 3) az új ablak létrehozása. 

## Az ablakok

### Kezdőképernyő (window_start)

**Célja:** a játékos nevének bekérése.

**Nagyvonalú felépítése:**
```
window_root
  title        a "COKOBAN" felirat
  name_hint    "Add meg a neved:"
  name_field   a névmező (állapota: NamefieldData)
  hint         "(Nyomj [Enter]-t a kezdeshez!)"
```

* **Állapot:** a `NamefieldData` egy @ref MAX_PLAYER_NAME_LENGTH bájtos buffer a begépelt névnek.
* **Fogadott események:** a `name_field` billentyűket kap. A Backspace törli az utolsó karaktert, az Enter (nem üres névvel) elküldi a nevet, minden más billentyű bekerül a névbe, amíg a név nem éri el a @ref MAX_PLAYER_NAME_LENGTH karakter limitet.
* **Küldött események:** @ref EVENT_FINISHED_START a névvel.

### Pályaválasztó (window_levels)

**Célja:** pálya kiválasztása, indítása, vagy a dicsőséglistájának megnyitása.

**Nagyvonalú felépítése:**
```
window_root          (állapota: Levels_RootState)
  hint_select, hint_scoreboard, hint_start, hint_quit
  level_list         a lista területe
    gomb 1          (állapota: Levels_ButtonState)
    gomb 2          (állapota: Levels_ButtonState)
    ...          
    gomb n          (állapota: Levels_ButtonState)
```

* **Betöltés:** a gombokat az `assets/levels.txt` sorai alapján hozza létre, soronként egyet. A gombon megjelenített szöveg az adott pálya fájl neve (kiterjesztés nélkül).
* **Kijelölés:** a `Levels_RootState` tárolja a kijelölt gombot (`selected_child`) és a lista elemét. Maguk a gombok kétirányú láncolt listát alkotnak: minden gomb állapota tartalmazza az előtte és a mögötte lévő gombra mutató pointert (`dir_up`, `dir_down`). A fel és le nyíl ezeket követi, az első gomb fölött és az utolsó gomb alatt a kijelölés nem mozdul.
* **Görgetés:** ha a kijelölt gomb kikerülne a lista területéből, az összes gomb `offset.y` értéke eggyel eltolódik. A lista területén kívül eső gombokat a TUI renderelése magától levágja (@ref tui_putc).
* **Fogadott események:** a gyökér a fel és le nyilakat kezeli. Minden gomb megkapja a billentyűket, de csak a kijelölt gomb reagál az Enterre és a D billentyűre.
* **Küldött események:** @ref EVENT_STARTGAME (Enter) és @ref EVENT_GOTOSCOREBOARD (D), mindkettő a gomb szövegével mint pályanévvel.

### Játék (window_game)

**Célja:** a kiválasztott pálya lejátszása.

**Nagyvonalú felépítése:**
```
window_root       (állapota: Game_State)
  game_view       a pálya megjelenítése (állapota: GameViewState)
  hint1, hint2, hint3
```

* **Állapot:** az ablak gyökerének állapota MAGA a @ref Game_State (lásd @ref game_page). A felszabadításkor a @ref game_free_game_state_internals szabadítja fel a pálya térképét. A `game_view` állapota csak egy pointer erre a játékállapotra, hogy a szülőt ne kelljen a fán keresztül elérnie.
* **Megjelenítés:** a `game_view` a pálya minden celláját **két karakter szélesen** rajzolja ki (a cella karaktere és egy space). A terminál karakterei körülbelül kétszer olyan magasak, mint szélesek, így a pálya ettől lesz közel négyzetes. A renderelés csak olvassa az állapotot.
* **Fogadott események:** a gyökér a nyilakat (lépés), az R billentyűt (újraindítás: a térkép felszabadítása és újratöltése), az Esc billentyűt és a C billentyűt kezeli. A C egy tesztelési segédfunkció: azonnal @ref EVENT_WONGAME eseményt küld az aktuális lépésszámmal, a pálya megoldása nélkül. Minden billentyű feldolgozása után az ablak ellenőrzi, hogy megnyerték-e a pályát.
* **Küldött események:** @ref EVENT_GOTOLEVELSELECET (Esc), @ref EVENT_WONGAME (a pálya megoldásakor, a lépésszámmal).

### Győzelem (window_win)

**Célja:** a győzelem jelzése és az eredmény mentése.

**Nagyvonalú felépítése:**
```
window_root
  title    a "GG" felirat
  hint     "[Enter] a folyatatashoz"
```

* **Eredmény mentése:** az eredményt maga az ablak létrehozása menti el (`w_win_init`), vagyis az ablak megnyílásakor.
* **Fogadott események:** Enter.
* **Küldött események:** @ref EVENT_GOTOLEVELSELECET.

### Dicsőséglista (window_scoreboard)

**Célja:** egy pálya eredményeinek megjelenítése.

**Nagyvonalú felépítése:**
```
window_root          (állapota: Scoreboard_RootState)
  score_list         az eredmények listája (állapota: Scoreboard_ScoreListState)
  hint_title, hint_back, hint_quit
```

* **Állapot:** az eredményeket egy @ref Darr tárolja `Score` elemekkel (név és lépésszám). A lista felszabadításáról az ablak állapotának felszabadító függvénye gondoskodik.
* **Betöltés:** az ablak megnyitásakor beolvassa a pálya eredményfájlját, majd lépésszám szerint növekvő sorrendbe rendezi (`qsort`). Az eredményeket a `score_list` objektum rajzolja ki „név: N lepes” alakban. A lista területén kívül eső sorok a renderelés levágása miatt nem látszanak.
* **Fogadott események:** Esc.
* **Küldött események:** @ref EVENT_GOTOLEVELSELECET.

## Az eredmények tárolása

Minden pályához egy szöveges fájl tartozik, `assets/scoreboard/<pályanév>.txt`, soronként egy eredménnyel. Pl.:

```
42 Aladar 
57 Bela
38 Cecil
...
```

Egy sor a lépésszámot, egy szóközt és a játékos nevét tartalmazza (a név szóközt is tartalmazhat, mert a lépésszám az első szóközig tart).

A mentés **csak hozzáfűzés** (`fopen` `"a"` móddal): egy győzelem egyetlen sor hozzáírását jelenti. A rendezés és a megjelenítés a betöltéskor történik, a memóriában. 