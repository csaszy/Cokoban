#ifndef WINDOW_GAME_H
#define WINDOW_GAME_H

#include <tui.h>

/**
 * @addtogroup windows_module
 * @{
 */

/**
 * @brief Felépíti a játék ablakot, és betölti a pályát.
 * 
 * @param root a szülő (az ablakkezelő)
 * @param level_name A betöltendő pálya neve. Nem másolódik, az ablak élete
 *        alatt érvényesnek kell maradnia.
 * @param player_name a játékos neve 
 * @param event_system az eseményrendszer
 */
void w_game_init(TuiObject *root, char *level_name, char *player_name, EventSystem *event_system);

/** @} */

#endif