#include "screenmode.h"

ScreenMode::ScreenMode(Facilities* facilities):
    facilities(facilities), child(nullptr)
{
    // Dummy widget to serve as root for all components in the concrete implementation
    // Place this widget onto the screen in static UI
    rootWidget = new QWidget();
    facilities->getStaticUI()->screenContainer->addWidget(rootWidget);
}

ScreenMode::~ScreenMode(){
    delete rootWidget;
    if(child != nullptr){
        delete child;
    }
}

// Window needs to handle an event
// If the window has a child (and is thus "inactive"), ask the child to handle the event
// If the child becomes ready to close after handling the input, close it and continue via your own "onChildFinished" function
// If the window doesn't have a child, trigger the appropriate handler
void ScreenMode::handleOrForwardEvent(Event *event){
    if(child != nullptr){ // If child, forward event to child
        child->handleOrForwardEvent(event);
        if(child->isFinished()){ // If child is finished, clear child and trigger appropriate handler
            // (do NOT delete the child, that would cause problems)
            child = nullptr;
            rootWidget->show();
            onChildFinished();
        }
    }else{ // If no child, you should handle the input yourself
        handleEvent(event);
    }
}

QWidget* ScreenMode::getRootWidget(){ return rootWidget; }

void ScreenMode::startChild(ScreenMode *child){
    // Child has just been created and is thus visible
    // Hide yourself and store the fact that you have a child
    rootWidget->hide();
    this->child = child;
}
