#ifndef GRAPHUI_H
#define GRAPHUI_H

#include <math.h>
#include <QWidget>
#include <QGraphicsView>
#include <QResizeEvent>
#include <QGraphicsScene>
#include <QBrush>
#include <QPen>
#include <QGraphicsTextItem>
#include <QRectF>
#include <QGraphicsEllipseItem>

/*
 * Custom UI component for displaying a heart rate graph.
 * Made using QGraphicsView and QGraphicsScene.
 * Graph must be updated manually for the most part (it does update automatically on resize event)
 * Currently only supports evenly spaced points on X axis
 * Supports "Titles" (textual names) and "Labels" (numerical marks) on both axes
 * Has various functionality for adjusting the X/Y ranges and how labels are placed
 * Has additional right/top margins for aesthetics only
 * The performance is okay but it is not always enough for "real time"
 */

class GraphUI: public QWidget
{
public:
    GraphUI(QWidget* parent = nullptr);
    ~GraphUI();

    void update(); // Most important function: redraws the graph with current parameters
                   // This must be done manually to change the graph
                   // Does trigger automatically on resize event though

    // Functions for setting the data that the graph shows
    void setYValuesEvenlySpaced(std::vector<double> yValues, double startX, double xIncrement);
    void clearValues();

    // Set number of "invisible" points on the left; default is 0, cannot be negative
    void setLeftPointPadding(int numPoints);

    // Set graph's window of interest (X and Y ranges)
    void setMinX(double minX); // Explicitly set the left edge
    void setMaxX(double maxX); // Explicitly set the right edge
    void setMinY(double minY); // Explicitly set the bottom edge
    void setMaxY(double maxY); // Explicitly set the top edge
    void setMinXAuto(); // Use the leftmost X value as the left edge
    void setMaxXAuto(); // Use the rightmost X value as the right edge
    void setMinYAuto(); // Use the lowest X value as the bottom edge
    void setMaxYAuto(); // Use the highest X value as the top edge

    // Set the size of the font used for labels and titles
    void setFontSize(int size);

    // Set the text titles of each axis
    void setXAxisTitle(const QString& title);
    void setYAxisTitle(const QString& title);

    // Show or hide numerical axis labels
    void setXLabels(double origin, double interval); // Labels are placed every <interval> units away from <origin>
    void setYLabels(double origin, double interval);
    void clearXLabels(); // Disable labels
    void clearYLabels();

    // Allocating margins to text and settings extra margins
    void setXLabelMargin(double pixels); // Allocate space for label text on X axis
    void setYLabelMargin(double pixels); // Allocate space for label text on Y axis
    void setXTitleMargin(double pixels); // Allocate space for title text on X axis
    void setYTitleMargin(double pixels); // Allocate space for title text on Y axis
    void setRightMargin(double pixels);  // Set empty space on the graph's right
    void setTopMargin(double pixels);    // Set empty space on top of the graph

    // Size change handler, must be used due to a technicality
    void resizeEvent(QResizeEvent *event) override;
private:
    // UI components
    QGraphicsView* gView;
    QGraphicsScene* scene;

    // Working variables: self-explanatory given the function descriptions above
    std::vector<double> spacedYValues;
    double startX;
    double xIncrement;

    int leftPadding;

    // Extremes of the graph's window of interest
    // and which extremes are set to auto
    double minX;
    double maxX;
    double minY;
    double maxY;
    bool minXIsAuto;
    bool maxXIsAuto;
    bool minYIsAuto;
    bool maxYIsAuto;

    // Font size
    int fontSize;

    // Text titles for the two axes
    QString xTitle;
    QString yTitle;

    // Parameters for numerical labels on the two axes
    double xLabelInterval;
    double xLabelOrigin;
    double yLabelInterval;
    double yLabelOrigin;

    // Margins for labels and titles, as well as for aesthetics
    double xLabelMargin;
    double xTitleMargin;
    double yLabelMargin;
    double yTitleMargin;
    double rightMargin;
    double topMargin;
};

#endif // GRAPHUI_H
