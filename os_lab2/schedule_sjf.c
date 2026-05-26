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
    
    insert(&taskList, t);
}

void schedule() {
    struct node *temp;
    Task *shortest;

    while (taskList != NULL) {
        temp = taskList;
        shortest = temp->task;
        
        while (temp != NULL) {
            if (temp->task->burst < shortest->burst) {
                shortest = temp->task;
            }
            temp = temp->next;
        }
        
        run(shortest, shortest->burst);
        delete(&taskList, shortest);
    }
}
