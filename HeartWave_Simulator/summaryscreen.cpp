#include "summaryscreen.h"

SummaryScreen::SummaryScreen(Facilities* facilities, Session* session):
    ScreenMode(facilities), session(session), finished(false)
{
    mainGrid = new QGridLayout(getRootWidget());
    QString tempStr;

    // Create labels with all needed information regarding the past session
    // This is the majority of the code in this class

    // Session date
    tempStr = QString("Summary for a session that finished at: %1").arg(session->getTime()->toString(Qt::ISODate));
    dateTimeLabel = new QLabel(tempStr);
    mainGrid->addWidget(dateTimeLabel);

    // Challenge level
    tempStr = QString("Challenge Level: %1").arg(session->getChallengeLevel());
    challengeLabel = new QLabel(tempStr);
    mainGrid->addWidget(challengeLabel);

    // Session length
    tempStr = QString("Session Length: %1").arg(Session::getStringForTimeSeconds(session->getSessionLengthMs()/1000));
    lengthLabel = new QLabel(tempStr);
    mainGrid->addWidget(lengthLabel);

    // Average coherence across the session (If negative, display N/A)
    if(session->getAverageCoherence() < 0){
        tempStr.sprintf("Average Coherence: N/A");
    }else{
         tempStr.sprintf("Average Coherence: %.3f", session->getAverageCoherence());
    }
    avgCoherenceLabel = new QLabel(tempStr);
    mainGrid->addWidget(avgCoherenceLabel);

    // Achievement score
    tempStr.sprintf("Achievement score: %.1f", session->getAchievementScore());
    achievementLabel = new QLabel(tempStr);
    mainGrid->addWidget(achievementLabel);

    // % of time spent in low coherence (If negative, display N/A)
    if(session->getLowCoherenceTimeInPercentage() < 0){
        tempStr.sprintf("Portion of time spent in low coherence: N/A");
    }else{
        tempStr.sprintf("Portion of time spent in low coherence: %.2f%%", 100*session->getLowCoherenceTimeInPercentage());
    }
    lowLabel = new QLabel(tempStr);
    mainGrid->addWidget(lowLabel);

    // % of time spent in medium coherence (If negative, display N/A)
    if(session->getMediumCoherenceTimeInPercentage() < 0){
        tempStr.sprintf("Portion of time spent in medium coherence: N/A");
    }else{
        tempStr.sprintf("Portion of time spent in medium coherence: %.2f%%", 100*session->getMediumCoherenceTimeInPercentage());
    }
    mediumLabel = new QLabel(tempStr);
    mainGrid->addWidget(mediumLabel);

    // % of time spent in high coherence (If negative, display N/A)
    if(session->getHighCoherenceTimeInPercentage() < 0){
        tempStr.sprintf("Portion of time spent in high coherence: N/A");
    }else{
        tempStr.sprintf("Portion of time spent in high coherence: %.2f%%", 100*session->getHighCoherenceTimeInPercentage());
    }
    highLabel = new QLabel(tempStr);
    mainGrid->addWidget(highLabel);

    promptLabel = new QLabel("Press any key to continue.");
    mainGrid->addWidget(promptLabel);
}

bool SummaryScreen::isFinished(){ return finished; }

void SummaryScreen::handleEvent(Event *event){
    // Exit if any key
    switch(event->getType()){
    case Back: case Menu: case Select: case Up: case Down: case Left: case Right:
        finished = true;
        break;
    default:break;
    }
}

void SummaryScreen::onChildFinished(){}
