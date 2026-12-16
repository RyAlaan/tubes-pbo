#include "BatteryModule.h"
#include <algorithm>
#include <iostream>

BatteryModule::BatteryModule(float percentage)
    : batteryPercentage(std::clamp(percentage, 0.0f, 100.0f)) {
    std::cout << "  [+] BatteryModule dibuat (" << batteryPercentage << "%)\n";
}

BatteryModule::~BatteryModule() {
    std::cout << "  [-] BatteryModule dihancurkan\n";
}

void BatteryModule::decreasePower(float value) {
    if (value <= 0.0f) return;  // invarian: baterai hanya boleh berkurang
    batteryPercentage = std::max(0.0f, batteryPercentage - value);
}
