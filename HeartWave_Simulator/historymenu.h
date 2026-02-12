#ifndef HISTORYMENU_H
#define HISTORYMENU_H


#include <QGridLayout>
#include <QLabel>
#include <QString>
#include "screenmode.h"
#include "confirmationscreen.h"
#include "summaryscreen.h"

/*
 * A menu that lists the user's past sessions.
 * A concrete implementation of ScreenMode (see ScreenMode).
 * Allows user to scroll up and down and highlights the current selection with yellow.
 * Smart scrolling algorithm tries to keep the current selection at the center of the screen.
 * Pressing select will show a summary of the current session.
 * Pressing right will highlight a "delete" option.
 * Pressing select now will ask the user to confirm the deletion.
 * If there are no sessions, a simple message is shown that ends after any key.
 *
 * Possible children:
 *  - SummaryScreen
 *  - ConfirmationScreen
 * Queriable results: None.
 */

class HistoryMenu: public ScreenMode
{
public:
    // Constants
    static const int ROW_RADIUS = 2; // # of rows above and below central row, used in calculations
    static const int NUM_ROWS = 1 + 2*ROW_RADIUS; // Number of rows is always odd so center is well defined
    static const int INDEX_WEIGHT = 1; // Weights given to the components of each row using the QGridLayout
    static const int NAME_WEIGHT = 5;
    static const int DELETE_WEIGHT = 2;

    HistoryMenu(Facilities* facilities);

    bool isFinished() override;
protected:
    void handleEvent(Event *event) override;
    void onChildFinished() override;
private:
    // Working variables
    int selectedSessionIndex;
    bool deleteSelected;

    // ScreenMode-related variables
    bool finished;  // Whether it is time to return to the main menu
    bool childIsSummary; // Remember which child was last active
    ConfirmationScreen* confirmChild; // Confirmation screen for deleting a session
    SummaryScreen* summaryChild; // Session summary child for showing a session in detail

    // UI components
    QGridLayout* mainLayout;
    QLabel* indexLabels[NUM_ROWS];
    QLabel* nameLabels[NUM_ROWS];
    QLabel* deleteLabels[NUM_ROWS];
    QLabel* emptyNotificationLabel;

    // Helper functions
    void updateEverything(); // Update whole appearance of menu
    void showSessionRow(int row, int sessionIndex); // Make a certain row show a session
    void showEmptyRow(int row); // Make a certain row show nothing
    void clearHighlights(); // Clear all current yellow highlights
    void updateHighlight(int row, bool isDelete); // Update highlight to be in particular place
    void handleSelect(); // Handle "select" input: confirm deletion or show a summary
};

#endif // HISTORYMENU_H
