#ifndef WINDOW_START_H
#define WINDOW_START_H

#include <tui.h>

/**
 * @addtogroup windows_module
 * @{
 */

/**
 * @brief Felépíti a kezdőképernyőt, ahol a játékos megadja a nevét.
 * 
 * @param root a szülő (az ablakkezelő)
 * @param event_system az eseményrendszer
 */
void w_start_init(TuiObject *root, EventSystem *event_system);

/** @} */

#endif