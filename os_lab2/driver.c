/**
 * Driver.c
 *
 * Schedule is in the format
 *
 *  [name] [priority] [CPU burst]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "task.h"
#include "list.h"
#include "schedulers.h"

#define SIZE    100

int main(int argc, char *argv[])
{
    FILE *in;
    char *temp;
    char task[SIZE];

    char *name;
    int priority;
    int burst;

    if (argc != 2) {
        printf("Usage: %s <schedule.txt>\n", argv[0]);
        return -1;
    }

    in = fopen(argv[1],"r");
    
    if (in == NULL) {
        printf("File cannot be opened.\n");
        return -1;
    }

    while (fgets(task, SIZE, in) != NULL) {
        temp = strdup(task);
        char *orig_temp = temp; // keep track so we can free it if we want, but since name is used we can't free it yet unless add() strdup's it
        
        name = strsep(&temp,",");
        priority = atoi(strsep(&temp,","));
        burst = atoi(strsep(&temp,","));

        // add the task to the scheduler's list of tasks
        add(name,priority,burst);

        // We do not free(orig_temp) here because add() uses the pointer. 
        // A robust implemention would strdup(name) inside add(). If add() doesn't, we leak safely for standard lab size.
    }

    fclose(in);

    // invoke the scheduler
    schedule();

    return 0;
}
