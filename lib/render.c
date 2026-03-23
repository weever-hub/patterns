#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <unistd.h>
#include "state.h"
#include "render.h"

static void clear_screen() {
    printf("\x1b[2J");
    printf("\x1b[H");
}

static void greenLight() {
    printf(GREEN_ON);
    printf(AMBER_OFF);
    printf(RED_OFF);
}

static void redLight() {
    printf(GREEN_OFF);
    printf(AMBER_OFF);
    printf(RED_ON);
}

static void amberLight() {
    printf(GREEN_OFF);
    printf(AMBER_ON);
    printf(RED_OFF);
}

void render(int n, ...) {

    LightStatePtr *members = malloc(sizeof(LightStatePtr) * n);

    va_list ap;
    va_start(ap, n);
    
    for (int i = 0; i < n; i++) {
        members[i] = va_arg(ap, LightStatePtr);
    }
    
    for (int i = 0; i < n; i++) {

        printf("Light %s\n", 
            members[i]->name);
        
        static void (*light[])() = {greenLight,
                                    amberLight,
                                    redLight};

        light[members[i]->current](); 

        static const char* strings[] = {
            [green] = "Green",
            [amber] = "Amber",
            [red] = "Red"
        };

        printf("%s\n\n", strings[members[i]->current]);
    }
    
    sleep(2);
    clear_screen();
    free(members);
}