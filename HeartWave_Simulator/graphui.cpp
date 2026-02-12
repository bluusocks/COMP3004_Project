#include "graphui.h"

GraphUI::GraphUI(QWidget* parent):
    QWidget(parent),
    leftPadding(0),
    minXIsAuto(true), maxXIsAuto(true), minYIsAuto(true), maxYIsAuto(true),
    fontSize(8),
    xTitle(""), yTitle(""),
    xLabelInterval(-1), xLabelOrigin(0),
    yLabelInterval(-1), yLabelOrigin(0),
    xLabelMargin(15), xTitleMargin(25), yLabelMargin(25), yTitleMargin(25),
    rightMargin(0), topMargin(0)
{
    // Create QGraphicsView with a bunch of parameters to style it up
    this->setContentsMargins(0,0,0,0);
    gView = new QGraphicsView(this);
    gView->setCacheMode(QGraphicsView::CacheNone); // Don't cache, maybe this boosts speed???
    gView->setContentsMargins(0,0,0,0);
    gView->setStyleSheet("border: 0px");
    gView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    gView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    gView->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    scene = new QGraphicsScene();
    gView->setScene(scene);
}

GraphUI::~GraphUI(){
    delete scene;
}

// Setter and clear for Y values that get evenly spaced
void GraphUI::setYValuesEvenlySpaced(std::vector<double> yValues, double startX, double xIncrement){
    spacedYValues = yValues;
    this->startX = startX;
    this->xIncrement = xIncrement;
}
void GraphUI::clearValues(){
    spacedYValues = {};
}

// Add invisible points onto the left
void GraphUI::setLeftPointPadding(int numPoints){
    leftPadding = numPoints;
    if(leftPadding < 0) leftPadding = 0;
}

// Min / max setters
void GraphUI::setMinX(double minX){
    this->minX = minX;
    minXIsAuto = false;
}
void GraphUI::setMaxX(double maxX){
    this->maxX = maxX;
    maxXIsAuto = false;
}
void GraphUI::setMinY(double minY){
    this->minY = minY;
    minYIsAuto = false;
}
void GraphUI::setMaxY(double maxY){
    this->maxY = maxY;
    maxYIsAuto = false;
}

// Min / max auto setters
void GraphUI::setMinXAuto(){ minXIsAuto = true; }
void GraphUI::setMaxXAuto(){ maxXIsAuto = true; }
void GraphUI::setMinYAuto(){ minYIsAuto = true; }
void GraphUI::setMaxYAuto(){ maxYIsAuto = true; }

// Set font size
void GraphUI::setFontSize(int size){ fontSize = size; }

// Set the text titles of each axis
void GraphUI::setXAxisTitle(const QString &title){ xTitle = title; }
void GraphUI::setYAxisTitle(const QString &title){ yTitle = title; }

// Setter and clearers for numerical labels
void GraphUI::setXLabels(double origin, double interval){
    xLabelOrigin = origin;
    xLabelInterval = interval;
}
void GraphUI::setYLabels(double origin, double interval){
    yLabelOrigin = origin;
    yLabelInterval = interval;
}
void GraphUI::clearXLabels(){
    xLabelInterval = -1;
}
void GraphUI::clearYLabels(){
    yLabelInterval = -1;
}

// Allocating margins to text and settings extra margins
void GraphUI::setXLabelMargin(double pixels){ xLabelMargin = pixels; }
void GraphUI::setYLabelMargin(double pixels){ yLabelMargin = pixels; }
void GraphUI::setXTitleMargin(double pixels){ xTitleMargin = pixels; }
void GraphUI::setYTitleMargin(double pixels){ yTitleMargin = pixels; }
void GraphUI::setRightMargin(double pixels){ rightMargin = pixels; }
void GraphUI::setTopMargin(double pixels){ topMargin = pixels; }

// Recalculate size and update on resize event
// Due to odd order of events on startup, this has to be used
void GraphUI::resizeEvent(QResizeEvent* event){
    gView->setMinimumSize(event->size().width(),event->size().height());
    scene->setSceneRect(gView->rect());
    update();
}

