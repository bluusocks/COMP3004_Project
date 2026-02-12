#ifndef EVENT_H
#define EVENT_H

/*
 * Custom Event class with EventType enum
 * Represents one of two things:
 *  1) A press of a button on the device (one of the key 8)
 *  2) A "time advanced" event (a.k.a. a tick event)
 *
 * In hindsight, this class could have just been an enum but it was worth it
 * in case we needed to attach additional data to an event.
 */

enum EventType {
    Up, Down, Left, Right, Select, Back, Menu, Power, Time
};

class Event
{
public:
    Event(EventType type); // Create event of certain type
    EventType getType(); // Type getter
private:
    EventType type;
};

#endif // EVENT_H
