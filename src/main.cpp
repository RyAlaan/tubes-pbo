#include <iostream>
#include <vector>

#include "BatteryModule.h"
#include "GridMap.h"
#include "PathPlanning.h"
#include "SensorLiDAR.h"
#include "UltrasonicSensor.h"

int main() {
    std::cout << "=== Demo Robot Otonom ===\n\n";

    GridMap peta(10, 10);
    peta.setGoal(9, 9);
    peta.setBlock(2, 2);
    peta.setBlock(6, 0);
    peta.setBlock(7, 0);
    peta.setBlock(9, 5);

    std::cout << "\nPeta awal (T = tujuan, # = rintangan):\n";
    peta.generate({0, 0}, {});

    PathPlanning perencana;
    Coordinate awal{0, 0};
    Coordinate tujuan = peta.getTujuan();
    std::vector<Coordinate> jalur = perencana.rencanakan(peta, awal, tujuan);

    std::cout << "\nJalur BFS dari (" << awal.x << "," << awal.y << ") ke ("
              << tujuan.x << "," << tujuan.y << "): " << jalur.size()
              << " langkah\n";
    for (const Coordinate &c : jalur)
        std::cout << "  (" << c.x << "," << c.y << ")\n";

    std::cout << "\nPeta dengan jalur (R = robot, * = jalur):\n";
    peta.generate(awal, jalur);

    SensorLiDAR lidar;
    UltrasonicSensor ultrasonik;
    lidar.update(peta, 5, 0, 1, 0);
    ultrasonik.update(peta, 5, 0, 1, 0);
    std::cout << "\nSensor menghadap rintangan di (6,0):\n";
    std::cout << "  LiDAR      jarak=" << lidar.distanceDetector()
              << " sel  rintangan="
              << (lidar.obstacleStatus() ? "YA" : "tidak")
              << "  totalScan=" << lidar.getTotalScan() << '\n';
    std::cout << "  Ultrasonic jarak=" << ultrasonik.distanceDetecor()
              << " sel  rintangan="
              << (ultrasonik.obstacleStatus() ? "YA" : "tidak") << '\n';

    BatteryModule baterai(25.0f);
    baterai.decreasePower(10.0f);
    std::cout << "\nBaterai: " << baterai.getPercentage()
              << "%  low=" << (baterai.isLowBattery() ? "YA" : "tidak")
              << "  cutoff=" << (baterai.isCutOff() ? "YA" : "tidak") << '\n';
    baterai.decreasePower(10.0f);
    std::cout << "Baterai: " << baterai.getPercentage()
              << "%  low=" << (baterai.isLowBattery() ? "YA" : "tidak")
              << "  cutoff=" << (baterai.isCutOff() ? "YA" : "tidak") << '\n';

    std::cout << "\nSelesai.\n";
    return 0;
}
