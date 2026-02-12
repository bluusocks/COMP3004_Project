#ifndef VALUECHANGERUI_H
#define VALUECHANGERUI_H

#include <QWidget>
#include <QGridLayout>
#include <QLabel>

// A widget which displays an editable value
// in the form     NAME  < VALUE >
// The little arrows appear / disappear to indicate
// whether min/max values have been reached
// This Widget is used by SettingsMenu

/*
 * Custom UI component for changing values in SettingsMenu.
 * Displays value in the form    NAME  < VALUE >
 * The little arrows appear / disappear to indicate whether min/max values have been reached.
 */

class ValueChangerUI: public QWidget
{
public:
    static const int NAME_COLUMN_WEIGHT = 8; // Amount of space given to the name

    ValueChangerUI(const QString& name, int initVal, int minVal, int maxVal, QWidget* parent = nullptr);

    void setValue(int val); // Set value; bring it inside min/max bounds
    void increment();       // Increase value by 1; keep it inside min/max bounds
    void decrement();       // Decrease value by 1; keep it inside min/max bounds
    int getValue();         // Get the stored value
    void highlight();       // Highlight the widget; changes background and shows arrows
    void unhighlight();     // Unhighlight the widget
private:
    // Working variables
    int curValue;
    int minValue;
    int maxValue;
    bool highlighted;

    // Subcomponents
    QGridLayout* mainLayout;
    QLabel* nameLabel;
    QLabel* valueLabel;
    QLabel* incLabel;
    QLabel* decLabel;

    void showValue();   // Helper: Update the displayed value and arrows
};

#endif // VALUECHANGERUI_H
