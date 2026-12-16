#include "UltrasonicSensor.h"

UltrasonicSensor::UltrasonicSensor(double distance, double treshold, double pov)
    : Sensor("Ultrasonic", distance, treshold), pov(pov) {}

UltrasonicSensor::~UltrasonicSensor() {}

double UltrasonicSensor::distanceDetecor() const {
    return static_cast<double>(lastDistance);
}

double UltrasonicSensor::distanceDetector() const { return distanceDetecor(); }

bool UltrasonicSensor::obstacleStatus() const {
    return lastDistance <= treshold;
}
