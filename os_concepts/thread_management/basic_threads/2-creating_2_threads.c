/*
 * File: 2.c
 * Author: PS
 * Date: 2026-04-07
 * Description: Demonstrates the creation of two pthreads, each performing a different task
 *              (addition and multiplication) on shared input numbers, and passing arguments to threads.
 */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct num {
    int a;
    int b;
} num;
void* addnum(void* args) {
    num* s = (num*)args;
    int sum = s->a + s->b;
    printf("\n[Thread 1]: Task: Addition. Result: %d + %d = %d", s->a, s->b,
           sum);
    return NULL;
}
void* mulnum(void* args) {
    num* s = (num*)args;
    int prod = s->a * s->b;
    printf("\n[Thread 2]: Task: Multipicaiton. Result: %d * %d = %d", s->a,
           s->b, prod);
    return NULL;
}
int main() {
    num ns;
    printf("Enter Two numbers:");
    scanf("%d %d", &ns.a, &ns.b);

    pthread_t t1, t2;
    if (pthread_create(&t1, NULL, addnum, &ns) != 0) {
        perror("\nThread Creation Failed");
        exit(1);
    }
    if (pthread_create(&t2, NULL, mulnum, &ns) != 0) {
        perror("\nThread Creation Failed");
        exit(1);
    }
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("\n\nMain process: Both threads have completed their tasks.\n");

    return 0;
}