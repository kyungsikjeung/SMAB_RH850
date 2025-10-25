/***********************************************************************************************************************
* File Name        : app_tasks.h
* Description      : Application tasks interface
* Author           : Generated for layered architecture
***********************************************************************************************************************/

#ifndef APP_TASKS_H
#define APP_TASKS_H

/***********************************************************************************************************************
Function Prototypes
***********************************************************************************************************************/

/**
 * @brief 1ms periodic task
 * High priority task for time-critical operations
 */
void app_task_1ms(void);

/**
 * @brief 10ms periodic task
 * Medium priority task for regular control operations
 */
void app_task_10ms(void);

/**
 * @brief 100ms periodic task
 * Medium priority task for monitoring and diagnostics
 */
void app_task_100ms(void);

/**
 * @brief 1000ms periodic task
 * Low priority task for background operations
 */
void app_task_1000ms(void);

#endif /* APP_TASKS_H */