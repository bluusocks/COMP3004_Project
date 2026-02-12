#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , ticksTillBatteryDrop(TICKS_PER_BATTERY_DROP)
{
    ui->setupUi(this);
    setWindowTitle("HeartWave Simulator");

    // Create and initialize a facilities object to be used across the program
    allFacilities = new Facilities(ui);

    // Initially, the device is off and has nothing on its screen
    rootScreen = nullptr;
    // Hide static elements that are part of the "screen"
    ui->battery->hide();
    ui->pulseLabel->hide();

    // Hook up static buttons to handlers
    connect(ui->upButton, SIGNAL(released()), this, SLOT(handleUp()));
    connect(ui->downButton, SIGNAL(released()), this, SLOT(handleDown()));
    connect(ui->rightButton, SIGNAL(released()), this, SLOT(handleRight()));
    connect(ui->leftButton, SIGNAL(released()), this, SLOT(handleLeft()));
    connect(ui->selectButton, SIGNAL(released()), this, SLOT(handleSelect()));
    connect(ui->backButton, SIGNAL(released()), this, SLOT(handleBack()));
    connect(ui->menuButton, SIGNAL(released()), this, SLOT(handleMenu()));
    connect(ui->powerButton, SIGNAL(released()), this, SLOT(handlePower()));
    connect(ui->toggleContactButton, SIGNAL(released()), this, SLOT(toggleContact()));

    // Hook up spinbox for setting battery level
    connect(ui->batterySpinBox, SIGNAL(valueChanged(int)), this, SLOT(batteryInput()));

    // Set up timer to trigger tick events every once in a while
    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(advanceTime()));
    timer->start(MILLISECONDS_PER_TICK);

    // Support keyboard inputs
    // Install the event filter below to make sure components do not steal the crucial keyboard inputs
    // The only downside is that arrows will not work when typing in the spinbox
    ui->upButton->installEventFilter(this);
    ui->downButton->installEventFilter(this);
    ui->rightButton->installEventFilter(this);
    ui->leftButton->installEventFilter(this);
    ui->selectButton->installEventFilter(this);
    ui->backButton->installEventFilter(this);
    ui->menuButton->installEventFilter(this);
    ui->powerButton->installEventFilter(this);
    ui->coherencySlider->installEventFilter(this);
    ui->batterySpinBox->installEventFilter(this);
}

MainWindow::~MainWindow()
{
    delete rootScreen;
    delete allFacilities;
    delete ui;
}

// Map exisitng handlers to keyboard for convenience
// Space/Enter -> Select
// Arrows -> Arrows
// B -> Back
// M -> Menu
// P -> Power
void MainWindow::keyPressEvent(QKeyEvent *event){
    catchKeyInput(event);
}
bool MainWindow::eventFilter(QObject *obj, QEvent *event){
    if(event->type() == QEvent::KeyPress){
        QKeyEvent* keyEvent = static_cast<QKeyEvent*>(event);
        // Eat relevant inputs
        if(catchKeyInput(keyEvent)){
           return true;
        }
    }
    return QObject::eventFilter(obj, event);
}
// Catch relevant key inputs, return whether the key was caught
bool MainWindow::catchKeyInput(QKeyEvent *event){
    switch(event->key()){
        case Qt::Key_Space: case Qt::Key_Return: handleSelect(); break;
        case Qt::Key_B: handleBack(); break;
        case Qt::Key_M: handleMenu(); break;
        case Qt::Key_P: handlePower(); break;
        case Qt::Key_Right: handleRight(); break;
        case Qt::Key_Left: handleLeft(); break;
        case Qt::Key_Up: handleUp(); break;
        case Qt::Key_Down: handleDown(); break;
        default:
            return false;
            break;
    }
    return true;
}

// Button handlers
void MainWindow::handleUp(){
    trySendEvent(Up);
}
void MainWindow::handleDown(){
    trySendEvent(Down);
}
void MainWindow::handleRight(){
    trySendEvent(Right);
}
void MainWindow::handleLeft(){
    trySendEvent(Left);
}
void MainWindow::handleSelect(){
    trySendEvent(Select);
}
void MainWindow::handleBack(){
    trySendEvent(Back);
}
void MainWindow::handleMenu(){
    trySendEvent(Menu);
}
void MainWindow::handlePower(){
    if(rootScreen != nullptr){ // If on, turn off
        tryTurnOffDevice();
    } else { // If off, try turning on (may fail if battery is 0)
        tryTurnOnDevice();
    }
}
void MainWindow::toggleContact(){
    // Toggle the contact state in facilities
    allFacilities->togglePulse();
    // Change UI to reflect the new state
    if(allFacilities->hasPulse()){
        ui->pulseLabel->setText("Pulse Detected");
        ui->pulseLabel->setStyleSheet("");
        ui->toggleContactButton->setText("Disconnect Pulse");
    }else{
        ui->pulseLabel->setText("No Pulse Detected");
        ui->pulseLabel->setStyleSheet("background-color:pink");
        ui->toggleContactButton->setText("Connect Pulse");
    }
}

// Tick event
void MainWindow::advanceTime(){
    // Propagate tick event through ScreenMode system
    trySendEvent(Time);

    // Turn off if out of power
    if(ui->battery->value() == 0){
        tryTurnOffDevice();
    }
    // Decrease remaining time for beep
    allFacilities->decrementBeepTimer();

    // Decrease battery slowly (if device is on and checkbox allows battery to decrease)
    if(rootScreen != nullptr && !ui->neverDecreaseBox->isChecked()){
        --ticksTillBatteryDrop;
        if(ticksTillBatteryDrop <= 0){
            ticksTillBatteryDrop = TICKS_PER_BATTERY_DROP;
            ui->battery->setValue(ui->battery->value()-1);
            ui->batterySpinBox->setValue(ui->battery->value()); //sets spinbox value as well as battery value
        }
    }
}

// Turn on device if it is off and it has power left
// Do this by creating a MainMenu and assigning it as the rootScreen
void MainWindow::tryTurnOnDevice(){
    if(rootScreen == nullptr && ui->battery->value() > 0){
        rootScreen = new MainMenu(allFacilities);
        ui->battery->show(); // Unhide static components that are technically on the device's screen
        ui->pulseLabel->show();
    }
}

// Turn off device if it is on
// Do this by calling the destructor of rootScreen and setting it to null
void MainWindow::tryTurnOffDevice(){
    if(rootScreen != nullptr){
        trySendEvent(Power); // Be sure to propagate a Power event through rootScreen beforehand
        delete rootScreen;
        rootScreen = nullptr;
        ui->battery->hide(); // Hide static components that are technically on the device's screen
        ui->pulseLabel->hide();
    }
}

// Change battery to match value set in spinbox
void MainWindow::batteryInput(){
    ui->battery->setValue(ui->batterySpinBox->value());
}

// Send a button event of specified type to rootWindow if it is non-null
bool MainWindow::trySendEvent(EventType type) {
    if(rootScreen == nullptr){
        return false;
    }
    else {
        Event event(type);
        rootScreen->handleOrForwardEvent(&event);
        return true;
    }
}
