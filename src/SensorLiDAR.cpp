#include "SensorLiDAR.h"

SensorLiDAR::SensorLiDAR(double distance, double treshold,
                         double angularResolution)
    : Sensor("LiDAR", distance, treshold),
      angularResolution(angularResolution),
      totalScan(0) {}

SensorLiDAR::~SensorLiDAR() {}

void SensorLiDAR::update(const GridMap &map, int x, int y, int dx, int dy) {
    Sensor::update(map, x, y, dx, dy);
    ++totalScan;
}

double SensorLiDAR::distanceDetector() const {
    return static_cast<double>(lastDistance);
}

double SensorLiDAR::distanceDetecor() const { return distanceDetector(); }

// LiDAR mengabaikan pembacaan maksimum (tidak ada pantulan) sebagai rintangan.
bool SensorLiDAR::obstacleStatus() const {
    return lastDistance < maximumReach && lastDistance <= treshold;
}