void GraphUI::update(){
    scene->clear();

    // Compute min/max Y values if they are set to "auto"
    if(spacedYValues.size() > 0){
        if(maxYIsAuto){
            maxY = spacedYValues[0];
            for(double y : spacedYValues){
                if(y > maxY){
                    maxY = y;
                }
            }
        }
        if(minYIsAuto){
            minY = spacedYValues[0];
            for(double y : spacedYValues){
                if(y < minY){
                    minY = y;
                }
            }
        }
    }
    // Compute min/max X values if they are set to "auto"
    if(maxXIsAuto) maxX = startX + xIncrement * ((double)(spacedYValues.size()+leftPadding));
    if(minXIsAuto) minX = startX;

    // Convenience variables
    double xRange = maxX - minX;
    double yRange = maxY - minY;   // Range from min to max
    double graphX = gView->rect().width();  // Width of whole graph
    double graphY = gView->rect().height(); // Height of whole graph
    QBrush dataBrush(Qt::red); // Red brush to fill in potential circles
    QPen dataPen(dataBrush, 2); // Red pen to draw lines between points
    QFont font;
    font.setPointSize(fontSize);


    double totalBottomMargin = xLabelMargin + xTitleMargin;
    double totalLeftMargin = yLabelMargin + yTitleMargin;
    QRectF textRect;

    // Write Y axis title vertically
    QGraphicsTextItem* yTitleText = scene->addText(yTitle);
    yTitleText->setRotation(-90);
    yTitleText->setFont(font);
    textRect = yTitleText->boundingRect();
    yTitleText->setPos(
                yTitleMargin-textRect.height(),
                (graphY-totalBottomMargin+topMargin+textRect.width())/2);

    // If non-zero Y range can be defined, try to draw Y labels
    if(spacedYValues.size() > 0 || (!minYIsAuto && !maxYIsAuto)){
        if(yLabelInterval > 0){
            // Find a close enough place to start placing labels near
            double startOffset = floor((minY-yLabelOrigin)/yLabelInterval) - 1;
            double startY = yLabelOrigin + startOffset*yLabelInterval;
            // Place labels until you are beyond the range or the label max
            for(double y = startY; y<=maxY; y+=yLabelInterval){
                // Do not place labels below the range or the label min
                if(y >= minY){
                    // Draw the horizontal line
                    double sceneY = topMargin + (graphY-totalBottomMargin-topMargin)*(maxY - y)/yRange;
                    scene->addLine(totalLeftMargin,sceneY,graphX-rightMargin,sceneY);
                    // Draw and position the label text
                    QGraphicsTextItem* yLabelText = scene->addText(QString("%1").arg(y));
                    textRect = yLabelText->boundingRect();
                    yLabelText->setFont(font);
                    yLabelText->setPos(
                                totalLeftMargin-textRect.width(),
                                sceneY-textRect.height()/2);
                }
            }
        }
    }

    // Write X axis title vertically
    QGraphicsTextItem* xTitleText = scene->addText(xTitle);
    textRect = xTitleText->boundingRect();
    xTitleText->setFont(font);
    xTitleText->setPos(
                (graphX+totalLeftMargin-rightMargin-textRect.width())/2,
                graphY-xTitleMargin);

    // If non-zero X range can be defined, try to draw X labels
    if(spacedYValues.size() > 0 || (!minXIsAuto && !maxXIsAuto)){
        if(xLabelInterval > 0){
            // Find a close enough place to start placing labels near
            double startOffset = floor((minX-xLabelOrigin)/xLabelInterval) - 1;
            double startX = xLabelOrigin + startOffset*xLabelInterval;
            // Place labels until you are beyond the range or the label max
            for(double x = startX; x<=maxX; x+=xLabelInterval){
                // Do not place labels below the range or the label min
                if(x >= minX){
                    // Draw the horizontal line
                    double sceneX = totalLeftMargin + (graphX-totalLeftMargin-rightMargin)*(x-minX)/xRange;
                    scene->addLine(sceneX,topMargin,sceneX,graphY-totalBottomMargin);
                    // Draw and position the label text
                    QGraphicsTextItem* xLabelText = scene->addText(QString("%1").arg(x));
                    textRect = xLabelText->boundingRect();
                    xLabelText->setFont(font);
                    xLabelText->setPos(
                                sceneX-textRect.width()/2,
                                graphY-totalBottomMargin);
                }
            }
        }
    }

    // Handle range=0 case
    if(yRange == 0.0){
        if(spacedYValues.size() >= 2){
            // 2+ points -> draw horizontal line
            scene->addLine(yLabelMargin,graphY/2,graphX,graphY/2, dataPen);
        }else if(spacedYValues.size() == 1){
            // 1 Point -> draw that point as a small circle on the right
            double circleY = graphY/2;
            double circleX = graphX - rightMargin;
            QGraphicsEllipseItem* circle = new QGraphicsEllipseItem(circleX-2,circleY-2,4,4);
            circle->setPen(dataPen);
            circle->setBrush(dataBrush);
            scene->addItem(circle);
        }
        return;
    }

    // Range > 0 case
    if(spacedYValues.size() >= 2){
        // 2+ points -> Draw lines connecting points
        for(unsigned long long i=0; i<spacedYValues.size()-1; ++i){
            double curSceneX = totalLeftMargin + (graphX-totalLeftMargin-rightMargin)*(double)(i+leftPadding) / (double)(spacedYValues.size()-1+leftPadding);
            double curSceneY = topMargin + (graphY-totalBottomMargin-topMargin)*(maxY - (double)spacedYValues[i])/yRange;
            double nextSceneX = totalLeftMargin + (graphX-totalLeftMargin-rightMargin)*(double)(i+leftPadding+1) / (double)(spacedYValues.size()-1+leftPadding);
            double nextSceneY = topMargin + (graphY-totalBottomMargin-topMargin)*(maxY - (double)spacedYValues[i+1])/yRange;

            scene->addLine(curSceneX, curSceneY, nextSceneX, nextSceneY, dataPen);
        }
    }else if(spacedYValues.size() == 1){
        // 1 Point -> Draw it as a circle
        double circleY = topMargin + (graphY-totalBottomMargin-topMargin)*(maxY - (double)spacedYValues[0])/yRange;
        double circleX = graphX - rightMargin;
        QGraphicsEllipseItem* circle = new QGraphicsEllipseItem(circleX-2,circleY-2,4,4);
        circle->setPen(dataPen);
        circle->setBrush(dataBrush);
        scene->addItem(circle);
    }
}
