/*
 * scheduler.h
 * Created on: Nov 18, 2025
 * Author: thait
 */

#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include <stdio.h>
#include <stdint.h>

#define SCH_MAX_TASKS   40
#define NO_TASK_ID      0
#define TICK            10      // Tick = 10ms

#define SCH_REPORT_ERRORS

// Error codes
#define RETURN_NORMAL 0
#define RETURN_ERROR 1
#define ERROR_SCH_TOO_MANY_TASKS 2
#define ERROR_SCH_CANNOT_DELETE_TASK 3
#define ERROR_SCH_WAITING_FOR_SLAVE_TO_ACK 4
#define ERROR_SCH_WAITING_FOR_START_COMMAND_FROM_MASTER 5
#define ERROR_SCH_ONE_OR_MORE_SLAVES_DID_NOT_START 6
#define ERROR_SCH_LOST_SLAVE 7
#define ERROR_SCH_CAN_BUS_ERROR 8
#define ERROR_I2C_WRITE_BYTE_AT24C64 9

#ifdef SCH_REPORT_ERRORS
#define Error_port (*((volatile uint8_t*) &GPIOB->ODR))
#endif


typedef struct {
    void (*pTask)(void);
    uint32_t Delay;
    uint32_t Period;
    uint32_t RunMe;
    uint32_t TaskID;
} sTask;

extern sTask SCH_tasks_G[SCH_MAX_TASKS];

void SCH_Init(void);
void SCH_Update(void);
void SCH_Dispatch_Tasks(void);
uint32_t SCH_Add_Task(void (*pFunction)(), uint32_t DELAY, uint32_t PERIOD);
uint8_t SCH_Delete_Task(uint32_t taskID);
void SCH_Report_Status(void);
uint32_t get_time(void);

#endif /* INC_SCHEDULER_H_ */
