#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "schedulers.h"
#include "task.h"
#include "list.h"
#include "cpu.h"

struct node *taskList = NULL;
int NEXT_TID = 0;

void add(char *name, int priority, int burst) {
    Task *t = malloc(sizeof(Task));
    t->name = strdup(name);
    t->priority = priority;
    t->burst = burst;
    t->tid = __sync_fetch_and_add(&NEXT_TID, 1);
    
    // add to head of list
    insert(&taskList, t);
}

void schedule() {
    // FCFS - we must run the task that was inserted earliest.
    // Given insert() places items at the head of the list, 
    // the list is traversed in LIFO order (last in, first out).
    // Thus, the oldest task is at the very end of the list.
    
    while (taskList != NULL) {
        struct node *temp = taskList;
        Task *oldest = temp->task;
        
        while (temp != NULL) {
            if (temp->task->tid < oldest->tid) {
                oldest = temp->task;
            }
            temp = temp->next;
        }
        
        run(oldest, oldest->burst);
        delete(&taskList, oldest);
    }
}
