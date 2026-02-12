#ifndef SUMMARYSCREEN_H
#define SUMMARYSCREEN_H

#include <QGridLayout>
#include <QLabel>
#include "screenmode.h"

/*
 * A summary screen for a given session.
 * A concrete implementation of ScreenMode (see ScreenMode).
 * Shows stats about a session in a neat format.
 *
 * Possible children: None.
 * Queriable results: None.
 */

class SummaryScreen: public ScreenMode
{
public:
    SummaryScreen(Facilities* facilities, Session* session);

    bool isFinished() override;
protected:
    void handleEvent(Event *event) override;
    void onChildFinished() override;
private:
    Session* session; // Session being summarized
    bool finished; // Whether the user has finished viewing the summary

    // UI components
    QGridLayout* mainGrid;
    QLabel* dateTimeLabel;
    QLabel* challengeLabel;
    QLabel* lengthLabel;
    QLabel* avgCoherenceLabel;
    QLabel* achievementLabel;
    // 3 "% of time in coherence level" labels
    QLabel* lowLabel;
    QLabel* mediumLabel;
    QLabel* highLabel;
    // "Press any key to continue" label at the end
    QLabel* promptLabel;
};

#endif // SUMMARYSCREEN_H
