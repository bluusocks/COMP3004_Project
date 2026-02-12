#include "activesessionscreen.h"

ActiveSessionScreen::ActiveSessionScreen(Facilities* facilities):
    ScreenMode(facilities),
    finished(false),        // Lot of initial values
    dataGen(facilities),
    sumOfAllCoherence(0),
    achievement(0),
    lengthMilliseconds(0),
    lengthTicks(0),
    totalPoints(0),
    lowCoherencePeriods(0),
    mediumCoherencePeriods(0),
    highCoherencePeriods(0),
    numCoherencePeriods(0),
    pacerPhase(0),
    ticksTillDataPoint(TICKS_PER_POINT_ADDED),
    ticksTillPacerUpdate(TICKS_PER_PACER_UPDATE),
    ticksTillAchievementUpdate(TICKS_PER_ACHIEVEMENT_UPDATE),
    ticksTillLengthUpdate(TICKS_PER_LENGTH_UPDATE)
{
    // Create grid to house components
    mainLayout = new QGridLayout(getRootWidget());
    mainLayout->setContentsMargins(0,0,0,0);
    mainLayout->setSpacing(0);

    // Create labels (beefy but not very interesting code)
    coherenceTitleLabel = new QLabel("Coherence");
    coherenceTitleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(coherenceTitleLabel,0,0);
    lengthTitleLabel = new QLabel("Length");
    lengthTitleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(lengthTitleLabel,0,1);
    achievementTitleLabel = new QLabel("Achievement");
    achievementTitleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(achievementTitleLabel,0,2);
    coherenceValueLabel = new QLabel("N/A");
    coherenceValueLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(coherenceValueLabel,1,0);
    lengthValueLabel = new QLabel(Session::getStringForTimeSeconds(0));
    lengthValueLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(lengthValueLabel,1,1);
    achievementValueLabel = new QLabel("0.00");
    achievementValueLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(achievementValueLabel,1,2);

    // Add custom graph widget
    graph = new GraphUI();
    mainLayout->addWidget(graph, 2,0,8,3);
    // Adjust X axis parameters (see GraphUI class)
    graph->setMinX(-64);
    graph->setMaxX(0);
    graph->setXLabels(0,10);
    graph->setXAxisTitle("Seconds from Present");
    graph->setRightMargin(20);
    // Adjust Y axis parameters
    graph->setMinY(0);
    graph->setMaxY(200);
    graph->setYLabels(0,20);
    graph->setYAxisTitle("Heart Rate (bpm)");
    graph->setTopMargin(20);

    graph->update();

    // Add Breath Pacer
    breathPacer = new QProgressBar();
    breathPacer->setValue(50); //starts at 50 because the graph does too
    breathPacer->setTextVisible(false);
    mainLayout->addWidget(breathPacer,10,0,1,3);

    // LEDs off by default
    setLEDs(NoCoherence);
}

bool ActiveSessionScreen::isFinished(){ return finished; }

// Add one data point to the graph assuming time has progressed as expected
void ActiveSessionScreen::addDataPoint(){
    // Get coherence from slider value; normalize it to the range 0 - 16
    QSlider* slider = facilities->getStaticUI()->coherencySlider;
    double currentCoherency = 16.0*(double)(slider->value())/(double)(slider->maximum());
    double xValue = ((double)totalPoints)*TICKS_PER_POINT_ADDED*MILLISECONDS_PER_TICK/1000.0; // Sync with breathing pacer
    double newVal = dataGen.generate(xValue, currentCoherency); //create new value based on coherency and current x value
    latestHRValues.push_back(newVal); //add to latestHRValues deque
    if(latestHRValues.size()>POINTS_SHOWN_IN_GRAPH){ latestHRValues.pop_front(); }
    std::vector<double> cpyVec; //vector for passing to graph, shove everything from latestHRValues in here
    std::copy(latestHRValues.begin(), latestHRValues.end(), std::inserter(cpyVec, cpyVec.end()));
    // Add points to graph with padding if not full 64sec and update graph
    graph->setLeftPointPadding(POINTS_SHOWN_IN_GRAPH-cpyVec.size());
    graph->setYValuesEvenlySpaced((std::vector<double>) cpyVec, -64, 0.5);
    graph->update();
    totalPoints++;

    // Tally up coherence value to track average coherence and achievement
    sumOfAllCoherence += currentCoherency;
    latestCoherence.push_front(currentCoherency);
    if(latestCoherence.size() > POINTS_SHOWN_IN_GRAPH){
        latestCoherence.pop_back();
    }
}

// Update breathing pacer bar assuming time has progressed as expected
void ActiveSessionScreen::updateBreathPacer(){
    // Progress a little further along the x axis of the sinusoid shape
    pacerPhase += 2 * M_PI * MILLISECONDS_PER_TICK*TICKS_PER_PACER_UPDATE/(1000.0 * facilities->getBreathRate());
    // Keep the x value small
    if(pacerPhase > 2*M_PI) pacerPhase -= 2*M_PI;
    // Convert this to the sinusoid's y value (round by adding 0.5 then flooring)
    int pacerValue = (int) (50.5 + 50*sin(pacerPhase));
    // Correct out-of-bounds values just in case
    if(pacerValue > 100) pacerValue = 100;
    if(pacerValue < 0) pacerValue = 0;
    // Update the breath pacer
    breathPacer->setValue(pacerValue);
}

void ActiveSessionScreen::handleEvent(Event *event){
    switch (event->getType()) {
    case Back: case Menu: case Select: // Confirm ending the session
        childIsSummary = false;
        confirmChild = new ConfirmationScreen(facilities, "End the session?");
        startChild(confirmChild);
        break;
    case Time:  // Tick event recieved
        handleTimeAdvancing();
        break;
    case Power: // Respond to device turning off: save session automatically
        // Device powering off, save session and turn off LEDs
        setLEDs(NoCoherence);
        facilities->getHistory()->addSession(generateSession());
        break;
    default: break;
    }
}

