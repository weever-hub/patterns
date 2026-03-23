#ifndef TRAFFIC_H
#define TRAFFIC_H

typedef enum Colour {
    green,
    amber,
    red
} Colour;

typedef struct TrafficLightState* LightStatePtr;

typedef void (*ChangeColour)(LightStatePtr);

typedef struct TrafficLightState {
    ChangeColour change;
    Colour current;
    const char *name;
} TrafficLightState;

typedef struct TrafficLight {
    TrafficLightState* state;
} TrafficLight;

LightStatePtr initialiseState(const char *name);
void defaultGreen(LightStatePtr state);
void defaultAmberToGreen(LightStatePtr state);
void defaultAmberToRed(LightStatePtr state);
void defaultRed(LightStatePtr state);
void clear_screen();

#endif
