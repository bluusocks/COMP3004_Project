#include "valuechangerui.h"

ValueChangerUI::ValueChangerUI(const QString& name, int initVal, int minVal, int maxVal, QWidget* parent):
    QWidget(parent), curValue(initVal), minValue(minVal), maxValue(maxVal), highlighted(false)
{
    // Create UI subcomponents
    mainLayout = new QGridLayout(this);
    nameLabel = new QLabel(name);
    mainLayout->addWidget(nameLabel,0,0,1,NAME_COLUMN_WEIGHT);
    decLabel = new QLabel();
    decLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(decLabel,0,NAME_COLUMN_WEIGHT,1,1);
    valueLabel = new QLabel();
    valueLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(valueLabel,0,NAME_COLUMN_WEIGHT+1,1,2);
    incLabel = new QLabel();
    incLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(incLabel,0,NAME_COLUMN_WEIGHT+3,1,1);

    // Set initial appearence of subcomponents
    showValue();
}

// Set value; bring it inside min/max bounds
void ValueChangerUI::setValue(int val){
    curValue = val;
    if(curValue > maxValue) curValue = maxValue;
    if(curValue < minValue) curValue = minValue;
    showValue();
}

// Increase value by 1; keep it inside min/max bounds
void ValueChangerUI::increment(){ setValue(curValue+1); }

// Decrease value by 1; keep it inside min/max bounds
void ValueChangerUI::decrement(){ setValue(curValue-1); }

// Get the stored value
int ValueChangerUI::getValue(){ return curValue; }

// Highlight the widget; changes background and shows arrows
void ValueChangerUI::highlight(){
    highlighted = true;
    showValue();
}
// Unhighlight the widget
void ValueChangerUI::unhighlight(){
    highlighted = false;
    showValue();
}

// Helper: Update the displayed value and arrows
void ValueChangerUI::showValue(){
    valueLabel->setText(QString("%1").arg(curValue)); // Show value
    // Show or hide yellow highlight
    if(highlighted){
        this->setStyleSheet("background-color:yellow");
    }else{
        this->setStyleSheet("");
    }
    // Show each arrow if highlighted and min/max appropriate
    if(highlighted && curValue > minValue){
        decLabel->setText("<");
    }else{
        decLabel->setText("");
    }
    if(highlighted && curValue < maxValue){
        incLabel->setText(">");
    }else{
        incLabel->setText("");
    }
}
