#include "history.h"


History::History()
{

}
History::~History(){

}
//clear all history
void History::clearHistory(){
    this->history.clear();
}

//remove a [i]th session
void History::deleteSession(int i){
    this->history.erase(this->history.begin()+i);
}

// Remove session at [numSession-1 -i] (index i going in reverse)
void History::deleteSessionReversed(int i){
    history.erase(history.begin()+(history.size()-1-i));
}

//add session at the back
void History::addSession(Session newSession){
    this->history.push_back(newSession);
}

//get session at [i]
Session History::getSession(int i){
    return history[i];
}

// Get session at [numSessions-1 - i] (index i going in reverse)
Session History::getSessionReversed(int i){
    return history[history.size()-1 - i];
}

// Get number of sessions stored
int History::getNumSessions(){
    return history.size();
}

// Add some sample session data to the current instance for testing purposes
void History::addSampleData(){
    // This data is fake and may not make sense
    addSession(Session(1,1000,3.72,3720,0.3,0.5,0.2));
    addSession(Session(3,100,3.72,372,0.3,0.5,0.2));
    addSession(Session(2,10000,3.72,37200,0.3,0.5,0.2));
    addSession(Session(2,100000,3.72,372000,0.3,0.5,0.2));
    addSession(Session(1,2000,3.72,7440,0.3,0.5,0.2));
    addSession(Session(4,3000,3.72,11160,0.3,0.5,0.2));
    addSession(Session(3,0,-1,0,-1,-1,-1));
    addSession(Session(2,0,-1,0,-1,-1,-1));
    addSession(Session(1,0,-1,0,-1,-1,-1));
}
