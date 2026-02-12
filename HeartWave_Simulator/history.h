#ifndef HISTORY_H
#define HISTORY_H

#include "session.h"

using namespace std;

/*
 * Stores a collection of the user's past sessions.
 * Provides convenient access to said sessions.
 * Has the option to generate some sample data.
 */

class History
{
private:
    vector<Session> history;
public:
    History();
    ~History();

    //getter
    vector<Session> const &getHistory(){ return this->history; }

    //clear all history
    void clearHistory();
    //remove a [i]th session
    void deleteSession(int i);
    // Remove session at [numSession-1 -i] (index i going in reverse)
    void deleteSessionReversed(int i);
    //add session at the back
    void addSession(Session newSession);
    //get session at [i]
    Session getSession(int i);
    // Get session at [numSessions-1 - i] (index i going in reverse)
    // This helps place the most recent sessions first
    Session getSessionReversed(int i);
    // Get number of sessions stored
    int getNumSessions();

    // Add some sample session data to the current instance for testing purposes
    void addSampleData();
};

#endif // HISTORY_H
