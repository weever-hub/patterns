#ifndef THREADS_H
#define THREADS_H

#define TRAFFIC 10

typedef struct {
    void *members;
    int size;
} ThreadArgs;

typedef struct {
    pthread_t pt;
    void *array;
    int size;
} ThreadHandle;

ThreadHandle startLights(int n, ...);

#endif
