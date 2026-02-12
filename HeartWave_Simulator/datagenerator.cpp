#include "datagenerator.h"

DataGenerator::DataGenerator(Facilities *facilities):
    facilities(facilities)
{}

double DataGenerator::coFunc(double t){
    // Coherent heart rate: 80 bpm mean with 20 bpm amplitude, period is breathing rate in settings
   return 80 + 20*sin((2*M_PI*t) / facilities->getBreathRate());
}

double DataGenerator::inCoFunc(){
    // Incoherent heart rate: 90 mean with +/-10 deviation uniformly at random
    return 80 + rand()%20;
}

double DataGenerator::generate(double t, double coherency){
    // Calculate interpolation coefficient (it grows faster at first so it matches challenge levels more)
    coherency = coherency * 0.0625;
    double interpolationCoeff = 1 - (1-coherency)*(1-coherency)*(1-coherency);
    // Interpolate between coherent and incoherent function of time
    return interpolationCoeff * coFunc(t) + (1-interpolationCoeff) * inCoFunc();
}
