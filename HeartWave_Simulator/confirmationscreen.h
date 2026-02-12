#ifndef CONFIRMATIONSCREEN_H
#define CONFIRMATIONSCREEN_H

#include <QGridLayout>
#include <QLabel>
#include <QWidget>
#include "screenmode.h"

/*
 * A yes/no confirmation screen.
 * A concrete implementation of ScreenMode (see ScreenMode).
 * Lets the user decide between yes/no with a given prompt.
 *
 * Possible children: None.
 * Queriable results:
 *  - getSelection() : user's choice; true = yes, false = no
 */

class ConfirmationScreen: public ScreenMode
{
public:
    ConfirmationScreen(Facilities* facilities, const QString& text);

    bool isFinished() override;

    bool getSelection();
protected:
    void handleEvent(Event* event) override;
    void onChildFinished() override;
private:
    // Working variables
    bool finished;
    bool selection;

    // UI components
    QGridLayout* mainGrid;
    QLabel* textLabel;
    QLabel* noLabel;
    QLabel* yesLabel;

    // Helper function: set the user's current selection and change UI accordingly
    void setSelection(bool value);
};

#endif // CONFIRMATIONSCREEN_H
