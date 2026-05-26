/**
 * Implementation of thread pool.
 */

#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
#include <semaphore.h>
#include "threadpool.h"

#define QUEUE_SIZE 10
#define NUMBER_OF_THREADS 3

#define TRUE 1

// this represents work that has to be 
// completed by a thread in the pool
typedef struct 
{
    void (*function)(void *p);
    void *data;
} task;

// the work queue
task queue[QUEUE_SIZE];
int queue_head = 0;
int queue_tail = 0;
int queue_count = 0;

// the worker bees
pthread_t bees[NUMBER_OF_THREADS];

pthread_mutex_t queue_mutex;
sem_t queue_sem;

// insert a task into the queue
// returns 0 if successful or 1 otherwise
int enqueue(task t) 
{
    if (queue_count == QUEUE_SIZE) {
        return 1;
    }
    queue[queue_tail] = t;
    queue_tail = (queue_tail + 1) % QUEUE_SIZE;
    queue_count++;
    
    return 0;
}

// remove a task from the queue
task dequeue() 
{
    task t = {NULL, NULL};
    if (queue_count == 0) {
        return t;
    }
    t = queue[queue_head];
    queue_head = (queue_head + 1) % QUEUE_SIZE;
    queue_count--;
    
    return t;
}

// the worker thread in the thread pool
void *worker(void *param)
{
    int id = *((int*)param);
    while (TRUE) {
        sem_wait(&queue_sem);
        pthread_mutex_lock(&queue_mutex);
        task worktodo = dequeue();
        pthread_mutex_unlock(&queue_mutex);

        if (worktodo.function != NULL) {
            execute(worktodo.function, worktodo.data);
        }
    }
    pthread_exit(0);
}

/**
 * Executes the task provided to the thread pool
 */
void execute(void (*somefunction)(void *p), void *p)
{
    (*somefunction)(p);
}

/**
 * Submits work to the pool.
 */
int pool_submit(void (*somefunction)(void *p), void *p)
{
    task t;
    t.function = somefunction;
    t.data = p;

    pthread_mutex_lock(&queue_mutex);
    int res = enqueue(t);
    pthread_mutex_unlock(&queue_mutex);

    if (res == 0) {
        sem_post(&queue_sem);
    }

    return res;
}

// initialize the thread pool
void pool_init(void)
{
    pthread_mutex_init(&queue_mutex, NULL);
    sem_init(&queue_sem, 0, 0);
    static int thread_ids[NUMBER_OF_THREADS];
    for (int i = 0; i < NUMBER_OF_THREADS; i++) {
        thread_ids[i] = i + 1;
        pthread_create(&bees[i], NULL, worker, &thread_ids[i]);
    }
}

// shutdown the thread pool
void pool_shutdown(void)
{
    for (int i = 0; i < NUMBER_OF_THREADS; i++) {
        pthread_cancel(bees[i]);
    }
    for (int i = 0; i < NUMBER_OF_THREADS; i++) {
        pthread_join(bees[i], NULL);
    }
    pthread_mutex_destroy(&queue_mutex);
    sem_destroy(&queue_sem);
}