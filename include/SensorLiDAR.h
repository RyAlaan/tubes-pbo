#ifndef SENSOR_LIDAR_H
#define SENSOR_LIDAR_H

#include "GridMap.h"
#include "Sensor.h"
#include <string>

using namespace std;

// Memindai satu blok tetangga di 8 arah sekeliling robot: depan, belakang,
// kanan, kiri, serta keempat arah diagonal.
class SensorLiDAR : public Sensor {
private:
  double angularResolution; // derajat
  int totalScan;
  static constexpr int RADIUS_BLOK = 1; // hanya blok di sisi robot

public:
  SensorLiDAR(double distance = 8.0, double treshold = 3.0,
              double angularResolution = 0.25);
  ~SensorLiDAR() override;

  void update(const GridMap &map, int x, int y, int dx, int dy) override;
  double distanceDetecor() const override;
  double distanceDetector() const override;
  bool obstacleStatus() const override;
  int getTotalScan() const { return totalScan; }
  double getAngularResolution() const { return angularResolution; }
};

#endif
