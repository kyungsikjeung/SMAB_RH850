/***********************************************************************************************************************
* File Name        : app_main.h
* Description      : Application main interface
* Author           : Generated for layered architecture
***********************************************************************************************************************/

#ifndef APP_MAIN_H
#define APP_MAIN_H

/***********************************************************************************************************************
Includes
***********************************************************************************************************************/
#include "rte_types.h"

/***********************************************************************************************************************
Function Prototypes
***********************************************************************************************************************/

/**
 * @brief Application main function
 */
void app_main(void);

/**
 * @brief Application initialization
 * @return RteStatusType - Status of the operation
 */
RteStatusType app_init(void);

/**
 * @brief Application cyclic task
 * Called continuously in main loop
 */
void app_cyclic_task(void);

/**
 * @brief Application shutdown
 * @return RteStatusType - Status of the operation
 */
RteStatusType app_shutdown(void);

#endif /* APP_MAIN_H */