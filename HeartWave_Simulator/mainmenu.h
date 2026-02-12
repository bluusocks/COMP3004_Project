#ifndef MAINMENU_H
#define MAINMENU_H

#include <QVBoxLayout>
#include <QLabel>
#include "screenmode.h"
#include "activesessionscreen.h"
#include "settingsmenu.h"
#include "historymenu.h"

/*
 * The device's main menu screen.
 * A concrete implementation of ScreenMode (see ScreenMode).
 * Displays 3 options: Start Session, Settings, Session History.
 * Lets the user select one; highlights the current option with yellow.
 *
 * Possible children:
 *  - ActiveSessionScreen
 *  - SettingsMenu
 *  - HistoryMenu
 * Queriable results: None.
 */

class MainMenu: public ScreenMode
{
public:
    MainMenu(Facilities* facilities);

    bool isFinished() override;
protected:
    void handleEvent(Event *event) override;
    void onChildFinished() override;
private:
    int selectedIndex; // Which option is currently selected

    // UI Components
    QVBoxLayout* mainLayout;
    QLabel* startLabel;
    QLabel* settingsLabel;
    QLabel* historyLabel;

    // Possible Children
    ActiveSessionScreen* sessionScreen;
    SettingsMenu* settingsMenu;
    HistoryMenu* historyMenu;

    // Helpers
    void showSelection();  // Help update UI
    void helpStartChild(); // Help launch the right child
};

#endif // MAINMENU_H
