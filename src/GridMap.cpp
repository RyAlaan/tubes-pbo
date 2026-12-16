#include "GridMap.h"
#include <algorithm>
#include <iostream>
#include <stdexcept>

GridMap::GridMap(int rows, int cols)
    : rows(rows), cols(cols), goal{-1, -1} {
    if (rows <= 0 || cols <= 0)
        throw std::invalid_argument("Dimensi peta harus positif");
    knownGrid.assign(rows, std::vector<int>(cols, 0));
    realGrid = knownGrid;
    std::cout << "  [+] GridMap " << rows << "x" << cols << " dibuat\n";
}

GridMap::~GridMap() {
    std::cout << "  [-] GridMap dihancurkan\n";
}

bool GridMap::isInGrid(int x, int y) const {
    return x >= 0 && x < cols && y >= 0 && y < rows;
}

bool GridMap::isFilled(int x, int y) const {
    // Luar grid dianggap dinding/rintangan fisik.
    if (!isInGrid(x, y)) return true;
    return realGrid[y][x] == 1;
}

bool GridMap::setBlock(int x, int y) {
    if (!isInGrid(x, y)) return false;
    knownGrid[y][x] = 1;
    realGrid[y][x] = 1;
    return true;
}

bool GridMap::setHiddenBlock(int x, int y) {
    if (!isInGrid(x, y)) return false;
    realGrid[y][x] = 1;
    return true;
}

bool GridMap::isClearArea(int x, int y) const {
    return isInGrid(x, y) && knownGrid[y][x] == 0;
}

bool GridMap::setGoal(int x, int y) {
    if (!isInGrid(x, y)) return false;
    goal = {x, y};
    return true;
}

Coordinate GridMap::getTujuan() const { return goal; }

int GridMap::getRows() const { return rows; }

int GridMap::getCols() const { return cols; }

void GridMap::generate(const Coordinate &robot,
                       const vector<Coordinate> &jejak) {
    for (int y = 0; y < rows; ++y) {
        std::cout << "    ";
        for (int x = 0; x < cols; ++x) {
            Coordinate k{x, y};
            char c = '.';
            if (knownGrid[y][x]) {
                c = '#';
            } else if (std::find(jejak.begin(), jejak.end(), k) !=
                       jejak.end()) {
                c = '*';
            }
            if (k == goal) c = 'T';
            if (k == robot) c = 'R';
            std::cout << c << ' ';
        }
        std::cout << '\n';
    }
}
