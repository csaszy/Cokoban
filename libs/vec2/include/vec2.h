#ifndef VEC2_H
#define VEC2_H

/**
 * @defgroup vec2_module vec2 library 
 * @brief 2 dimenziós vektor adattípus és a hozzá tartozó funkciók megvalósítása.
 * @{
 */

/** @brief Két egész számból álló, 2 dimenziós vektor. */
typedef struct{
	int x, y;
}i32Vec2;

/**
 * @brief Létrehoz egy vektort a megadott komponensekből.
 * 
 * @param x vízszintes komponens
 * @param y függőleges komponens
 * @return az új vektor (by value!)
 */ 
i32Vec2 i32vec2_create(int x, int y);
/**
 * @brief Összeadja a paraméterekben megadott vektorokat.
 * @param v1 egyik vektor
 * @param v2 másik vektor
 * @return összegvektor
 */
i32Vec2 i32vec2_add(i32Vec2 v1, i32Vec2 v2);
/**
 * @brief Kivonja a második vektort az elsőből.
 * 
 * @param v1 kisebbítendő
 * @param v2 kivonandó
 * @return különbségvektor
 */
i32Vec2 i32vec2_sub(i32Vec2 v1, i32Vec2 v2);

/** @} */

#endif
