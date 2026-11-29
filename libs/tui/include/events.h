#ifndef EVENTS_H
#define EVENTS_H

#include <econio/econio.h>
#include <darr.h>

/**
 * @addtogroup tui_module 
 * @brief TUI eventek.
 * @{
 */

/**
 * @brief Az események típusai.
 */
typedef enum TUI_EVENT_TYPE{
  EVENT_KEYPRESS,         /**< Billentyűlenyomás, lásd: @ref TUI_KeypressEvent. */
  EVENT_FINISHED_START,   /**< A start window végzett, lásd: @ref TUI_FinishedStartEvent. */
  EVENT_GOTOLEVELSELECET, /**< A pályaválasztó window megjelenítése, lásd: @ref TUI_GoToLevelSelectEvent. */
  EVENT_GOTOSCOREBOARD,   /**< A ranglista window megjelenítése, lásd: @ref TUI_GoToScoreboard. */
  EVENT_STARTGAME,        /**< A játék indítása, lásd: @ref TUI_StartGameEvent. */
  EVENT_WONGAME           /**< A játékos nyert, lásd: @ref TUI_WonGame. */
} TUI_EVENT_TYPE;

/** @brief Billentyűlenyomás esemény. */
typedef struct {
  TUI_EVENT_TYPE type;
  EconioKey key;  /**< A lenyomott billentyű. */ 
} TUI_KeypressEvent; 

/** @brief A start window végzett esemény. */
typedef struct {
  TUI_EVENT_TYPE type;
  char *player_name; /**< A megadott játékosnév mint nullterminált string */
} TUI_FinishedStartEvent; 

/** @brief A pályaválasztó window megjelenítése esemény. */
typedef struct {
  TUI_EVENT_TYPE type;
} TUI_GoToLevelSelectEvent; 

/** @brief A ranglista window megjelenítése esemény. */
typedef struct {
  TUI_EVENT_TYPE type;
  char *level_name; /**< A kiválasztott pálya neve mint nullterminált string */
} TUI_GoToScoreboard; 

/** @brief Játék indítása egy pályán. */
typedef struct {
  TUI_EVENT_TYPE type;
  char *level_name; /**< A kiválasztott pálya neve mint nullterminált string */
} TUI_StartGameEvent; 

/** @brief A pálya megnyerését jelző esemény. */
typedef struct {
  TUI_EVENT_TYPE type;
  unsigned int move_count; /**< A megoldáshoz szükségeltetett lépések száma */
} TUI_WonGame; 

/** @brief Az összes eseménytípust egy típusként kezelhetővé tevő union.  */
typedef union {
  TUI_EVENT_TYPE type;                     
  TUI_KeypressEvent keypress;             /**< Érvényes, ha @ref EVENT_KEYPRESS. */ 
  TUI_FinishedStartEvent finsihed_start;  /**< Érvényes, ha @ref EVENT_FINISHED_START. */
  TUI_GoToLevelSelectEvent level_select;  /**< Érvényes, ha @ref EVENT_GOTOLEVELSELECET. */
  TUI_GoToScoreboard scoreboard;          /**< Érvényes, ha @ref EVENT_GOTOSCOREBOARD. */ 
  TUI_StartGameEvent start_game;          /**< Érvényes, ha @ref EVENT_STARTGAME. */
  TUI_WonGame won_game;                   /**< Érvényes, ha @ref EVENT_WONGAME. */
} TUI_Event;

/** @brief Az eseménysort tároló objektum.  */
typedef struct{
    Darr *event_queue; /**< @ref TUI_Event elemeket tároló FIFO lista. */
} EventSystem;

/**
 * @brief Létrehoz egy új eseményrendszert.
 * 
 * @return az új eseményrendszer 
 */
EventSystem *tui_create_event_system();
/**
 * @brief Felszabadítja az eseményrendszert és az esetlegesen benne maradt eseményeket.
 * 
 * @param event_system a felszabadítandó objektum
 */
void tui_free_event_system(EventSystem *event_system);

/** @} */
#endif