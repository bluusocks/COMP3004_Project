#include "mainmenu.h"

MainMenu::MainMenu(Facilities* facilities):
    ScreenMode(facilities), selectedIndex(0)
{
    // Create UI components
    mainLayout = new QVBoxLayout(getRootWidget());
    startLabel = new QLabel("Start Session");
    mainLayout->addWidget(startLabel);
    settingsLabel = new QLabel("Settings");
    mainLayout->addWidget(settingsLabel);
    historyLabel = new QLabel("Session History");
    mainLayout->addWidget(historyLabel);

    // Set the initial appearence of the UI components
    showSelection();
}

// This is the root screen, isFinished() always returns false
bool MainMenu::isFinished(){ return false; }

void MainMenu::handleEvent(Event *event){
    switch (event->getType()) {
    case Down:  // Move down one option (if you can)
        selectedIndex++;
        if(selectedIndex>2) selectedIndex=2;
        showSelection();
        break;
    case Up:    // Move up one option (if you can)
        selectedIndex--;
        if(selectedIndex<0) selectedIndex=0;
        showSelection();
        break;
    case Select:    // Select the current option
        helpStartChild();
        break;
    default: break;
    }
}

void MainMenu::onChildFinished(){
    // No children are queried for results; simply delete them and move on
    switch(selectedIndex){
    case 0:
        delete sessionScreen;
        break;
    case 1:
        delete settingsMenu;
        break;
    case 2:
        delete historyMenu;
        break;
    default:break;
    }
}

// Help update UI
void MainMenu::showSelection(){
    // Remove all possible yellow, then put yellow in the riht spot
    startLabel->setStyleSheet("");
    settingsLabel->setStyleSheet("");
    historyLabel->setStyleSheet("");
    switch (selectedIndex) {
    case 0:
        startLabel->setStyleSheet("background-color:yellow");
        break;
    case 1:
        settingsLabel->setStyleSheet("background-color:yellow");
        break;
    case 2:
        historyLabel->setStyleSheet("background-color:yellow");
        break;
    }
}

// Help launch the right child
void MainMenu::helpStartChild(){
    switch(selectedIndex){
    case 0:
        sessionScreen = new ActiveSessionScreen(facilities);
        startChild(sessionScreen);
        break;
    case 1:
        settingsMenu = new SettingsMenu(facilities);
        startChild(settingsMenu);
        break;
    case 2:
        historyMenu = new HistoryMenu(facilities);
        startChild(historyMenu);
        break;
    default:break;
    }
}
