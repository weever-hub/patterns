#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdarg.h>
#include "threads.h"
#include "traffic.h"
#include "lights.h"



static void* lightsThread(void *args) {

    pthread_mutex_t functionLock = PTHREAD_MUTEX_INITIALIZER;
    pthread_mutex_lock(&functionLock);
    ThreadArgs *ta = (ThreadArgs*)args;

    LightStatePtr *members = (LightStatePtr*)ta->members;
    
    for (int i = 0; i < TRAFFIC; i++) {
        
        for (int j = 0; j < ta->size; j++) {
            
            
            LightStatePtr st = members[j];
            st->change(st);
            pthread_mutex_unlock(&functionLock);
        }
        sleep(2);
        clear_screen();
        
        // if (st->name == "t2") clear_screen();
    }
    
    free(ta);
    return NULL;
}

ThreadHandle startLights(int n, ...) {
    
    LightStatePtr *members = malloc(sizeof(LightStatePtr) * n);
    
    va_list ap;
    va_start(ap, n);
    for (int i = 0; i < n; i++) {
        members[i] = va_arg(ap, LightStatePtr);
    }
    va_end(ap);
    
    pthread_t pt;
    ThreadArgs *ta = malloc(sizeof(ThreadArgs));
    ta->members = members;
    ta->size = n;

    pthread_create(&pt, NULL, lightsThread, ta);
    ThreadHandle thread = {pt, members, n};
    
    return thread;

}

/*
    for (int i = 0; i < TRAFFIC; i++) {
        for (int j = 0; j < ((threadArgs*)(args))->size; j++) {
            ((threadArgs*)args)->members[j]->state->change( ((threadArgs*)args)->members[j]->state );    
        }
        sleep(2);
        clear_screen();
    }
*/
