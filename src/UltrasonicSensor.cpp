#include "UltrasonicSensor.h"

UltrasonicSensor::UltrasonicSensor(double distance, double treshold, double pov)
    : Sensor("Ultrasonic", distance, treshold), pov(pov) {}

UltrasonicSensor::~UltrasonicSensor() {}

void UltrasonicSensor::update(const GridMap &map, int x, int y, int dx, int dy) {
    deteksi.clear();
    int terdekat = maximumReach;

    // Ultrasonik memeriksa dua sel tepat di depan robot.
    for (int k = 1; k <= JUMLAH_BLOK_DEPAN && k <= maximumReach; ++k) {
        int cx = x + dx * k;
        int cy = y + dy * k;
        if (map.isFilled(cx, cy)) {
            deteksi.push_back({cx, cy, k});
            if (k < terdekat) terdekat = k;
        }
    }

    lastDistance = terdekat;
}

double UltrasonicSensor::distanceDetecor() const {
    return static_cast<double>(lastDistance);
}

double UltrasonicSensor::distanceDetector() const { return distanceDetecor(); }

bool UltrasonicSensor::obstacleStatus() const {
    return !deteksi.empty() && lastDistance <= treshold;
}
