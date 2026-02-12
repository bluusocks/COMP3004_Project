#include "confirmationscreen.h"

ConfirmationScreen::ConfirmationScreen(Facilities* facilities, const QString& text):
    ScreenMode(facilities), finished(false)
{
    // Create UI components in a grid fashion
    // Prompt label spans 3 rows to give it more weight
    mainGrid = new QGridLayout(getRootWidget());
    textLabel = new QLabel(text);
    textLabel->setAlignment(Qt::AlignCenter);
    mainGrid->addWidget(textLabel, 0, 0, 3, 0);
    noLabel = new QLabel("No");
    noLabel->setAlignment(Qt::AlignCenter);
    mainGrid->addWidget(noLabel, 3, 0);
    yesLabel = new QLabel("Yes");
    yesLabel->setAlignment(Qt::AlignCenter);
    mainGrid->addWidget(yesLabel, 3, 1);

    // Set the initial appearence of the UI components
    setSelection(false);
}

void ConfirmationScreen::setSelection(bool value){
    selection = value;
    // Change UI to reflect which option is currently selected
    QLabel* selectedLabel = selection ? yesLabel : noLabel;
    QLabel* unselectedLabel = selection ? noLabel : yesLabel;
    selectedLabel->setStyleSheet("background-color: yellow");
    unselectedLabel->setStyleSheet("");
}

bool ConfirmationScreen::isFinished(){ return finished; }

void ConfirmationScreen::handleEvent(Event* event){
    // R/L: change selection
    // Select: lock in selection and leave
    // Back/Menu: Select "no" and leave
    switch(event->getType()){
    case Right:
        setSelection(true);
        break;
    case Left:
        setSelection(false);
        break;
    case Select:
        finished = true;
        break;
    case Back: case Menu:
        setSelection(false);
        finished = true;
    default: break;
    }
}

void ConfirmationScreen::onChildFinished(){}

bool ConfirmationScreen::getSelection(){ return selection; }
