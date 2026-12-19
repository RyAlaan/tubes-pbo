#pragma once
#include <string>
#include <vector>

#include "BatteryModule.h"
#include "GridMap.h"
#include "PathPlanning.h"
#include "SensorLiDAR.h"
#include "UltrasonicSensor.h"

// Adapter tipis antara kelas OOP C++ dan UI web.
//
// Kelas ini tidak mengubah logika inti; ia hanya merakit GridMap,
// PathPlanning, BatteryModule, dan sensor, menjalankan navigasi sederhana,
// lalu merekam snapshot tiap perubahan keadaan ke JSON agar bisa
// dianimasikan oleh canvas di browser.
class SimulasiWeb {
private:
    static constexpr float BIAYA_LANGKAH = 2.0f;
    static constexpr float BIAYA_PUTAR = 0.5f;

    GridMap peta_;
    PathPlanning perencana_;
    BatteryModule baterai_;
    SensorLiDAR lidar_;
    UltrasonicSensor ultra_;

    Coordinate posisi_;
    int arahX_;
    int arahY_;
    std::vector<Coordinate> jalur_;
    std::vector<Coordinate> jejak_;
    bool peringatanLow_;
    std::vector<std::string> frame_;

    void putarKe(const Coordinate &next);
    bool pindaiLingkungan();
    void catatFrame();
    std::string snapshot() const;

public:
    SimulasiWeb(int lebar, int tinggi, float baterai);
    ~SimulasiWeb() = default;

    bool setTujuan(int x, int y);
    bool tambahRintangan(int x, int y);
    bool tambahRintanganTersembunyi(int x, int y);

    // Mengembalikan JSON: {"ok":bool,"frames":[...]}
    std::string jalankan();
};
