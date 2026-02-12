#ifndef SESSION_H
#define SESSION_H

#include <vector>
#include <QDateTime>
#include <QString>
using namespace std;

/*
 * Stores enough information about a session to produce a summary later.
 * Also houses a static function for displaying time in seconds as a string.
 */

class Session
{
private:

    QDateTime* dateTime;                    // Date and time the session ended
    int challengeLevel;                     // Challenge level of session
    unsigned long long sessionLength;       // Duration of session in milliseconds
    double averageCoherence;                // Average coherence across session
    double achievementScore;                // Total achievement score
    double lowCoherenceTimeInPercentage;    // % of time in low coherence
    double mediumCoherenceTimeInPercentage; // % of time in medium coherence
    double highCoherenceTimeInPercentage;   // % of time in high coherence

public:
    // Static function: convert SECOND time to a string
    static QString getStringForTimeSeconds(unsigned long long sec);

    // Constructor & destructor
    Session(int challengeLevel,
            unsigned long long sessionLength,
            double averageCoherence,
            double achievementScore,
            double lowCoherenceTimeInPercentage,
            double mediumCoherenceTimeInPercentage,
            double highCoherenceTimeInPercentage,
            QDateTime* dateTime = nullptr);
    ~Session();

    //getter
    QDateTime* getTime() const { return dateTime; }
    int getChallengeLevel() const { return challengeLevel; }
    unsigned long long getSessionLengthMs() const { return sessionLength; }
    double getAverageCoherence() const { return averageCoherence; }
    double getAchievementScore() const { return achievementScore; }
    double getLowCoherenceTimeInPercentage() const { return lowCoherenceTimeInPercentage; }
    double getMediumCoherenceTimeInPercentage() const { return mediumCoherenceTimeInPercentage; }
    double getHighCoherenceTimeInPercentage() const { return highCoherenceTimeInPercentage; }


    //functions
};

#endif // SESSION_H
