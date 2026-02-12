#ifndef SETTINGSMENU_H
#define SETTINGSMENU_H

#include <QVBoxLayout>
#include <QLabel>
#include "screenmode.h"
#include "valuechangerui.h"
#include "confirmationscreen.h"

// Settings Menu
// Includes challenge level, breathing pace, and the option to reset the device
// Makes use of ValueChangerUI to help choose settings

/*
 * A menu with settings for the user to change and an option to reset the device.
 * A concrete implementation of ScreenMode (see ScreenMode).
 * Allows user to scroll up and down and highlights the current selection with yellow.
 * Settings are changed by pressing left/right.
 * Little arrows indicate whether a setting has hit its min/max.
 * Deivce reset is confirmed before proceeding.
 *
 * Makes use of custom UI component: ValueChangerUI
 *
 * Possible children:
 *  - ConfirmationScreen
 * Queriable results: None.
 */

class SettingsMenu: public ScreenMode
{
public:
    SettingsMenu(Facilities* facilities);

    bool isFinished() override;
protected:
    void handleEvent(Event *event) override;
    void onChildFinished() override;
private:
    // Working variables
    bool finished;      // Whether it is time to return to the main menu
    int curSelection;   // Which of the items the user is currently on

    // Child: Confirmation Screen for resetting the device
    ConfirmationScreen* confirmChild;

    // UI components
    QVBoxLayout* mainLayout;
    ValueChangerUI* challengeEntry;
    ValueChangerUI* paceEntry;
    QLabel* resetLabel;

    // Helper functions:
    void showSelection(); // Update yellow highlight
    void updateSettingsValues(); // Update UI to reflect settings values in facilities
};

#endif // SETTINGSMENU_H
