#include "settingsmenu.h"

SettingsMenu::SettingsMenu(Facilities* facilities):
    ScreenMode(facilities), finished(false), curSelection(0)
{
    // Create UI components
    mainLayout = new QVBoxLayout(getRootWidget());
    challengeEntry = new ValueChangerUI("Challenge Level", facilities->getChallengeLevel(), 1, 4);
    mainLayout->addWidget(challengeEntry);
    paceEntry = new ValueChangerUI("Breathing Pace (sec)", facilities->getBreathRate(), 1, 30);
    mainLayout->addWidget(paceEntry);
    resetLabel = new QLabel("Clear History and Reset Device");
    mainLayout->addWidget(resetLabel);

    // Set initial appearence of UI components
    updateSettingsValues();
    showSelection();
}

bool SettingsMenu::isFinished(){ return finished; }

void SettingsMenu::handleEvent(Event *event){
    switch (event->getType()) {
    case Back: case Menu:   // Go back to main menu with back/menu
        finished = true;
        break;
    case Up:                // Attempt to scroll up
        curSelection--;
        if(curSelection < 0) curSelection = 0;
        showSelection();
        break;
    case Down:              // Attempt to scroll down
        curSelection++;
        if(curSelection > 2) curSelection = 2;
        showSelection();
        break;
    case Right:             // Attempt to increment current setting
        if(curSelection == 0){
            challengeEntry->increment();
            facilities->setChallengeLevel(challengeEntry->getValue());// Change the challenge value in facilities
        }else if(curSelection == 1){
            paceEntry->increment();
            facilities->setBreathRate(paceEntry->getValue()); //set breathing rate in facilities
        }

        break;
    case Left:              // Attempt to decrement current setting
        if(curSelection == 0){
            challengeEntry->decrement();
            facilities->setChallengeLevel(challengeEntry->getValue());// Change the challenge value in facilities
        }else if(curSelection == 1){
            paceEntry->decrement();
            facilities->setBreathRate(paceEntry->getValue()); //set breathing rate in facilities
        }
        break;
    case Select:            // Trigger confirmation of device reset if reset is selected
        if(curSelection == 2){
            confirmChild = new ConfirmationScreen(
                        facilities,
                        QString("Are you sure you want to erase all device data permanently?")
                        );
            startChild(confirmChild);
        }
        break;
    default: break;
    }
}

void SettingsMenu::onChildFinished(){
    // ConfirmationScreen is only possible child, proceed based on its result
    if(confirmChild->getSelection()){
        // Wipe all data in history and restore settings to default
        facilities->getHistory()->clearHistory();
        facilities->setDefaultSettings();
        updateSettingsValues();
    }
    delete confirmChild;
}

// Update yellow highlight
void SettingsMenu::showSelection(){
    if(curSelection == 0){
        challengeEntry->highlight();
        paceEntry->unhighlight();
        resetLabel->setStyleSheet("");
    }else if(curSelection == 1){
        challengeEntry->unhighlight();
        paceEntry->highlight();
        resetLabel->setStyleSheet("");
    }else{
        challengeEntry->unhighlight();
        paceEntry->unhighlight();
        resetLabel->setStyleSheet("background-color: yellow");
    }
}

// Update UI to reflect settings values in facilities
void SettingsMenu::updateSettingsValues(){
    challengeEntry->setValue(facilities->getChallengeLevel());
    paceEntry->setValue(facilities->getBreathRate());
}
