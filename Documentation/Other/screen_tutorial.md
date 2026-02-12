This is a tutorial on how to use the ScreenMode class in code.

For a more detailed explanation of what the ScreenMode class is, see "Design_Explanation.pdf".

# A Brief Overview

*(You don't have to understand this part perfectly as long as you can follow the instructions in "Working with ScreenModes")*

ScreenModes are a way of separating the various functionality of different things that can occupy the device's screen.

A ScreenMode represents a set of UI components that can occupy the device's screen (e.g. a graph with labels, a list of labels forming a menu, some labels forming a "yes/no" dialog). ScreenModes handle events they are given (button presses, timer advances, etc.) in a way that is unique to them.

If needed, a ScreenMode can create another ScreenMode and ask it to temporarily take its place. Let's call the ScreenMode being created the child and its creator the parent. When a child is created, the child becomes visible immediately and the parent hides itself. The parent waits for the child to finish. While active, the child is the one handling events (the parent forwards its event to its child if it has one). Once a child indicates that it has finished, the parent gets any additional information that it needs out of the child (e.g. if the child was a "yes"/"no" dialog, the parent would ask it which option the user picked). The parent then makes itself visible again and deletes the child.

# Working with ScreenModes

Suppose that you want to create your own ScreenMode. Here is what you need to do:

ScreenMode is an abstract class. Start by creating a subclass of ScreenMode.

There are 4 functions that you will definitely need to implement no matter what. You may also need some additional functions if your ScreenMode spawns children of its own (see the "Creating one child of your own" subsection).

1. [Mandatory] The constructor

**IMPORTANT:** make sure that your constructor takes an argument like `Facilities* facilities`. Use this to initialize the base class part of your object. One way to do it is like this:

`YourSubClass::YourSubClass(Facilities* facilities, ...):
ScreenMode(facilities) ...
{...}`

The constructor is where you will dynamically generate the UI that you need. Typically, this involves creating a layout which may be one of {QGridLayout, QVBoxLayout, QHBoxLayout} and adding things like QLabels and QPushButtons to it using addWidget(). **IMPORTANT:** the ScreenMode base class has a protected function called getRootWidget(). **Set the parent of your master layout to be the value of getRootWidget().** For example:

`mainGrid = new QGridLayout(getRootWidget());`

This will ensure that your custom layout is hidden/shown appropriately AND that it gets deleted automatically. **If you do this, you will not need a destructor for your UI.**

2. [Mandatory] void handleEvent(Event* event)

This function defines how your ScreenMode will respond to events when it is active. Event is a class and we can add more to it if we need to. Currently, it has one function getType() which returns an enum InputType which has one of the values {Up, Down, Left, Right, Select, Back, Menu, Power}. Use a switch statement as you see fit. Don't forget that switch statements can have `default:` which catches anything you didn't include.

3. [Mandatory] bool isFinished()

After every call to handleEvent, your ScreenMode will be asked whether it is done. If you return true, your ScreenMode will be deleted and its parent will resume. For example: a "yes"/"no" dialog returns true if the user has made a decision. Implement this function as you see fit. **NOTE: If your ScreenMode is not a child of any other ScreenMode (which only applies to one ScreenMode: the root), then you can have this always return false.**

4. [Mandatory] void onChildFinished()

**If your ScreenMode never spawns children, then you can leave the contents of the function empty like so:**

`void YourSubClass::onChlidFinished(){}`

Otherwise, see the subsection below.

# Creating one child of your own

There are a number of things you need to do in order for your ScreenMode to have a child.

## Creating the child

When you are ready for a child to take your place, follow the steps below:

1. Create the child with the "new" keyword. You will have to provide the constructor with Facilities as well as any other arguments it needs.
2. **Make sure you store a reference to your child with its specific type!** You will use this reference to delete the child later. You will also need this reference if you want to query your child for results once it is finished.
3. Use the base class function startChild(ScreenMode* child) to start the child. Your child is now active instead of you.

## The onChildFinished function

**At the very least, this function needs to delete the child you created.** If you want to extract results from your child, you do so here right before deleting it. For example, my "yes"/"no" dialog has a function `getSelection()` which returns whether the user's final choice was "yes". **IMPORTANT:** If your own ScreenMode is a child that yields results, you must ensure that you provide getters to access those results once you are finished such as the `getSelection()` I mentioned above.

# Creating multiple children

You cannot have two children active at the same time. However, you may wish to create either one child or another based on circumstances. For example, depending on the user's selection, the main menu might create a graph child, a settings child, or a history child.

**If your ScreenMode can have one of several children, then it is up to you to track which child you last created.** This is because the onChildFinished function needs to know which child to extract results from and delete.

Here are the additional steps you need to take if you have multiple children:

1. Have a variable (boolean, int, enum, something like that) which tracks which child you created last.
2. Before creating a child, update the variable accordingly.
3. In onChildFinished(), have one case for every value of your variable (every child that you might have created).
