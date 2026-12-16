#ifndef COORDINATE_H
#define COORDINATE_H

class Coordinate {
public:
  int x;
  int y;
  bool operator==(const Coordinate &o) const { return x == o.x && y == o.y; }
  bool operator!=(const Coordinate &o) const { return !(*this == o); }
};

#endif
