#ifndef WINDOW_CONSTANTS_H
#define WINDOW_CONSTANTS_H

#include <tui.h>

/**
 * @addtogroup windows_module
 * @{
 */

/** @brief A játékos nevének maximális hossza karakterben, nulltermináló nálkül. */
#define MAX_PLAYER_NAME_LENGTH 20

/** @brief A pálya nevének maximális hossza karakterben, nulltermináló nálkül. */
#define MAX_LEVEL_NAME_LENGTH 20

/** @brief A súgószövegek távolsága a képernyő bal és jobb szélétől. */
#define HINT_PADDING_X 2
/** @brief A súgószövegek távolsága a képernyő alsó és felső szélétől. */
#define HINT_PADDING_Y 1

/** @brief Egy súgó (egysoros felirat) állapota. */
typedef struct{
  char *text;   /**< A kiírandó szöveg. Nem másolódik, a súgó élete 
                alatt érvényesnek kell maradnia (ezért általában konstans literált). */
} HintState;

/**
 * @brief Az ablak hátterének festése sötétszürkére.
 * @details @ref TuiObject::render_action -ként használható.
 * 
 * @param self a kifestendő elem
 * @param s a képernyő, amire rajzol
 */
void wc_root_render_action(TuiObject *self, Screen *s);

/**
 * @brief Egy súgószöveg kirajzolása (feketén sötétszürke háttéren).
 * @details @ref TuiObject::render_action -ként használható. Az elem állapota
 *          @ref HintState kell legyen; ha nincs állapota, nem rajzol.
 * 
 * @param self a súgó elem
 * @param s a képernyő, amire rajzol
 */
void wc_hint_render_action(TuiObject *self, Screen *s);

/**
 * @brief Beállítja egy súgó szövegét és méretét.
 * @details Létrehozza a súgó @ref HintState állapotát, és az elem méretét a
 *          szöveg hosszára (egy sor) állítja.
 * 
 * @param hint a súgó elem
 * @param text a kiírandó szöveg, lásd @ref HintState::text
 */
void wc_set_hint_text_helper(TuiObject *hint, char *text);

/** @} */

#endif