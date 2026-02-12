#ifndef ACTIVESESSIONSCREEN_H
#define ACTIVESESSIONSCREEN_H

#include <QGridLayout>
#include <QLabel>
#include "screenmode.h"
#include "graphui.h"
#include "datagenerator.h"
#include <deque>
#include "defs.h"
#include <math.h>
#include "confirmationscreen.h"
#include "summaryscreen.h"

/*
 * A screen that show the user their current session in progress.
 * A concrete implementation of ScreenMode (see ScreenMode).
 * Shows key stats: Average coherence over last 64 seconds, session length, achievement score.
 * Shows a graph of heart rate over the last 64 seconds with a point added every 0.5 seconds.
 * Controls the device's 3 LEDs to indicate low/medium/high coherence over last 5 seconds.
 * Tracks all information needed to fill out a Session object.
 * Ends the session after a confirmation, saves it, and shows a summary screen before returning to the main menu.
 *
 * Makes use of custom UI component: GraphUI
 *
 * Possible children:
 *  - ConfirmationScreen
 *  - SummaryScreen
 * Queriable results: None.
 */

class ActiveSessionScreen: public ScreenMode
{
public:
    ActiveSessionScreen(Facilities* facilities);

    bool isFinished() override;
protected:
    void handleEvent(Event *event) override;
    void onChildFinished() override;
private:
    // Stock UI components
    QGridLayout* mainLayout;
    QLabel* coherenceTitleLabel;
    QLabel* coherenceValueLabel;
    QLabel* lengthTitleLabel;
    QLabel* lengthValueLabel;
    QLabel* achievementTitleLabel;
    QLabel* achievementValueLabel;
    QProgressBar* breathPacer;
    // Custom graph component
    GraphUI* graph;

    // ScreenMode-related variables
    bool finished;  // Whether it is time to return to the main menu
    bool childIsSummary; // Remember which child was last active
    ConfirmationScreen* confirmChild; // Confirmation screen for ending session
    SummaryScreen* summaryChild; // Summary screen for newly saved session

    // Data Generator object
    DataGenerator dataGen;

    // Data-tracking variables
    std::deque<double> latestHRValues; // Last 64 sec of heart rate points; these are the graph contents
    std::deque<double> latestCoherence; // Last 64 sec of coherence inputs
    double sumOfAllCoherence; // Sum of coherence values for every tick in the session
    double achievement; // Sum of average coherence values for every 5 second interval in the session
    unsigned long long lengthMilliseconds; // Length of session in ms
    unsigned long long lengthTicks; // Length of session in ticks
    unsigned long long totalPoints; // Total number of points generated so far
    // Track portions of time spent in the 3 coherence states
    unsigned long long lowCoherencePeriods;
    unsigned long long mediumCoherencePeriods;
    unsigned long long highCoherencePeriods;
    unsigned long long numCoherencePeriods;

    // For coherence and the LEDs that reflect it
    enum CoherenceLevel {NoCoherence, LowCoherence, MediumCoherence, HighCoherence};
    CoherenceLevel prevCoherence = NoCoherence;

    // For breathing pacer
    double pacerPhase;  // Pacer oscillates sinusoidally, this is the x value

    // Time/tick-related variables
    int ticksTillDataPoint;
    int ticksTillPacerUpdate;
    int ticksTillAchievementUpdate;
    int ticksTillLengthUpdate;

    // Helper functions
    void addDataPoint(); // Add one data point to the graph assuming time has progressed as expected
    void updateBreathPacer(); // Update breathing pacer bar assuming time has progressed as expected
    void handleTimeAdvancing(); // Handle one tick passing as a whole
    void setLEDs(CoherenceLevel level); // Light up appropriate LED for coherence level (None -> all Off)
    Session generateSession(); // Wrap up the working variables in their current state into a session object to save
};

#endif // ACTIVESESSIONSCREEN_H
