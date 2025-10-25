/***********************************************************************************************************************
* File Name        : app_main.c
* Description      : Application main implementation
* Author           : Generated for layered architecture
***********************************************************************************************************************/

/***********************************************************************************************************************
Includes
***********************************************************************************************************************/
#include "app_main.h"
#include "app_scheduler.h"
#include "rte_scheduler.h"
#include "r_cg_macrodriver.h"

/***********************************************************************************************************************
Private variables
***********************************************************************************************************************/
static RteSystemStateType app_system_state = RTE_SYSTEM_UNINIT;

/***********************************************************************************************************************
* Function Name: app_main
* Description  : Application main function
* Arguments    : None
* Return Value : None
***********************************************************************************************************************/
void app_main(void)
{
    /* Disable interrupts during initialization */
    DI();
    
    /* Initialize application */
    if (app_init() != RTE_E_OK)
    {
        /* Handle initialization error */
        app_system_state = RTE_SYSTEM_ERROR;
        EI();
        return;
    }
    
    /* Enable interrupts */
    EI();
    
    /* Main application loop */
    while (1)
    {
        if (app_system_state == RTE_SYSTEM_RUNNING)
        {
            app_cyclic_task();
        }
        else if (app_system_state == RTE_SYSTEM_ERROR)
        {
            /* Handle error state */
            /* Could implement error recovery or safe state */
            break;
        }
        
        /* Optional: Add background task or sleep mode */
        /* HALT(); */
    }
    
    /* Shutdown application */
    app_shutdown();
}

/***********************************************************************************************************************
* Function Name: app_init
* Description  : Application initialization
* Arguments    : None
* Return Value : RteStatusType - Status of the operation
***********************************************************************************************************************/
RteStatusType app_init(void)
{
    RteStatusType status;
    
    /* Initialize RTE Scheduler */
    status = Rte_Scheduler_Init();
    if (status != RTE_E_OK)
    {
        return status;
    }
    
    /* Initialize application scheduler (register tasks) */
    status = app_scheduler_init();
    if (status != RTE_E_OK)
    {
        return status;
    }
    
    /* Start scheduler */
    status = Rte_Scheduler_Start();
    if (status != RTE_E_OK)
    {
        return status;
    }
    
    app_system_state = RTE_SYSTEM_RUNNING;
    
    return RTE_E_OK;
}

/***********************************************************************************************************************
* Function Name: app_cyclic_task
* Description  : Application cyclic task
* Arguments    : None
* Return Value : None
* Note         : Called continuously in main loop
***********************************************************************************************************************/
void app_cyclic_task(void)
{
    /* Background tasks that don't need precise timing */
    /* Example: Non-critical processing, communication, etc. */
    
    /* Check system health */
    if (Rte_Scheduler_GetStatus() != RTE_SYSTEM_RUNNING)
    {
        app_system_state = RTE_SYSTEM_ERROR;
    }
    
    /* Add your background application logic here */
    /* ... */
}

/***********************************************************************************************************************
* Function Name: app_shutdown
* Description  : Application shutdown
* Arguments    : None
* Return Value : RteStatusType - Status of the operation
***********************************************************************************************************************/
RteStatusType app_shutdown(void)
{
    /* Stop scheduler */
    Rte_Scheduler_Stop();
    
    /* Perform cleanup */
    app_system_state = RTE_SYSTEM_UNINIT;
    
    return RTE_E_OK;
}