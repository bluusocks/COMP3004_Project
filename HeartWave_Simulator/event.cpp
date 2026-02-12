#include "event.h"

Event::Event(EventType type):
    type(type)
{}

EventType Event::getType(){ return type; }
