/*
 * scheduler.c
 * Created on: Nov 18, 2025
 * Author: thait
 */

#include "scheduler.h"
#include "main.h"
#include "watchdog.h"

sTask SCH_tasks_G[SCH_MAX_TASKS];
static uint32_t sys_time = 0;
unsigned char Error_code_G = 0;
unsigned char Last_error_code_G = 0;
volatile uint32_t Error_tick_count_G = 0;

void SCH_Init(void) {
    for (int i = 0; i < SCH_MAX_TASKS; i++) {
        SCH_Delete_Task(i);
    }


}

uint32_t SCH_Add_Task(void (*pFunction)(), uint32_t DELAY, uint32_t PERIOD) {
    uint8_t Index = 0;
//
//    DELAY /= TICK;
//    PERIOD /= TICK;

    while ((Index < SCH_MAX_TASKS) && (SCH_tasks_G[Index].pTask != 0)) {
        Index++;
    }

    if (Index == SCH_MAX_TASKS) {
        Error_code_G = ERROR_SCH_TOO_MANY_TASKS;
        return SCH_MAX_TASKS;
    }

    SCH_tasks_G[Index].pTask = pFunction;
    SCH_tasks_G[Index].Delay = DELAY;
    SCH_tasks_G[Index].Period = PERIOD;
    SCH_tasks_G[Index].RunMe = 0;
    SCH_tasks_G[Index].TaskID = Index;

    return Index;
}

void SCH_Update(void) {
    for (int i = 0; i < SCH_MAX_TASKS; i++) {
        if (SCH_tasks_G[i].pTask != 0) {

            if (SCH_tasks_G[i].Delay > 0) {
                SCH_tasks_G[i].Delay--;
            } else {
                SCH_tasks_G[i].RunMe+=1;
                SCH_tasks_G[i].Delay = SCH_tasks_G[i].Period;
            }
        }
    }

    SCH_Report_Status();
    HAL_IWDG_Refresh(&hiwdg);
    sys_time += TICK;

}

void SCH_Dispatch_Tasks(void) {
    for (int i = 0; i < SCH_MAX_TASKS; i++) {

        if (SCH_tasks_G[i].RunMe > 0) {
            SCH_tasks_G[i].RunMe--;

            if (SCH_tasks_G[i].pTask != 0) {
                (*SCH_tasks_G[i].pTask)();
            }

            if (SCH_tasks_G[i].Period == 0) {
                SCH_Delete_Task(i);
            }
        }
    }
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    if (taskID >= SCH_MAX_TASKS) {
        Error_code_G = ERROR_SCH_CANNOT_DELETE_TASK;
        return 0;
    }

    SCH_tasks_G[taskID].pTask = 0;
    SCH_tasks_G[taskID].Delay = 0;
    SCH_tasks_G[taskID].Period = 0;
    SCH_tasks_G[taskID].RunMe = 0;

    return 1;
}

void SCH_Report_Status(void) {
#ifdef SCH_REPORT_ERRORS
    if (Error_code_G != Last_error_code_G) {
        Error_port = (uint8_t)(255 - Error_code_G);

        Last_error_code_G = Error_code_G;
        Error_tick_count_G = (Error_code_G != 0 ? 60000 : 0);

    } else {
        if (Error_tick_count_G > 0) {
            if (--Error_tick_count_G == 0) {
                Error_code_G = 0;
            }
        }
    }
#endif
}

uint32_t get_time(void) {
    return sys_time;
}

