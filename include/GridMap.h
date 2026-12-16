#ifndef PETA_GRID_H
#define PETA_GRID_H

#include "Coordinate.h"
#include <vector>

using namespace std;

class GridMap {
private:
  int rows;
  int cols;
  vector<vector<int>> realGrid, knownGrid;
  Coordinate goal;

public:
  GridMap(int rows, int cols);
  ~GridMap();

  bool isInGrid(int x, int y) const; // validator
  bool isFilled(int x, int y) const;
  bool setBlock(int x, int y);
  bool setHiddenBlock(int x, int y);
  bool isClearArea(int x, int y) const;

  // setter
  bool setGoal(int x, int y);
  // getter
  Coordinate getTujuan() const;
  int getRows() const;
  int getCols() const;
  const vector<vector<int>> &getKnownGrid() const { return knownGrid; }
  const vector<vector<int>> &getRealGrid() const { return realGrid; }

  void generate(const Coordinate &robot, const vector<Coordinate> &jejak);
};

#endif
