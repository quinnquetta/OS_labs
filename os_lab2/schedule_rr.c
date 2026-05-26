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

// Function to reverse list
void reverse() {
    struct node *prev = NULL;
    struct node *current = taskList;
    struct node *next = NULL;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    taskList = prev;
}

void schedule() {
    reverse(); // Process tasks in order they were added
    while (taskList != NULL) {
        struct node *temp = taskList;
        while (temp != NULL) {
            Task *t = temp->task;
            int slice = t->burst > QUANTUM ? QUANTUM : t->burst;
            run(t, slice);
            t->burst -= slice;
            
            struct node *next = temp->next;
            if (t->burst == 0) {
                delete(&taskList, t);
            }
            temp = next;
        }
    }
}
