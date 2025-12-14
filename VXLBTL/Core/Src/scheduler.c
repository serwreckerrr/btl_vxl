/*
 * scheduler.c
 *
 *  Created on: Dec 11, 2025
 *      Author: ACER
 */

#include "scheduler.h"

static sTask *SCH_head = NULL;

void SCH_Init(void) {
    SCH_head = NULL;
}

void SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD) {
    sTask *newTask = (sTask *)malloc(sizeof(sTask));
    if (newTask == NULL) return;

    newTask->pTask = pFunction;
    newTask->Delay = DELAY;
    newTask->Period = PERIOD;
    newTask->RunMe = 0;
    newTask->next = NULL;

    if (SCH_head == NULL) {
        SCH_head = newTask;
        return;
    }

    sTask *current = SCH_head;
    sTask *previous = NULL;

    //find insert point
    while (current != NULL && DELAY >= current->Delay) {
        DELAY -= current->Delay;
        previous = current;
        current = current->next;
    }

    newTask->Delay = DELAY;

    if (previous == NULL) { // insert at head
        newTask->next = SCH_head;
        SCH_head->Delay -= newTask->Delay;
        SCH_head = newTask;
    } else {
        newTask->next = current;
        previous->next = newTask;
        if (current != NULL) current->Delay -= newTask->Delay;
    }
}

void SCH_Update(void) {
    if (SCH_head == NULL) return;

    if (SCH_head->Delay > 0) {
        SCH_head->Delay--;
    }

    if (SCH_head->Delay == 0) {
        SCH_head->RunMe++;
    }
}

void SCH_Dispatch_Tasks(void) {
    while (SCH_head != NULL && SCH_head->RunMe > 0) {
        SCH_head->RunMe--;

        void (*taskFunc)(void) = SCH_head->pTask;
        uint32_t period = SCH_head->Period;

        // Save current task pointer
        sTask *temp = SCH_head;

        // Remove from head
        SCH_head = SCH_head->next;
        if (SCH_head != NULL)
            SCH_head->Delay += temp->Delay;

        // Execute
        (*taskFunc)();

        // Re-add periodic task
        if (period > 0) {
            SCH_Add_Task(taskFunc, period, period);
        }

        free(temp);
    }
}


void SCH_Delete(sTask *task) {
    if (SCH_head == NULL || task == NULL) return;

    sTask *current = SCH_head;
    sTask *previous = NULL;

    while (current != NULL) {
        if (current == task) {
            if (previous == NULL) { // delete head
                SCH_head = current->next;
                if (SCH_head != NULL)
                    SCH_head->Delay += current->Delay;
            } else {
                previous->next = current->next;
                if (current->next != NULL)
                    current->next->Delay += current->Delay;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }
}
