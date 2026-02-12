#include "facilities.h"

Facilities::Facilities(Ui::MainWindow* staticUI):
    staticUI(staticUI), history(), pulseState(true)
{
    setDefaultSettings();
    history.addSampleData(); // History is given some sample data
}

Ui::MainWindow* Facilities::getStaticUI(){ return staticUI; }
History* Facilities::getHistory(){ return &history; }

// Settings Getters / Setters
int Facilities::getBreathRate(){ return breathRate; }
void Facilities::setBreathRate(int input){
    breathRate = input;
    if(breathRate < 1) breathRate = 1;
    if(breathRate > 30) breathRate = 30;
}
int Facilities::getChallengeLevel(){ return challengeLevel; }
void Facilities::setChallengeLevel(int level){
    challengeLevel = level;
    if(challengeLevel < 1) challengeLevel = 1;
    if(challengeLevel > 4) challengeLevel = 4;
}

void Facilities::setDefaultSettings(){
    breathRate = 10;
    challengeLevel = 1;
}

// Coherence thresholds based on current challenge level
double Facilities::getHighCoherenceThreshold(){
    double thresholds[4] = {0.9, 2.1, 4.0, 6.0};
    return thresholds[challengeLevel-1];
}
double Facilities::getMediumCoherenceThreshold(){
    double thresholds[4] = {0.5, 0.6, 1.8, 4.0};
    return thresholds[challengeLevel-1];
}

// Controlling the "beep" UI
void Facilities::startBeep(){
    // Print "beep" with a yellow background, begin countdown till end of beep
    staticUI->audioLabel->setText("BEEP!");
    staticUI->audioLabel->setStyleSheet("background-color:yellow");
    beeptimer = BEEP_TICK_DURATION;
}
void Facilities::decrementBeepTimer(){
    // Decrement beep countdown; if 0, undo yellow color and print "..."
    if(beeptimer > 0){
        --beeptimer;
        if(beeptimer <= 0){
            staticUI->audioLabel->setText("...");
            staticUI->audioLabel->setStyleSheet("");
        }
    }
}

// State of pulse
void Facilities::togglePulse(){ pulseState = !pulseState; }
bool Facilities::hasPulse(){ return pulseState; }
