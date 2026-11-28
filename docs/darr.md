# A _darr_ könyvtár leírása {#darr_doc}

## Célja

A projektben több helyen is szükség van olyan listára, amelynek az elemszáma előre nem ismert, pl.: a @ref tui_doc "TUI" fa egy elemének gyermekei, az eseménysor vagy a ranglista beolvasott sorai, stb. Ennek a könyvárnak a feladata a tömbök kezelésének leegyszerűsítése (pl.:a hívónak nem kell foglalkoznia a memóriaterület lefoglalásával, növelésével utáni elemmozgatással, stb.). A könyvtár a projekt többi részétől függetlenül, önmagában működőképes. A felületét a @ref darr_module csoport foglalja össze.

## Működése

### Felépítés

A lista a @ref Darr struktúrára épül. Ez nem tárolja közvetlenül az elemeket, csak egy `void *` típusú @ref Darr::data pointert az elemeket tartalmazó, összefüggő memóriaterületre, valamint három számot: az elemek méretét (@ref Darr::member_size), a jelenlegi elemszámot (@ref Darr::arr_size) és a lefoglalt területre elférő elemek számát (@ref Darr::capacity). Mivel az elemtípus a létrehozáskor adott bájtméretként jelenik meg, ugyanaz a kód egész számokat, struktúrákat és pointereket is tárolhat. Ennek az ára, hogy a típusellenőrzést a fordító nem tudja elvégezni, a hívónak kell a visszakapott `void *` pointert a megfelelő típusra alakítania.

A listát a @ref darr_create hozza létre (@ref DARR_INITIAL_CAPACITY elemre elég hellyel), és a @ref darr_free szabadítja fel. Utóbbi a lista két foglalását, a @ref Darr struktúrát és az adatterületet szabadítja fel. Ha az elemek maguk is pointerek, az általuk mutatott adatok felszabadítása a hívó dolga.

### Elem hozzáadása

A @ref darr_push az új elem bájtjait átmásolja a lista végére, vagyis az elem értéke másolódik. Pointerek tárolásakor tehát a pointer *címét* kell átadni. Ha betelt a lefoglalt terület, a lista a kapacitását megduplázza és `realloc`-kal új helyre költözik. 

### Elemek elérése és a pointerek érvényessége

A @ref darr_get az adott indexű elemre mutató pointert ad vissza, nem másolatot, így az elem helyben módosítható. Itt azonban vigyázni kell, hiszen a lehetséges átméretezés miatt a visszaadott pointer a következő @ref darr_push hívásig érvényes, utána az elem máshol lehet. Ez a @ref tui_doc "TUI" könyvtár tervezésénél is szerepet játszott. A @ref TuiObject gyermekei listája ezért az objektumok *pointereit* tárolja, nem magukat az objektumokat, így a lista átméretezése után is érvényes marad minden kívülről tárolt pointer. 

Az index ellenőrzése nincs beépítve, ezért a hívónak a @ref darr_size segítségével kell biztosítania, hogy az index a listán belül legyen.

### Törlés

A @ref darr_remove a törölt elem mögötti elemeket eggyel előre tolja, így a lista továbbra is összefüggő marad. Az utolsó elem törlése estén, csak az elemszámot csökkenti. A lista a kapacitását törléskor nem változtatja. 

### Keresés

A @ref darr_index_of lineárisan végigmegy a listán, és az első olyan elem indexét adja vissza, amely bájtról bájtra megegyezik a keresett értékkel, -1-et, ha nincs ilyen. 

### Hibakeresés

A @ref darr_print az elemeket hexadecimális bájtokként írja ki, ami a lista tartalmának gyors ellenőrzésére szolgál.