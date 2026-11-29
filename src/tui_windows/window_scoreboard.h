#ifndef WINDOW_SCOREBOARD_H
#define WINDOW_SCOREBOARD_H

#include <tui.h>

/**
 * @addtogroup windows_module
 * @{
 */

/**
 * @brief Felépíti a dicsőséglista ablakot egy pályához.
 * 
 * @param root a szülő (az ablakkezelő)
 * @param level_name a pálya neve, amelynek az eredményeit mutatja
 * @param event_system az eseményrendszer
 */
void w_scoreboard_init(TuiObject *root, char *level_name, EventSystem *event_system);

/** @} */

#endif