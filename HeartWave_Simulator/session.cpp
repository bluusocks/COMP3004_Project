#include "session.h"

Session::Session(int challengeLevel,
        unsigned long long sessionLength,
        double averageCoherence,
        double achievementScore,
        double lowCoherenceTimeInPercentage,
        double mediumCoherenceTimeInPercentage,
        double highCoherenceTimeInPercentage,
        QDateTime* dateTime
)
    : challengeLevel(challengeLevel)
    , sessionLength(sessionLength)
    , averageCoherence(averageCoherence)
    , achievementScore(achievementScore)
    , lowCoherenceTimeInPercentage(lowCoherenceTimeInPercentage)
    , mediumCoherenceTimeInPercentage(mediumCoherenceTimeInPercentage)
    , highCoherenceTimeInPercentage(highCoherenceTimeInPercentage)
{
    // Set dateTime to current dateTime if null (this is the default)
    // Always invoke a copy constructor and delete dateTime later
    if(dateTime == nullptr){
        this->dateTime = new QDateTime(QDateTime::currentDateTime());
    }else{
        this->dateTime = new QDateTime(*dateTime);
    }
}

Session::~Session(){
    // dateTime is apparently deleted automatically; deleting it here causes a double-free crash
}

// Static function: convert SECOND time to a string
QString Session::getStringForTimeSeconds(unsigned long long sec){
    unsigned long long min = sec/60;
    sec = sec % 60;
    unsigned long long hours = min/60;
    min = min % 60;
    QString outputString;
    //  If 0 hours, omit hours
    if(hours > 0){
        return outputString.sprintf("%llu:%02llu:%02llu", hours, min, sec);
    }
    return outputString.sprintf("%llu:%02llu", min, sec);
}


