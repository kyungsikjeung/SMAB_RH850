/***********************************************************************************************************************
* File Name        : rte_scheduler.h
* Description      : RTE Scheduler component interface
* Author           : Generated for layered architecture
***********************************************************************************************************************/

#ifndef RTE_SCHEDULER_H
#define RTE_SCHEDULER_H

/***********************************************************************************************************************
Includes
***********************************************************************************************************************/
#include "rte_types.h"

/***********************************************************************************************************************
Function Prototypes
***********************************************************************************************************************/

/**
 * @brief Initialize the RTE Scheduler component
 * @return RteStatusType - RTE_E_OK if successful, error code otherwise
 */
RteStatusType Rte_Scheduler_Init(void);

/**
 * @brief Start the scheduler
 * @return RteStatusType - RTE_E_OK if successful, error code otherwise
 */
RteStatusType Rte_Scheduler_Start(void);

/**
 * @brief Stop the scheduler
 * @return RteStatusType - RTE_E_OK if successful, error code otherwise
 */
RteStatusType Rte_Scheduler_Stop(void);

/**
 * @brief Add a task to the scheduler
 * @param config - Pointer to task configuration
 * @return RteStatusType - RTE_E_OK if successful, error code otherwise
 */
RteStatusType Rte_Scheduler_AddTask(const RteSchedulerConfigType* config);

/**
 * @brief Remove a task from the scheduler
 * @param task_id - Task identifier to remove
 * @return RteStatusType - RTE_E_OK if successful, error code otherwise
 */
RteStatusType Rte_Scheduler_RemoveTask(uint8 task_id);

/**
 * @brief Get scheduler status
 * @return RteSystemStateType - Current scheduler state
 */
RteSystemStateType Rte_Scheduler_GetStatus(void);

/**
 * @brief Task scheduler main function (called from timer interrupt)
 * @note This function should be called periodically (e.g., 1ms)
 */
void Rte_Scheduler_MainFunction(void);

#endif /* RTE_SCHEDULER_H */