
# Felhasználói dokumentáció {#user_docs_page}

## A játék leírása

A pályán falak, dobozok és célmezők vannak. A feladat az, hogy a játékos minden dobozt rátolja az egyik célmezőre. Fontos, hogy a dobozokat csak tolni lehet, húzni nem. Természetesen a falak mind a játékos, mind a dobozok mozgását akadályozzák. Ha a játékos olyan lépést kísérel meg, amelyik falnak ütközne, a lépés nem hajtódik végre.
Fontos megemlíteni, hogy ez a megvalósítás annyiban tér el az eredeti játéktól, hogy itt egymás után több dobozt is lehet tolni egyszerre. (Tesztelés során így élvezhetőbbnek mutatkozott a játékmenet.) 

A játékos jelölései a képernyőn:

| Jel | Jelentése |
|-----|-----------|
| `#` | fal |
| `@` | játékos |
| `+` | játékos célmezőn |
| `$` | doboz |
| `*` | doboz egy célmezőn |
| `.` | célmező |

## A menürendszer

A program indításokar nem egyből a játék fogadja a felahsználót, hanem a menürendszer első *ablaka*. Ez azért lett így kialakítva, hogy a felhasználó ki tudja választani a pályát amin játszani szeretne, meg tudja adni a játékosnevét és képes legyen megtekinteni a dicsőséglistákat.  
Az egész menürendszer *ablakokra* lett felosztva. Mindegyiknek megvan a maga szerepe/feladata.
A program egyszerre mindig egy ablakot mutat, az áthaladás pedig az alábbi módon történik:

| Ablak | Gomb vagy esemény | Következő ablak |
|-------|-------------------|-----------------|
| Kezdőképernyő | Enter (kitöltött névvel) | Pályaválasztó |
| Pályaválasztó | Enter | Játék (a kiválasztott pályával) |
| Pályaválasztó | D | Dicsőséglista (a kiválasztott pályáé) |
| Játék | Esc | Pályaválasztó |
| Játék | a pálya megoldása | Győzelem |
| Győzelem | Enter | Pályaválasztó |
| Dicsőséglista | Esc | Pályaválasztó |
| bármelyik | Q | kilépés a programból |

Alább következik az egyes ablakok részletesebb bemutatása.

### Kezdőképernyő

Indításkor a felhasználónak meg kell adni a játékosnevét. A név legfeljebb 20 karakter hosszú lehet. A **Backspace** törli az utolsó karaktert, az **Enter** jóváhagyja a nevet, és továbblép a pályaválasztóra. Üres névvel az Enter nem lép tovább. 

### Pályaválasztó

A képernyő közepén látható a pályák listája. A kiválasztott pálya fehér háttérrel van kiemelve.

| Billentyű | Mi történik |
|-----------|-------|
| fel / le nyilak | a kijelölés mozgatása a listában |
| Enter | a kijelölt pálya elindítása |
| D | a kijelölt pálya dicsőséglistájának megnyitása |
| Q | kilépés |

### Játék

A kiválasztott pálya a képernyő közepén jelenik meg.

| Billentyű | Mi történik |
|-----------|-------|
| nyilak | a játékos mozgatása (és a doboz/dobozok tolása) a megfelelő irányba |
| R | a pálya újraindítása az elejéről |
| Esc | vissza a pályaválasztóra |
| Q | kilépés |
| C | a pálya azonnali megoldása (tesztelési segédfunkció, lásd lent) |

**Lépések számolása:** minden végrehajtott lépés számít. A lépésszám a pálya megoldása után a dicsőséglistában jelenik meg.

A játékos akkor nyer ha minden dobozt eljuttatott egy célmezőre. Ekkor a program automatikusan a győzelem ablakra lép.

**A C billentyű tesztelésre szolgál.** Megnyomására a program úgy veszi, mintha a pálya meg lenne oldva. Átlép a győzelem ablakra, és az eddig megtett lépésszámmal elmenti az eredményt a pálya dicsőséglistájára.

### Győzelem

A program egy „GG” felirattal gratulál a játékosnak ezért az elképesztő teljesíményért, és  automatikusan elmenti a játékos nevét illetve a lépések számát a pálya dicsőséglistájába. Az **Enter** a pályaválasztóra vezet vissza.

### Dicsőséglista

Az ablak az adott pálya eredményeit mutatja [név: lépésszám] formában, a legkevesebb lépéssel megoldott eredménnyel kezdve. Ugyanaz a játékos többször is szerepelhet.

| Billentyű | Mi történik |
|-----------|-------|
| Esc | vissza a pályaválasztóra |
| Q | kilépés |
