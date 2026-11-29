#ifndef WINDOW_CONTEXT_H
#define WINDOW_CONTEXT_H

#include <tui.h>

/**
 * @defgroup windows_module Ablakok
 * @brief A játék képernyői és az őket kezelő ablakkezelő.
 * @details Minden ablak egy `w_<név>_init` függvény, amely felépíti a saját UI
 *          részfáját. Az ablakok belső függvényei (renderelők, eseménykezelők)
 *          csak a felület leírását adják, ezért nem szerepelnek az
 *          API-referenciában. Lásd @ref windows_page.
 * @{
 */

/**
 * @brief Létrehozza az ablakkezelőt, és megnyitja a kezdőképernyőt.
 * 
 * @param root a UI fa gyökere; mérete adja az ablakok méretét
 * @param event_system az eseményrendszer, amelyen az ablakok kommunikálnak
 */
void w_context_init(TuiObject *root, EventSystem *event_system);

/** @} */

#endif