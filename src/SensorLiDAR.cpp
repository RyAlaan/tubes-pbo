#include "SensorLiDAR.h"

SensorLiDAR::SensorLiDAR(double distance, double treshold,
                         double angularResolution)
    : Sensor("LiDAR", distance, treshold),
      angularResolution(angularResolution),
      totalScan(0) {}

SensorLiDAR::~SensorLiDAR() {}

void SensorLiDAR::update(const GridMap &map, int x, int y, int dx, int dy) {
    deteksi.clear();
    if (dx == 0 && dy == 0) {
        lastDistance = maximumReach;
        ++totalScan;
        return;
    }

    // 8 arah relatif terhadap arah hadap robot (dx, dy):
    // depan, depan-kanan, kanan, belakang-kanan, belakang,
    // belakang-kiri, kiri, depan-kiri.
    const int arah[8][2] = {
        {dx, dy},
        {dx - dy, dx + dy},
        {-dy, dx},
        {-dx - dy, dx - dy},
        {-dx, -dy},
        {-dx + dy, -dy - dx},
        {dy, -dx},
        {dx + dy, dy - dx},
    };

    // Hanya periksa satu sel tetangga di tiap arah (radius 1).
    // Dengan demikian maksimal satu blok terdeteksi per sisi robot,
    // baik horizontal, vertikal, maupun diagonal.
    lastDistance = map.isFilled(x + dx, y + dy) ? RADIUS_BLOK : maximumReach;

    for (const auto &a : arah) {
        int nx = x + a[0] * RADIUS_BLOK;
        int ny = y + a[1] * RADIUS_BLOK;
        if (map.isFilled(nx, ny)) {
            deteksi.push_back({nx, ny, RADIUS_BLOK});
        }
    }

    ++totalScan;
}

double SensorLiDAR::distanceDetector() const {
    return static_cast<double>(lastDistance);
}

double SensorLiDAR::distanceDetecor() const { return distanceDetector(); }

// LiDAR menganggap ada rintangan bila minimal satu arah mendeteksi blok.
bool SensorLiDAR::obstacleStatus() const { return !deteksi.empty(); }
