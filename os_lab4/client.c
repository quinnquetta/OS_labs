/**
 * Example client program that uses thread pool.
 */

#include <stdio.h>
#include <unistd.h>
#include "threadpool.h"

struct data
{
    int a;
    int b;
};

void add(void *param)
{
    struct data *temp = (struct data*)param;
    printf("I add two values %d and %d result = %d\n", temp->a, temp->b, temp->a + temp->b);
}

void multiply(void *param)
{
    struct data *temp = (struct data*)param;
    printf("I multiply two values %d and %d result = %d\n", temp->a, temp->b, temp->a * temp->b);
}

int main(void)
{
    pool_init();
    struct data work[15];

    for (int i = 0; i < 15; i++) {
        work[i].a = i;
        work[i].b = i + 2;
        int res;
        if (i % 2 == 0) {
            res = pool_submit(&add, &work[i]);
        } else {
            res = pool_submit(&multiply, &work[i]);
        }
    }
    pool_shutdown();
    return 0;
}