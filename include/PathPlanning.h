#ifndef PATH_PLANNING_H
#define PATH_PLANNING_H

#include "Coordinate.h"
#include "GridMap.h"
#include <vector>

using namespace std;

// Perencana jalur BFS (jalur terpendek 4-arah) pada PetaGrid2D.
// Berelasi ASOSIASI dengan PetaGrid2D (peta hanya dipakai lewat parameter).
class PathPlanning {
public:
  PathPlanning();
  ~PathPlanning();

  // Mengembalikan langkah-langkah dari sel setelah 'awal' sampai 'tujuan'.
  // Kosong jika tidak ada jalur (atau awal == tujuan).
  vector<Coordinate> rencanakan(const GridMap &map, Coordinate start,
                                Coordinate goals) const;
};
#endif
