#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include "threads.h"
#include "traffic.h"
#include "lights.h"

int main() {

    TrafficLight t1 = {initialiseState("t1")};
    TrafficLight t2 = {initialiseState("t2")};

    int eastWest[TRAFFIC];
    int westEast[TRAFFIC];
    srand(time(NULL));

    for (int i = 0; i < TRAFFIC; i++) {

        eastWest[i] = rand() % 2;
        westEast[i] = rand() % 2;
    }
    
    t1.state->change(t1.state);
    clear_screen();

    ThreadHandle thread1 = startLights(1, t1.state);
    //ThreadHandle thread2 = startLights(1, t2.state);

    pthread_join(thread1.pt, NULL);
    //pthread_join(thread2.pt, NULL);

    free(thread1.array);
    //free(thread2.array);
    
    free(t1.state);
    free(t2.state);

    return 0;
}
