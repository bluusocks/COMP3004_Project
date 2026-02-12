#ifndef SCREENMODE_H
#define SCREENMODE_H

#include <QtGlobal>
#include <QWidget>
#include "event.h"
#include "facilities.h"

/*
 * Abstract class or interface; very important for UI management
 * See very detailed explanation below.
 * (For instructions on how to work with this class, see "screen_tutorial.md")
 */

class ScreenMode
{
public:
    ScreenMode(Facilities* facilities);
    virtual ~ScreenMode();

    void handleOrForwardEvent(Event* event);

    virtual bool isFinished() = 0;
protected:
    QWidget* getRootWidget();
    void startChild(ScreenMode* child);

    virtual void handleEvent(Event* event) = 0;
    virtual void onChildFinished() = 0;

    Facilities* facilities;
private:
    QWidget* rootWidget;
    ScreenMode* child;
};

#endif // SCREENMODE_H

/*
 * This class exists as a solution to the following problems:
 *  1) The device screen needs to switch between various contents like graphs and menus (lest it have all of them visible at once)
 *  2) Each set of screen contents reacts to inputs differently
 *  3) Sometimes, information about a screen which is not currently visible needs to be remembered
 *       e.g. while not completely necessary, it is nice to keep your place in
 *       the list of sessions when going from history menu to session summary and back
 *
 * This class is a fusion of the following aspects:
 *  1) The Qt components comprising the contents of a screen
 *  2) A state pattern which defines the behavior of a screen
 *  3) A stack data structure where screens are "called" by other screens, much like the function call stack
 *
 * Aspect 1 solves problem 1 (with a little help from aspect 3, more on that later).
 * The UI components representing a screen are created in the constructor.
 * The root of the component tree is set to getRootWidget() (a dummy widget), which ensures that:
 *  1) All of the components can be properly deleted by deleting root widget
 *  2) All of the components can be hidden/unhidden at once by hiding or showing the root widget
 *     This allows for only one screen to be visible at a time
 *
 * Aspect 2 solves problem 2.
 * Each screen implements handleEvent(Event* event) to respond to events in its own way.
 * (Also see Event class)
 *
 * Aspect 3 solves problem 3.
 * My inspiration for this was Android's callActivityForResult
 * A screen has the option of launching a child screen using startChild(ScreenMode* child).
 * While the child is active, the parent becomes hidden but retains the state it was in so it can resume exactly the way it was.
 * Any parent that has a child forwards event handling to the child; hence, the public function handleOrForwardEvent(Event* event).
 * Effectively, the child takes the parent's place.
 * Any screen that can be created as a child must implement isFinished() to return true when the screen is done.
 * MainMenu is an exception because it is the root of the screen stack and so its isFinished() always returns false.
 * After every event, parents ask their children if they are finished.
 * If they are, the parent's onChildFinished() function triggers.
 * This function gives the parent the opportunity to query its child for relevant information before it gets deleted.
 * e.g. the parent of a ConfirmationScreen uses bool getSelection() to determine which option (yes/no) the user picked.
 *
 * Quirks of onChildFinished():
 * In an ideal implementation of this class, the startChild(ScreenMode* child) function would be different.
 * It would be templated by the specific type of the child and it would take an additional argument: a callback function.
 * I could not find a way of implementing this without void* or some other shenanigans that may or may not be considered bad form.
 * The result of this is that more responsibility is dumped on the derived class than I would have liked.
 * The derived class is responsible for keeping references to its children with their specific types.
 * If it has multiple children, then it is responsible for tracking which child is currently active.
 * Furthermore, onChildFinished() is responsible for deleting the child once it is done with it.
 * While not perfect, this setup does keep the specific type of the child so it can be queried for results in a way that is unique to it.
 *
 * One last problem that arises is that screens need to have shared access to various information such as settings and history.
 * This is why an instance of the Facilities class is passed around from screen it screen.
 * This object contains all things that are permanent and need to be accessed by multiple ScreenModes (see Facilities class).
 * In hindsight, it could have been named "model" because it ends up representing most of the more permanent parts of the device's state.
 */
