#ifndef ULTRASONIC_SENSOR_H
#define ULTRASONIC_SENSOR_H

#include "Sensor.h"

class UltrasonicSensor : public Sensor {
private:
  double pov; // derajat

public:
  UltrasonicSensor(double distance = 4.0, double treshold = 2.0,
                   double pov = 30.0);
  ~UltrasonicSensor() override;

  double distanceDetecor() const override;
  double distanceDetector() const override;
  bool obstacleStatus() const override;
  double getSudutPandang() const { return pov; }
};

#endif
