#ifndef DATAGENERATOR_H
#define DATAGENERATOR_H

#include <math.h>
#include "facilities.h"

/*
 * Calculating coherence from heart rate data is avoided by doing the inverse.
 * This class produces heart rate data for a given coherence, as dictated by a slider.
 * "generate" function takes time and coherence.
 * It converts coherence to an interpolation coefficient and interpolates between
 * a "coherent" and an "incoherent" function of time.
 */

class DataGenerator
{
private:
    Facilities *facilities;
    double coFunc(double); //coherent function
    double inCoFunc(); //incoherent function
public:
    DataGenerator(Facilities *facilities);
    double generate(double, double); //generates a y value based on a given x value and coherency
};

#endif // DATAGENERATOR_H
