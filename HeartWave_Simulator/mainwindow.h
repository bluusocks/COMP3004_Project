#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QWidget>
#include <QObject>
#include "facilities.h"
#include "mainmenu.h"
#include "defs.h"
#include "history.h"

/*
 * MainWindow: entry point of the program.
 * Initializes everything.
 * Responds to UI events.
 * Uses a timer to trigger tick events.
 * Also tracks on/off status (whether rootScreen is null) and battery level.
 * Some keyboard inputs also supported; minimal conflict with components.
 */

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
protected:
    // Map exisitng handlers to keyboard for convenience
    // Space/Return -> Select
    // Arrows -> Arrows
    // B -> Back
    // M -> Menu
    // P -> Power
    void keyPressEvent(QKeyEvent* event) override;
    bool eventFilter(QObject* obj, QEvent* event) override;

private slots:
    // Button press handlers
    void handleRight();
    void handleLeft();
    void handleUp();
    void handleDown();
    void handleSelect();
    void handleBack();
    void handleMenu();
    void handlePower();
    void toggleContact(); // Meta-level button

    // Triggering time-related events one tick at a time (using QTimer)
    void advanceTime();

    void batteryInput(); // Change battery to match value set in spinbox
private:
    Ui::MainWindow *ui;         // Statically generated UI

    Facilities* allFacilities;  // Facilities object for the device (see Facilities class)
    ScreenMode* rootScreen;     // The root screen in the screen stack (see ScreenMode)
                                // null : device is off
                                // non-null -> it is an instance of MainMenu : device is on.

    QTimer *timer;              // Timer to trigger ticks.
    int ticksTillBatteryDrop;   // Ticks till battery decrements

    bool trySendEvent(EventType); // Send a button event of specified type to rootWindow if it is non-null
    bool catchKeyInput(QKeyEvent* event); // Catch relevant key inputs, return whether the key was caught
    void tryTurnOnDevice(); // Turn on device if it is off and it has power left
    void tryTurnOffDevice(); // Turn off device if it is on
};
#endif // MAINWINDOW_H