// Handle one tick passing as a whole
void ActiveSessionScreen::handleTimeAdvancing(){
    // Freeze time if no pulse is detected. Resume if pulse returns
    if(!facilities->hasPulse()) return;

    // Track how much total time has passed
    lengthMilliseconds += MILLISECONDS_PER_TICK;
    lengthTicks++;
    --ticksTillLengthUpdate;
    if(ticksTillLengthUpdate <= 0){
        ticksTillLengthUpdate = TICKS_PER_LENGTH_UPDATE;
        lengthValueLabel->setText(Session::getStringForTimeSeconds(lengthMilliseconds/1000));
    }
    // Update the breath pacer if enough ticks have passed
    --ticksTillPacerUpdate;
    if(ticksTillPacerUpdate <= 0){
        ticksTillPacerUpdate = TICKS_PER_PACER_UPDATE;
        updateBreathPacer();
    }
    // Add a data point to the graph if enough ticks have passed
    --ticksTillDataPoint;
    if(ticksTillDataPoint <= 0){
        ticksTillDataPoint = TICKS_PER_POINT_ADDED;
        addDataPoint();
    }
    // 5 second interval ellapsed, recalculate avg. coherence and achievement
    --ticksTillAchievementUpdate;
    if(ticksTillAchievementUpdate <= 0){
        ticksTillAchievementUpdate = TICKS_PER_ACHIEVEMENT_UPDATE;
        if(latestCoherence.size() > 0){
            // Calculate avg. coherence over last 64 sec
            double avgCoherence = 0;
            for(double coherenceVal : latestCoherence){
                avgCoherence += coherenceVal;
            }
            avgCoherence /= latestCoherence.size();
            // Add to achievement
            achievement += avgCoherence;
            // Update appearence of UI
            QString tempStr;
            tempStr.sprintf("%.2f", avgCoherence);
            coherenceValueLabel->setText(tempStr);
            tempStr.sprintf("%.2f", achievement);
            achievementValueLabel->setText(tempStr);

            // Calculate coherence level
            CoherenceLevel curLevel = LowCoherence;
            if(avgCoherence >= facilities->getMediumCoherenceThreshold()) curLevel = MediumCoherence;
            if(avgCoherence >= facilities->getHighCoherenceThreshold()) curLevel = HighCoherence;
            lowCoherencePeriods += curLevel==LowCoherence ? 1:0;
            mediumCoherencePeriods += curLevel==MediumCoherence ? 1:0;
            highCoherencePeriods += curLevel==HighCoherence ? 1:0;
            numCoherencePeriods++;
            // Update LEDs
            setLEDs(curLevel);
            // Beep if the coherence changed
            if(curLevel != prevCoherence && prevCoherence != NoCoherence){
                facilities->startBeep();
            }
            prevCoherence = curLevel;
        }else{
            coherenceValueLabel->setText(QString("N/A"));
            achievementValueLabel->setText(QString("%1").arg(achievement));
        }
    }
}

// Light up appropriate LED for coherence level (None -> all Off)
void ActiveSessionScreen::setLEDs(CoherenceLevel level){
    facilities->getStaticUI()->redLED->setStyleSheet("background-color:#400");
    facilities->getStaticUI()->blueLED->setStyleSheet("background-color:#004");
    facilities->getStaticUI()->greenLED->setStyleSheet("background-color:#040");
    if(level == LowCoherence){
        facilities->getStaticUI()->redLED->setStyleSheet("background-color:#F00");
    }else if(level == MediumCoherence){
        facilities->getStaticUI()->blueLED->setStyleSheet("background-color:#00F");
    }else if(level == HighCoherence){
        facilities->getStaticUI()->greenLED->setStyleSheet("background-color:#0F0");
    }
}

void ActiveSessionScreen::onChildFinished(){
    if(childIsSummary){ // Summary screen just finished, time to return to main menu
        delete summaryChild;
        finished = true;
    }else{ // Confirmation screen just finished
        if(confirmChild->getSelection()){ // "Yes" chosen
            // Turn off LEDs since session ended
            setLEDs(NoCoherence);
            // Save the session
            Session newSession = generateSession();
            facilities->getHistory()->addSession(newSession);
            // Launch a summary child
            childIsSummary = true;
            summaryChild = new SummaryScreen(facilities, &newSession);
            startChild(summaryChild);
        }
        delete confirmChild;
    }
}

// Wrap up the working variables in their current state into a session object to save
Session ActiveSessionScreen::generateSession(){
    double avgCoherence = -1;
    if(lengthTicks != 0) avgCoherence = sumOfAllCoherence / (double)lengthTicks;
    double lowPercent = -1;
    double mediumPercent = -1;
    double highPercent = -1;
    if(numCoherencePeriods != 0){
        lowPercent = ((double)lowCoherencePeriods)/(double)numCoherencePeriods;
        mediumPercent = ((double)mediumCoherencePeriods)/(double)numCoherencePeriods;
        highPercent = ((double)highCoherencePeriods)/(double)numCoherencePeriods;
    }

    return Session(
                facilities->getChallengeLevel(),    // Challenge level
                lengthMilliseconds,                 // Length of session in ms
                avgCoherence,                       // Average coherence across session
                achievement,                        // Achievement score
                lowPercent,                         // % time in low coherence
                mediumPercent,                      // % time in medium coherence
                highPercent                         // % time in high coherence
    );  // Date of session will be set to current by default
}
