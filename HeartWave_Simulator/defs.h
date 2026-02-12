#ifndef DEFS_H
#define DEFS_H

/*
 * File for global constant definitions
 * Mainly contains time related definitions:
 *  - # of milliseconds between each "tick" event
 *  - # of ticks between each occurence of an action for various actions
 */

#define POINTS_SHOWN_IN_GRAPH 128 // 64 seconds worth of points

// --- Time-related definitions ---
// A timer triggers tick events every once in a while which propagates through the system
// In places where it is relevant, a countdown variable is kept
// Once the countdown reaches 0, the corresponding action happens and the countdown resets

#define MILLISECONDS_PER_TICK 100

#define TICKS_PER_BATTERY_DROP 25
#define BEEP_TICK_DURATION 10

// Actions related to ActiveSessionScreen
#define TICKS_PER_ACHIEVEMENT_UPDATE 50 // Also the coherence update rate
#define TICKS_PER_LENGTH_UPDATE 1
#define TICKS_PER_POINT_ADDED 5
#define TICKS_PER_PACER_UPDATE 1

#endif // DEFS_H
