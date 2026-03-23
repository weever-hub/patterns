#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "traffic.h"
#include "lights.h"

void clear_screen() {
    printf("\x1b[2J");
    printf("\x1b[H");
}

//Helper function that changes state
static void changeState(LightStatePtr state,
                        Colour colour,
                        ChangeColour next)
{
    state->current = colour;
    state->change = next;
    
    printf("Light %s\n", 
           state->name);

    static void (*light[])() = {greenLight,
                                amberLight,
                                redLight};

    light[state->current](); 

    static const char* strings[] = {
        [green] = "Green",
        [amber] = "Amber",
        [red] = "Red"
    };

    printf("%s\n\n", strings[state->current]);

    //sleep(2);

}

void defaultGreen(LightStatePtr state) {
    changeState(state, green, defaultAmberToRed);
}

void defaultAmberToGreen(LightStatePtr state) {
    changeState(state, amber, defaultGreen);
}

void defaultAmberToRed(LightStatePtr state) {
    changeState(state, amber, defaultRed);
}

void defaultRed(LightStatePtr state) {
    changeState(state, red, defaultAmberToGreen);
}

LightStatePtr initialiseState(const char *name) {
    LightStatePtr state = malloc(sizeof(TrafficLightState));
    state->change = defaultRed;
    state->current = red;
    state->name = name;
    return state;
}
