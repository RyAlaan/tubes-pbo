#ifndef BATTERY_MODULE_H
#define BATTERY_MODULE_H

class BatteryModule {
private:
  float batteryPercentage;

public:
  static constexpr float LOW_TRESHOLD = 20.0f;
  static constexpr float CUTOFF_TRESHOLD = 10.0f;

  explicit BatteryModule(float percentage = 100);
  ~BatteryModule();

  void decreasePower(float value);
  float getPercentage() const { return batteryPercentage; }
  bool isLowBattery() const { return batteryPercentage <= LOW_TRESHOLD; }
  bool isCutOff() const { return batteryPercentage <= CUTOFF_TRESHOLD; }
};

#endif
