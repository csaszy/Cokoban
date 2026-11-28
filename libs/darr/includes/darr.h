#ifndef DARR_H
#define DARR_H

/**
 * @defgroup darr_module darr library
 * @brief Dinamikus listát megvalósító könyvtár.
 * @{
 */

/** @brief A lista kezdeti kapacitása */
#define DARR_INITIAL_CAPACITY 8

/** @brief Dinamikus lista */
typedef struct Darr{
  unsigned int member_size; /**< Egy elem mérete bájtban. */
  unsigned int arr_size;    /**< A listában tárolt elemek száma. */
  unsigned int capacity;    /**< A lista kapacitása */
  void *data;               /**< Az elemeket tartalmazó memóriaterület kezdete. */
} Darr;


/**
 * @brief Létrehoz egy üres listát.
 * 
 * @param member_size egy elem mérete bájtban
 * @return pointer az új listára
 */
Darr *darr_create(int member_size);
/**
 * @brief Felszabadítja a listát és az elemeket tároló területet.
 * 
 * @param arr A felszabadítandó lista.
 */
void darr_free(Darr *arr);
/**
 * @brief Visszaad egy pointert a lista adott indexű elemére.
 * 
 * @param arr a lista amiben keresünk
 * @param index az elem indexe (!nincs ellenőrizve)
 * @return pointer a lista indexedik elemére
 */
void *darr_get(Darr *arr, int index);
/**
 * @brief Visszaadja a lista elemeinek számát.
 * 
 * @param arr a lista
 * @return az elemek száma
 */
int darr_size(Darr *arr);
/**
 * @brief Új elemet másol a lista végére.
 * 
 * @param arr a lista
 * @param value pointer a hozzáadandó elemre
 * @return pointer magára a listára (ha esetleg láncolni szeretnénk)
 */
Darr *darr_push(Darr *arr, void *value);
/**
 * @brief Kivesz az indexedik elemet a listából.
 * 
 * @param arr a lista
 * @param index a törlendő elem indexe
 */
void darr_remove(Darr *arr, unsigned int index);
/**
 * @brief Megkeresi a megadott elem első előfodulásának indexét.
 * 
 * @param arr a lista
 * @param value pointer a keresett elemre
 * @return az elem indexe, vagy -1 ha az nem található
 */
int darr_index_of(Darr *arr, void *value);

/**
 * @brief Kiírja a lista elemeit.
 * @param arr a lista
 */
void darr_print(Darr *arr);

/** @} */

#endif