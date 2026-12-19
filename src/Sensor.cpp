#include "Sensor.h"
#include <iostream>
#include <stdexcept>
#include <utility>

Sensor::Sensor(string id, double reach, double treshold)
    : id(std::move(id)),
      maximumReach(static_cast<int>(reach)),
      treshold(static_cast<int>(treshold)),
      lastDistance(static_cast<int>(reach)) {
    if (reach <= 0 || treshold <= 0)
        throw std::invalid_argument("Jangkauan dan ambang sensor harus positif");
    std::cout << "  [+] Sensor " << this->id << " dibuat\n";
}

Sensor::~Sensor() {
    std::cout << "  [-] Sensor " << id << " dihancurkan\n";
}

double Sensor::pindaiGaris(const GridMap &map, int x, int y, int dx,
                           int dy) const {
    for (int k = 1; k <= maximumReach; ++k) {
        if (map.isFilled(x + dx * k, y + dy * k))
            return static_cast<double>(k);
    }
    return static_cast<double>(maximumReach);
}

void Sensor::update(const GridMap &map, int x, int y, int dx, int dy) {
    deteksi.clear();
    lastDistance = static_cast<int>(pindaiGaris(map, x, y, dx, dy));
    if (lastDistance < maximumReach && lastDistance <= treshold) {
        deteksi.push_back(
            {x + dx * lastDistance, y + dy * lastDistance, lastDistance});
    }
}
