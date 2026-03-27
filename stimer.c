#include "stimer.h"

stimer_t stimer = {0};

/**
 * @brief 注册一个任务
 * @param period_ticks 任务执行周期的tick数量
 * @param delay_ticks 延迟tick数量
 * @param task_cb 任务回调函数
 */
void stimer_regster_task(uint16_t period_ticks, uint16_t delay_ticks, task_cb_t task_cb)
{
    task_t *task_temp = &stimer.task[stimer.registered_task_num];
    task_temp->task_cb = task_cb;
    task_temp->period_ticks = period_ticks;
    task_temp->delay_ticks = delay_ticks;
    task_temp->remaining_period_ticks = period_ticks;
    task_temp->remaining_delay_ticks = delay_ticks;
    stimer.registered_task_num++;
}

/**
 * @brief stimer任务调度循环
 */
void stimer_loop(void)
{
    if(stimer.ticks_counter != stimer.previous_ticks_counter)
    {
        stimer.previous_ticks_counter = stimer.ticks_counter;
        for(uint16_t task_index = 0; task_index < stimer.registered_task_num; task_index++)
        {
            task_t *task_temp = &stimer.task[task_index];           
            if(task_temp->remaining_delay_ticks)
            {
                task_temp->remaining_delay_ticks--;
            }
            else
            {
                if(!(--task_temp->remaining_period_ticks))
                {
                    task_temp->task_cb();
                    task_temp->remaining_period_ticks = task_temp->period_ticks;
                }
            }
        }
    }
}

/**
 * @brief stimer模块时基
 */
void stimer_heartbeat(void)
{
    stimer.ticks_counter++;
}
