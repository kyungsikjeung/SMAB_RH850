/***********************************************************************************************************************
* File Name        : rte_scheduler.c
* Description      : RTE Scheduler component implementation
* Author           : Generated for layered architecture
***********************************************************************************************************************/

/***********************************************************************************************************************
Includes
***********************************************************************************************************************/
#include "rte_scheduler.h"
#include "Schedular.h"  /* BSW layer access */

/***********************************************************************************************************************
Private variables
***********************************************************************************************************************/
static RteSchedulerConfigType rte_task_table[RTE_MAX_TASKS];
static uint32 rte_task_counters[RTE_MAX_TASKS];
static uint8 rte_task_count = 0;
static RteSystemStateType rte_scheduler_state = RTE_SYSTEM_UNINIT;

/***********************************************************************************************************************
Private function prototypes
***********************************************************************************************************************/
static uint8 Rte_Scheduler_FindFreeSlot(void);
static uint8 Rte_Scheduler_FindTask(uint8 task_id);

/***********************************************************************************************************************
* Function Name: Rte_Scheduler_Init
* Description  : Initialize the RTE Scheduler component
* Arguments    : None
* Return Value : RteStatusType - Status of the operation
***********************************************************************************************************************/
RteStatusType Rte_Scheduler_Init(void)
{
    uint8 i;
    
    /* Initialize task table */
    for (i = 0; i < RTE_MAX_TASKS; i++)
    {
        rte_task_table[i].task_function = NULL;
        rte_task_table[i].period_ms = 0;
        rte_task_table[i].priority = RTE_TASK_PRIORITY_LOW;
        rte_task_table[i].task_id = RTE_INVALID_TASK_ID;
        rte_task_counters[i] = 0;
    }
    
    rte_task_count = 0;
    
    /* Initialize BSW scheduler */
    R_Schedular_Create();
    
    rte_scheduler_state = RTE_SYSTEM_INIT;
    
    return RTE_E_OK;
}

/***********************************************************************************************************************
* Function Name: Rte_Scheduler_Start
* Description  : Start the scheduler
* Arguments    : None
* Return Value : RteStatusType - Status of the operation
***********************************************************************************************************************/
RteStatusType Rte_Scheduler_Start(void)
{
    if (rte_scheduler_state != RTE_SYSTEM_INIT)
    {
        return RTE_E_NOT_INITIALIZED;
    }
    
    /* Start BSW scheduler */
    R_Schedular_Start();
    
    rte_scheduler_state = RTE_SYSTEM_RUNNING;
    
    return RTE_E_OK;
}

/***********************************************************************************************************************
* Function Name: Rte_Scheduler_Stop
* Description  : Stop the scheduler
* Arguments    : None
* Return Value : RteStatusType - Status of the operation
***********************************************************************************************************************/
RteStatusType Rte_Scheduler_Stop(void)
{
    /* Stop BSW scheduler */
    R_Schedular_Stop();
    
    rte_scheduler_state = RTE_SYSTEM_INIT;
    
    return RTE_E_OK;
}

/***********************************************************************************************************************
* Function Name: Rte_Scheduler_AddTask
* Description  : Add a task to the scheduler
* Arguments    : config - Pointer to task configuration
* Return Value : RteStatusType - Status of the operation
***********************************************************************************************************************/
RteStatusType Rte_Scheduler_AddTask(const RteSchedulerConfigType* config)
{
    uint8 slot;
    
    if (config == NULL || config->task_function == NULL)
    {
        return RTE_E_INVALID_PARAM;
    }
    
    if (rte_task_count >= RTE_MAX_TASKS)
    {
        return RTE_E_NOK;
    }
    
    slot = Rte_Scheduler_FindFreeSlot();
    if (slot >= RTE_MAX_TASKS)
    {
        return RTE_E_NOK;
    }
    
    /* Add task to table */
    rte_task_table[slot] = *config;
    rte_task_counters[slot] = 0;
    rte_task_count++;
    
    return RTE_E_OK;
}

/***********************************************************************************************************************
* Function Name: Rte_Scheduler_RemoveTask
* Description  : Remove a task from the scheduler
* Arguments    : task_id - Task identifier to remove
* Return Value : RteStatusType - Status of the operation
***********************************************************************************************************************/
RteStatusType Rte_Scheduler_RemoveTask(uint8 task_id)
{
    uint8 slot;
    
    slot = Rte_Scheduler_FindTask(task_id);
    if (slot >= RTE_MAX_TASKS)
    {
        return RTE_E_NOK;
    }
    
    /* Remove task from table */
    rte_task_table[slot].task_function = NULL;
    rte_task_table[slot].period_ms = 0;
    rte_task_table[slot].priority = RTE_TASK_PRIORITY_LOW;
    rte_task_table[slot].task_id = RTE_INVALID_TASK_ID;
    rte_task_counters[slot] = 0;
    rte_task_count--;
    
    return RTE_E_OK;
}

/***********************************************************************************************************************
* Function Name: Rte_Scheduler_GetStatus
* Description  : Get scheduler status
* Arguments    : None
* Return Value : RteSystemStateType - Current scheduler state
***********************************************************************************************************************/
RteSystemStateType Rte_Scheduler_GetStatus(void)
{
    return rte_scheduler_state;
}

/***********************************************************************************************************************
* Function Name: Rte_Scheduler_MainFunction
* Description  : Task scheduler main function (called from timer interrupt)
* Arguments    : None
* Return Value : None
* Note         : This function should be called periodically (e.g., 1ms)
***********************************************************************************************************************/
void Rte_Scheduler_MainFunction(void)
{
    uint8 i;
    
    if (rte_scheduler_state != RTE_SYSTEM_RUNNING)
    {
        return;
    }
    
    /* Process all registered tasks */
    for (i = 0; i < RTE_MAX_TASKS; i++)
    {
        if (rte_task_table[i].task_function != NULL)
        {
            rte_task_counters[i]++;
            
            if (rte_task_counters[i] >= rte_task_table[i].period_ms)
            {
                /* Execute task */
                rte_task_table[i].task_function();
                rte_task_counters[i] = 0;
            }
        }
    }
}

/***********************************************************************************************************************
* Function Name: Rte_Scheduler_FindFreeSlot
* Description  : Find a free slot in the task table
* Arguments    : None
* Return Value : uint8 - Index of free slot or RTE_MAX_TASKS if no free slot
***********************************************************************************************************************/
static uint8 Rte_Scheduler_FindFreeSlot(void)
{
    uint8 i;
    
    for (i = 0; i < RTE_MAX_TASKS; i++)
    {
        if (rte_task_table[i].task_function == NULL)
        {
            return i;
        }
    }
    
    return RTE_MAX_TASKS;
}

/***********************************************************************************************************************
* Function Name: Rte_Scheduler_FindTask
* Description  : Find a task by task ID
* Arguments    : task_id - Task identifier to find
* Return Value : uint8 - Index of task or RTE_MAX_TASKS if not found
***********************************************************************************************************************/
static uint8 Rte_Scheduler_FindTask(uint8 task_id)
{
    uint8 i;
    
    for (i = 0; i < RTE_MAX_TASKS; i++)
    {
        if (rte_task_table[i].task_id == task_id)
        {
            return i;
        }
    }
    
    return RTE_MAX_TASKS;
}