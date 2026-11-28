# A _vec2_ könyvtár leírása {#vec2_doc}

## Célja

A könytár célja egy egyszerű, 2 dimenziós vektor típus, és az ezen végezhető műveletek implementálása. Más könyvtáraktól függetlenül is használható. A felületét a @ref vec2_module csoport foglalja össze.

## Működése

### Az adattípus

Az @ref i32Vec2 egy két `int` mezőt (@ref i32Vec2::x és @ref i32Vec2::y) tartalmazó struktúra. A nevében az `i32` arra utal, hogy a komponensek egész számok. A típus szándékosan kicsi, ezért a függvények érték szerint kapják és adják vissza. 

### Műveletek

A @ref i32vec2_create a megadott komponensekből állít össze egy vektort.

Az @ref i32vec2_add és az @ref i32vec2_sub két vektor összegét, illetve különbségét adja vissza.