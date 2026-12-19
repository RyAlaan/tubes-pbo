#ifndef ULTRASONIC_SENSOR_H
#define ULTRASONIC_SENSOR_H

#include "Sensor.h"

class UltrasonicSensor : public Sensor {
private:
  double pov; // derajat
  static constexpr int JUMLAH_BLOK_DEPAN = 2;

public:
  UltrasonicSensor(double distance = 4.0, double treshold = 2.0,
                   double pov = 30.0);
  ~UltrasonicSensor() override;

  void update(const GridMap &map, int x, int y, int dx, int dy) override;
  double distanceDetecor() const override;
  double distanceDetector() const override;
  bool obstacleStatus() const override;
  double getSudutPandang() const { return pov; }
  int getJumlahBlokDepan() const { return JUMLAH_BLOK_DEPAN; }
};

#endif
