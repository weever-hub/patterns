#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "state.h"


//Helper function that changes state
static void changeState(LightStatePtr state,
                        Colour colour,
                        ChangeColour next)
{
    state->current = colour;
    state->change = next;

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
