#ifndef FACILITIES_H
#define FACILITIES_H

#include "ui_mainwindow.h"
#include "history.h"
#include "defs.h"

/*
 * A class that provides any "facilities" that multiple ScreenModes may need access to.
 * This includes:
 *  - Access to the program's statically generated UI
 *  - User's session history (see History class)
 *  - User's settings: breathing pace and challenge level
 *  - Control of the UI that displays beeping
 *  - The state of the pulse: whether or not it can be detected
 *
 * In hindsight, it could have been named "model" because it ends up representing the more permanent parts of the device's state.
 */

class Facilities
{
public:
    Facilities(Ui::MainWindow* staticUI);

    // Getter for static UI
    Ui::MainWindow* getStaticUI();

    // Getter for session history
    History* getHistory();

    // Settings Getters / Setters
    int getBreathRate();
    void setBreathRate(int);
    int getChallengeLevel();
    void setChallengeLevel(int level);
    // Set the default values of settings
    void setDefaultSettings();
    // Coherence thresholds based on current challenge level
    double getHighCoherenceThreshold();
    double getMediumCoherenceThreshold();

    // Displaying a "beep" on the UI
    void startBeep();
    void decrementBeepTimer();

    // State of pulse
    void togglePulse(); // Effectively a setter
    bool hasPulse();
private:
    Ui::MainWindow* staticUI;
    History history;

    // Storage of settings
    int breathRate;
    int challengeLevel;

    // Countdown till end of beep
    int beeptimer;

    // State of pulse: is it detetcable?
    bool pulseState;
};

#endif // FACILITIES_H
