#ifndef STIMER_H
#define STIMER_H

#include <stdint.h>

#define MAX_TASK_NUM 16

typedef void(*task_cb_t)(void);

typedef struct{
    task_cb_t task_cb;
    uint16_t period_ticks;
    uint16_t delay_ticks;
    uint16_t remaining_period_ticks;
    uint16_t remaining_delay_ticks;
}task_t;

typedef struct{
    task_t task[MAX_TASK_NUM];
    uint16_t registered_task_num;
    volatile uint32_t ticks_counter;
    volatile uint32_t previous_ticks_counter;
}stimer_t;

extern stimer_t stimer;
void stimer_regster_task(uint16_t period_ticks, uint16_t delay_ticks, task_cb_t task_cb);
void stimer_loop(void);
void stimer_heartbeat(void);

#endif
