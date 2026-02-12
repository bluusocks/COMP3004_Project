#include "historymenu.h"

HistoryMenu::HistoryMenu(Facilities* facilities):
    ScreenMode(facilities),
    selectedSessionIndex(0), deleteSelected(false),
    finished(false)
{
    // Create grid layout to house components
    mainLayout = new QGridLayout(getRootWidget());
    mainLayout->setSpacing(0);

    // Create labels represeting a vertical list of sessions
    for(int i=0; i<NUM_ROWS; ++i){
        indexLabels[i] = new QLabel("i");
        nameLabels[i] = new QLabel("[Name Placeholder]");
        deleteLabels[i] = new QLabel("Delete");
        deleteLabels[i]->setAlignment(Qt::AlignCenter);
        mainLayout->addWidget(indexLabels[i], i,0,1,INDEX_WEIGHT);
        mainLayout->addWidget(nameLabels[i], i,INDEX_WEIGHT,1,NAME_WEIGHT);
        mainLayout->addWidget(deleteLabels[i], i,INDEX_WEIGHT+NAME_WEIGHT,1,DELETE_WEIGHT);
    }

    // Create special label on whole layout that appears when you have no sessions
    emptyNotificationLabel = new QLabel("You currently have no sessions saved.\nPress any key to continue.");
    emptyNotificationLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(emptyNotificationLabel, 0,0,NUM_ROWS,INDEX_WEIGHT+NAME_WEIGHT+DELETE_WEIGHT);

    // Give the components their initial look
    updateEverything();
}

bool HistoryMenu::isFinished(){ return finished; }

void HistoryMenu::handleEvent(Event *event){
    int numSessions = facilities->getHistory()->getNumSessions(); // Convenience variable
    if(numSessions <= 0){ // If no sessions, show "no sessions" message and exit if any key
        switch (event->getType()) {
        case Select: case Back: case Menu: case Up: case Down: case Left: case Right:
            finished = true;
            break;
        case Time: break;
        default:
            updateEverything();
            break;
        }
        return;
    }

    switch (event->getType()) {
    case Back: case Menu:   // Return from the menu using "back" or "menu"
        finished = true;
        break;
    case Down:              // Attempt to scroll down (unselects delete)
        selectedSessionIndex++;
        if(selectedSessionIndex >= numSessions) selectedSessionIndex = numSessions-1;
        deleteSelected = false;
        updateEverything();
        break;
    case Up:                // Attempt to scroll up (unselects delete)
        selectedSessionIndex--;
        if(selectedSessionIndex < 0) selectedSessionIndex = 0;
        deleteSelected = false;
        updateEverything();
        break;
    case Right:             // Select delete with right
        deleteSelected = true;
        updateEverything();
        break;
    case Left:              // Unselect delete with left
        deleteSelected = false;
        updateEverything();
        break;
    case Select:            // Select an option
        handleSelect();
        break;
    default: break;
    }
}

// Update whole appearance of menu
void HistoryMenu::updateEverything(){
    int numSessions = facilities->getHistory()->getNumSessions(); // Convenience variable

    // No sessions case; only show the notification label and return
    if(numSessions <= 0){
        for(int i=0; i<NUM_ROWS; ++i){
            showEmptyRow(i);
        }
        clearHighlights();
        emptyNotificationLabel->show();
        return;
    }

    emptyNotificationLabel->hide();

    // --- Smart scrolling algorithm ---

    // Determine what range of sessions is shown and which row is highlighted
    // Default case is the one where there are no more sessions than rows
    int startingIndex = 0;
    int selectedRow = selectedSessionIndex;
    if(facilities->getHistory()->getNumSessions() > NUM_ROWS){  // Other case
        // Try to keep cursor in the center of the screen but let it stray if the edge is near
        // This math is a little complicated but overall just boring
        if(selectedSessionIndex < ROW_RADIUS){ // Close to top edge
            startingIndex = 0;
            selectedRow = selectedSessionIndex;
        }else if(numSessions-1-selectedSessionIndex < ROW_RADIUS){ // Close to bottom edge
            startingIndex = numSessions - NUM_ROWS;
            selectedRow = NUM_ROWS - numSessions + selectedSessionIndex;
        }else{ // somewhere in the (potentially vast) middle
            startingIndex = selectedSessionIndex - ROW_RADIUS;
            selectedRow = ROW_RADIUS;
        }
    }

    // Use the variables above to update the menu appearance
    for(int i=0; i<NUM_ROWS; ++i){
        if(i >= numSessions){
            showEmptyRow(i);
        }else{
            showSessionRow(i, startingIndex+i);
        }
    }
    updateHighlight(selectedRow, deleteSelected);
}

// Make a certain row show a session (date and index)
void HistoryMenu::showSessionRow(int row, int sessionIndex){
    indexLabels[row]->setText(QString("%1").arg(sessionIndex+1));
    nameLabels[row]->setText(facilities->getHistory()->getSessionReversed(sessionIndex).getTime()->toString(Qt::ISODate));
    deleteLabels[row]->setText("Delete");
}

// Make a certain row show nothing
void HistoryMenu::showEmptyRow(int row){
    indexLabels[row]->setText("");
    nameLabels[row]->setText("");
    deleteLabels[row]->setText("");
}

// Clear all current yellow highlights
void HistoryMenu::clearHighlights(){
    for(int i=0; i<NUM_ROWS; ++i){
        indexLabels[i]->setStyleSheet("");
        nameLabels[i]->setStyleSheet("");
        deleteLabels[i]->setStyleSheet("");
    }
}

// Update highlight to be in particular place
void HistoryMenu::updateHighlight(int row, bool isDelete){
    clearHighlights();
    // Redraw the new highlight
    if(isDelete){   // "Delete" icon is selected
        deleteLabels[row]->setStyleSheet("background-color:yellow");
    }else{          // "Delete" icon is not selected, jsut the normal session
        indexLabels[row]->setStyleSheet("background-color:yellow");
        nameLabels[row]->setStyleSheet("background-color:yellow");
    }
}

// Handle "select" input: confirm deletion or show a summary
void HistoryMenu::handleSelect(){
    Session curSession = facilities->getHistory()->getSessionReversed(selectedSessionIndex);
    if(deleteSelected){ // Time to delete a session, ask yes/no beforehand
        childIsSummary = false;
        // Create and launch confirm child
        QString timeString = curSession.getTime()->toString(Qt::ISODate);
        confirmChild = new ConfirmationScreen(
                    facilities,
                    QString("Delete this session permanently?\n%1").arg(timeString));
        startChild(confirmChild);
    }else{  // Time to show current session
        childIsSummary = true;
        summaryChild = new SummaryScreen(facilities, &curSession);
        startChild(summaryChild);
    }
}

void HistoryMenu::onChildFinished(){
    if(childIsSummary){ // Just returned from summary
        delete summaryChild;
    }else{ // Just confirmed (or cancelled) deletion
        if(confirmChild->getSelection()){
            facilities->getHistory()->deleteSessionReversed(selectedSessionIndex);
            if(selectedSessionIndex >= facilities->getHistory()->getNumSessions()) selectedSessionIndex = facilities->getHistory()->getNumSessions()-1;
        }
        deleteSelected = false;
        updateEverything();
        delete confirmChild;
    }
}
