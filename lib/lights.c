#include <stdio.h>
#include "lights.h"

void greenLight() {
    printf(GREEN_ON);
    printf(AMBER_OFF);
    printf(RED_OFF);
}

void redLight() {
    printf(GREEN_OFF);
    printf(AMBER_OFF);
    printf(RED_ON);
}

void amberLight() {
    printf(GREEN_OFF);
    printf(AMBER_ON);
    printf(RED_OFF);
}
