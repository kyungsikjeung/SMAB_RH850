/***********************************************************************************************************************
* File Name        : rte_types.h
* Description      : RTE common type definitions
* Author           : Generated for layered architecture
***********************************************************************************************************************/

#ifndef RTE_TYPES_H
#define RTE_TYPES_H

/***********************************************************************************************************************
Includes
***********************************************************************************************************************/
#include "r_cg_macrodriver.h"

/***********************************************************************************************************************
Additional definitions for compatibility
***********************************************************************************************************************/
#ifndef NULL
#define NULL ((void*)0)
#endif

/* Alias for shorter type names */
typedef uint8_t  uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef int8_t   sint8;
typedef int16_t  sint16;
typedef int32_t  sint32;

/***********************************************************************************************************************
Type definitions
***********************************************************************************************************************/

/* RTE Status Type */
typedef enum {
    RTE_E_OK = 0,           /* Operation successful */
    RTE_E_NOK,              /* Operation failed */
    RTE_E_TIMEOUT,          /* Operation timed out */
    RTE_E_INVALID_PARAM,    /* Invalid parameter */
    RTE_E_NOT_INITIALIZED   /* Component not initialized */
} RteStatusType;

/* Task Priority Type */
typedef enum {
    RTE_TASK_PRIORITY_HIGH = 0,
    RTE_TASK_PRIORITY_MEDIUM,
    RTE_TASK_PRIORITY_LOW,
    RTE_TASK_PRIORITY_BACKGROUND
} RteTaskPriorityType;

/* Task Configuration Type */
typedef struct {
    uint32 period_ms;                       /* Task period in milliseconds */
    void (*task_function)(void);            /* Task function pointer */
    RteTaskPriorityType priority;           /* Task priority */
    uint8 task_id;                          /* Unique task identifier */
} RteSchedulerConfigType;

/* GPIO Pin State Type */
typedef enum {
    RTE_GPIO_LOW = 0,
    RTE_GPIO_HIGH = 1
} RteGpioPinStateType;

/* GPIO Pin Configuration Type */
typedef struct {
    uint8 pin_number;                       /* Pin number */
    uint8 port_number;                      /* Port number */
    uint8 direction;                        /* Input/Output direction */
    uint8 initial_value;                    /* Initial value for output pins */
} RteGpioPinConfigType;

/* Timer Configuration Type */
typedef struct {
    uint32 timer_value;                     /* Timer compare value */
    uint8 timer_channel;                    /* Timer channel number */
    void (*callback_function)(void);       /* Timer callback function */
} RteTimerConfigType;

/* System State Type */
typedef enum {
    RTE_SYSTEM_UNINIT = 0,
    RTE_SYSTEM_INIT,
    RTE_SYSTEM_RUNNING,
    RTE_SYSTEM_ERROR
} RteSystemStateType;

/***********************************************************************************************************************
Global constants
***********************************************************************************************************************/
#define RTE_MAX_TASKS           (8U)        /* Maximum number of tasks */
#define RTE_MAX_TIMERS          (4U)        /* Maximum number of timers */
#define RTE_INVALID_TASK_ID     (0xFFU)     /* Invalid task ID */
#define RTE_INVALID_TIMER_ID    (0xFFU)     /* Invalid timer ID */

#endif /* RTE_TYPES_H */