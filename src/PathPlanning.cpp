#include "PathPlanning.h"
#include <algorithm>
#include <iostream>
#include <queue>

PathPlanning::PathPlanning() {
    std::cout << "  [+] PathPlanning (BFS) dibuat\n";
}

PathPlanning::~PathPlanning() {
    std::cout << "  [-] PathPlanning dihancurkan\n";
}

vector<Coordinate> PathPlanning::rencanakan(const GridMap &map, Coordinate start,
                                            Coordinate goals) const {
    vector<Coordinate> jalur;
    if (!map.isInGrid(start.x, start.y) ||
        !map.isClearArea(goals.x, goals.y) || start == goals)
        return jalur;

    const int W = map.getCols();
    const int H = map.getRows();
    vector<vector<Coordinate>> induk(
        H, vector<Coordinate>(W, Coordinate{-1, -1}));
    vector<vector<bool>> dikunjungi(H, vector<bool>(W, false));
    const int dx[4] = {0, 1, 0, -1};
    const int dy[4] = {-1, 0, 1, 0};

    queue<Coordinate> antrean;
    antrean.push(start);
    dikunjungi[start.y][start.x] = true;
    while (!antrean.empty()) {
        Coordinate c = antrean.front();
        antrean.pop();
        if (c == goals) break;
        for (int i = 0; i < 4; ++i) {
            int nx = c.x + dx[i];
            int ny = c.y + dy[i];
            if (!map.isClearArea(nx, ny) || dikunjungi[ny][nx]) continue;
            dikunjungi[ny][nx] = true;
            induk[ny][nx] = c;
            antrean.push({nx, ny});
        }
    }
    if (!dikunjungi[goals.y][goals.x]) return jalur;

    for (Coordinate c = goals; c != start; c = induk[c.y][c.x])
        jalur.push_back(c);
    std::reverse(jalur.begin(), jalur.end());
    return jalur;
}
