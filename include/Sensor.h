#ifndef SENSOR_H
#define SENSOR_H

#include "GridMap.h"
#include <string>

class Sensor {
protected:
  string id;
  int maximumReach;
  int treshold;
  int lastDistance;

  double pindaiGaris(const GridMap &map, int x, int y, int dx, int dy) const;

public:
  Sensor(string id, double reach, double treshold);
  virtual ~Sensor();

  virtual void update(const GridMap &map, int x, int y, int dx, int dy);
  virtual double distanceDetecor() const = 0;
  virtual double distanceDetector() const = 0;
  virtual bool obstacleStatus() const = 0;
  const string &getId() const { return id; }
};

#endif
