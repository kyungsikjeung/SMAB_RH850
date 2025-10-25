/***********************************************************************************************************************
* File Name        : app_scheduler.c
* Description      : Application scheduler implementation
* Author           : Generated for layered architecture
***********************************************************************************************************************/

/***********************************************************************************************************************
Includes
***********************************************************************************************************************/
#include "app_scheduler.h"
#include "app_tasks.h"
#include "rte_scheduler.h"

/***********************************************************************************************************************
* Function Name: app_scheduler_init
* Description  : Initialize application scheduler and register tasks
* Arguments    : None
* Return Value : RteStatusType - Status of the operation
***********************************************************************************************************************/
RteStatusType app_scheduler_init(void)
{
    RteStatusType status;
    RteSchedulerConfigType task_config;
    
    /* Register 1ms task */
    task_config.task_id = APP_TASK_1MS_ID;
    task_config.period_ms = 1;
    task_config.task_function = app_task_1ms;
    task_config.priority = RTE_TASK_PRIORITY_HIGH;
    
    status = Rte_Scheduler_AddTask(&task_config);
    if (status != RTE_E_OK)
    {
        return status;
    }
    
    /* Register 10ms task */
    task_config.task_id = APP_TASK_10MS_ID;
    task_config.period_ms = 10;
    task_config.task_function = app_task_10ms;
    task_config.priority = RTE_TASK_PRIORITY_MEDIUM;
    
    status = Rte_Scheduler_AddTask(&task_config);
    if (status != RTE_E_OK)
    {
        return status;
    }
    
    /* Register 100ms task */
    task_config.task_id = APP_TASK_100MS_ID;
    task_config.period_ms = 100;
    task_config.task_function = app_task_100ms;
    task_config.priority = RTE_TASK_PRIORITY_MEDIUM;
    
    status = Rte_Scheduler_AddTask(&task_config);
    if (status != RTE_E_OK)
    {
        return status;
    }
    
    /* Register 1000ms task */
    task_config.task_id = APP_TASK_1000MS_ID;
    task_config.period_ms = 1000;
    task_config.task_function = app_task_1000ms;
    task_config.priority = RTE_TASK_PRIORITY_LOW;
    
    status = Rte_Scheduler_AddTask(&task_config);
    if (status != RTE_E_OK)
    {
        return status;
    }
    
    return RTE_E_OK;
}