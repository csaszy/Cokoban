
# A program felépítése {#architecture_page}

## Rétegek

A program három, jól elkülönülő részből áll:

* a **TUI könyvtár** (@ref tui_doc) adja a UI elemek fáját, a renderelést és az eseményrendszert. A játékról semmit sem tud;
* az **ablakok** (`src/tui_windows`, lásd @ref windows_page) a TUI elemeiből felépített képernyők, amelyek csak eseményeken keresztül kapcsolódnak egymáshoz;
* a **játéklogika** (`src/game.c`, lásd @ref game_page) a pálya adatait és a lépések szabályait kezeli. A megjelenítésről nem tud.

A `main.c` köti össze őket:

```
 main.c --billentyuk--> EventSystem --esemenyek--> window_context
                                                       |
                                       letrehozza/torli|
                                                       v
                                              az aktiv ablak (window_*)
                                                       |
                                                       | hasznalja
                                                       v
                                                   game.c (jateklogika)
```

## A program menete

A program belépési pontja a `main` függvény, ami a `main_game_loop` függvényt hívja. Ez a következő lépéseket végzi:

1. **A terminál méretének lekérdezése.** A Windows API-val kiolvassa a látható terminálablak méretét.
2. **A @ref Screen létrehozása** a kiválasztott mérettel (@ref tui_create_screen).
3. **A gyökér @ref TuiObject létrehozása**, amelynek mérete a képernyő mérete. Ez a UI fa gyökere.
4. **Az @ref EventSystem létrehozása** (@ref tui_create_event_system).
5. **Az ablakkezelő felépítése** a @ref w_context_init hívásával. Ez létrehozza a `window_context` objektumot, és elindítja a kezdőképernyőt.
6. **Főciklus**: addig fut, amíg a felhasználó ki nem lép:
7. **Kilépés.** A @ref tui_free_tuiobj felszabadítja a teljes UI fát (az ablakok állapotaival együtt), majd a @ref tui_free_screen és a @ref tui_free_event_system következik.

A főciklus **billentyűvezérelt**: a `econio_getch` addig vár, amíg a játékos le nem nyom egy billentyűt, ezért a program várakozás közben nem terheli a processzort, és nincs szükség időzítőre. Ez a lépésenként haladó Sokobannál elegendő, mert a képernyő csak billentyű hatására változhat. A renderelés a ciklus elején van, ezért az első kép még billentyű nélkül is megjelenik.

A **Q** billentyű kezelése a főciklusban történik, mielőtt az esemény eljutna bármelyik ablakhoz, ezért a kilépés minden ablakban azonos módon működik.

## Eseményfolyam

Az ablakok **nem ismerik egymást**. Ha egy ablak másikat szeretne megnyitni, nem hívja közvetlenül annak létrehozó függvényét, hanem eseményt küld, a váltást pedig a `window_context` végzi (lásd @ref windows_page). Így egy ablak nem tud a többiről, és egy új ablak hozzáadása egy helyen igényel módosítást.

Példa: a játékos Enterrel elindít egy pályát a pályaválasztóban:

```
Enter lenyomasa
   |
   v
main: EVENT_KEYPRESS bekerült az event_queue-ba 
   |
   v
tui_dispatch_events_in_queue
   |-- a kijelolt gomb (button_on_event) kezeli az Entert:
   |      EVENT_STARTGAME (palyanev) bekerült az event_queue-ba
   |
   |-- EVENT_STARTGAME --> window_context_on_event
          1. a palyanev atmasolasa a kontextus allapotaba (globális állapotba)
          2. tui_remove_and_free_all_child(kontextus): a palyavalaszto megszunik
          3. w_game_init(...): a jatek ablak felepul
   v
kovetkezo tui_render: a jatek ablak jelenik meg
```

Néhány fontos megjegyjés az eseményrendszerrel kapcsolatban:

* **Egy esemény a fa minden elemén végigmegy.** A bejárás mélységi, és a gyermekek megelőzik a szülőt: egy elem eseménykezelője csak azután fut le, hogy a gyermekei már megkapták az eseményt. Nincs külön feliratkozói lista, a „feliratkozás” annyit jelent, hogy az elemnek van eseménykezelője (@ref tui_events_subscribe). Ezért egy felszabadított elem nem kaphat több eseményt. Az eseménykezelők először mindig az esemény típusát vizsgálják meg.
* **Az eseménysor FIFO.** A @ref tui_dispatch_events_in_queue addig dolgozza fel az event_queue-t, amíg az ki nem ürül. Ennek köszönhetően egy event feldolgozása közben is lehet új eseményeket küldeni, amelyek a jelenlegi után szintén feldolgozásra kerülnek.