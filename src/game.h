#ifndef GAME_H
#define GAME_H

#include <stdbool.h>

#include <vec2.h>

/**
 * @defgroup game_module Játéklogika
 * @brief A pálya adatai, betöltése és a lépések szabályai.
 * @{
 */

/**
 * @brief Egy pálya teljes játékállapota.
 */
typedef struct {
    i32Vec2 player;         /**< A játékos pozíciója (x: oszlop, y: sor). */
    i32Vec2 size;           /**< A pálya mérete (x: szélesség, y: magasság). */
    char **map;             /**< A térkép, `map[y][x]` indexeléssel; a cellák @ref Game_CellType értékek. */
    int wallcount;          /**< A falak száma. Collision chekingnél szükséges, a játék során nem változik. */
    int boxcount;           /**< A dobozok száma. */
    char *p_player_name;    /**< A játékos neve. */
    char *p_level_name;      /**< A pálya neve (a fájl neve kiterjesztés nélkül). Nem másolat, mint a játékosnév. */
    unsigned int move_count; /**< A sikeres lépések száma. */
} Game_State;

/**
 * @brief A térkép celláinak típusai.
 * @details A jelölések a Sokoban szabványos (`.xsb`) formátumát követik,
 *          lásd: http://sokoban.org/about_sokoban.php
 */
typedef enum {
    CT_MAN = '@',           /**< a játékos */
    CT_MAN_ON_GOAL = '+',   /**< a játékos egy célmezőn */
    CT_BOX = '$',           /**< doboz */
    CT_BOX_ON_GOAL = '*',   /**< doboz egy célmezőn */
    CT_WALL = '#',          /**< fal */
    CT_GOAL = '.',          /**< célmező */
    CT_FLOOR  = ' ',        /**< padló */
} Game_CellType;

/** @brief A játékos mozgásának iránya. */
typedef enum {
    DIR_UP = 0b00,      /**< fel */
    DIR_DOWN = 0b11,    /**< le */
    DIR_LEFT = 0b01,    /**< balra */
    DIR_RIGHT = 0b10    /**< jobbra */
} Game_Direction;

/**
 * @brief Megpróbálja a játékost a megadott irányba léptetni.
 * @details A lépést egy másolaton hajtja végre, és csak akkor fogadja el, ha a
 *  falak száma nem változott. Az útban álló dobozt (vagy egymás melletti
 *  dobozok sorát) a játékos eltolja. A részletes működést a @ref game_page
 *  írja le.
 * 
 * @param dir A lépés iránya.
 * @param state a játékállapot; csak sikeres lépés esetén módosul 
 * @return 0, ha a lépés megtörtént, 1, ha falba ütközött, és az állapot változatlan maradt.
 */
int game_move_player(Game_Direction dir, Game_State *state);
/**
 * @brief Megvizsgálja, hogy a pálya meg van-e oldva
 * 
 * @param game_state a vizsgált játékállapot
 * @return `true`, ha minden doboz célmezőn áll
 */
bool game_won(Game_State *game_state);

/**
 * @brief Betölti a pályát az `assets/levels/<level_name>.xsb` fájlból, és kezdőállapotba állítja a játékot.
 * @details A mapnek a függvény új memóriát foglal, ezért ha az állapotban már
 *          van map (például újraindításkor), azt előtte fel kell szabadítani
 *          a @ref game_free_game_state_internals -szel. A pályafájlnak újsor
 *          karakterrel kell végződnie, és zártnak kell lennie.
 * 
 * @param state a kitöltendő állapot (nem NULL)
 * @param level_name a pálya neve, kiterjesztés nélkül. A mutatott szöveg
 *        nem másolódik, a játék végéig érvényesnek kell maradnia
 * @param player_name a játékos neve (ugyanúgy nem másolódik)
 * @return @p state, vagy NULL, ha a fájl nem nyitható meg
 */
Game_State *game_setup_game_state(Game_State *state, char *level_name, char *player_name);
/**
 * @brief Felszabadítja a játékállapot map mezőjét.
 * 
 * @param game_state pointer egy @ref Game_State -re
 */
void game_free_game_state_internals(void *game_state);

/** @} */

#endif