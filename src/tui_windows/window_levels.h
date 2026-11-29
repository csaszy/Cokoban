#ifndef WINDOW_LEVELS_H
#define WINDOW_LEVELS_H

#include <tui.h>

/**
 * @addtogroup windows_module
 * @{
 */

/**
 * @brief Felépíti a pályaválasztót.
 * 
 * @param root a szülő (az ablakkezelő)
 * @param event_system az eseményrendszer
 */
void w_levels_init(TuiObject *root, EventSystem *event_system);

/** @} */

#endif