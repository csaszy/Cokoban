#ifndef WINDOW_WIN_H
#define WINDOW_WIN_H

#include <tui.h>

/**
 * @addtogroup windows_module
 * @{
 */

/**
 * @brief Felépíti a győzelem ablakot, és elmenti az eredményt.
 * 
 * @param root a szülő (az ablakkezelő)
 * @param event_system az eseményrendszer
 * @param player_name a játékos neve
 * @param level_name a megoldott pálya neve
 * @param move_count a pálya megoldásához szükségeltetett lépések száma
 */
void w_win_init(TuiObject *root, EventSystem *event_system, char *player_name, char *level_name, unsigned int move_count);

/** @} */

#endif