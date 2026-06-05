#ifndef RISK_LOGIC_H
#define RISK_LOGIC_H

#include <stddef.h>

struct RainSensorSample {
  int rainRaw;
  float rainPercent;
  bool rainDetected;
  bool sensorOk;
};

struct RiskThresholds {
  float attentionRainPercent;
  float alertRainPercent;
  float criticalRainPercent;

  RiskThresholds()
      : attentionRainPercent(20.0f),
        alertRainPercent(50.0f),
        criticalRainPercent(80.0f) {}

  RiskThresholds(float attentionRain, float alertRain, float criticalRain)
      : attentionRainPercent(attentionRain),
        alertRainPercent(alertRain),
        criticalRainPercent(criticalRain) {}
};

struct RiskResult {
  int riskLevel;
  bool stormAlert;
  size_t triggerIndex;
  RainSensorSample triggerSample;
};

inline int riskForSample(const RainSensorSample& sample, const RiskThresholds& thresholds) {
  if (sample.sensorOk == false) {
    return 0;
  }

  if (sample.rainPercent >= thresholds.criticalRainPercent) {
    return 3;
  }

  if (sample.rainPercent >= thresholds.alertRainPercent) {
    return 2;
  }

  if (sample.rainDetected || sample.rainPercent >= thresholds.attentionRainPercent) {
    return 1;
  }

  return 0;
}

inline RiskResult calculateStormRisk(const RainSensorSample* samples,
                                     size_t count,
                                     const RiskThresholds& thresholds,
                                     bool previousAlertActive) {
  RiskResult result;
  result.riskLevel = 0;
  result.stormAlert = false;
  result.triggerIndex = 0;
  result.triggerSample = RainSensorSample{0, 0.0f, false, false};

  for (size_t index = 0; index < count; ++index) {
    const int sampleRisk = riskForSample(samples[index], thresholds);
    if (sampleRisk > result.riskLevel) {
      result.riskLevel = sampleRisk;
      result.triggerIndex = index;
      result.triggerSample = samples[index];
    }
  }

  result.stormAlert = result.riskLevel >= 2 || (previousAlertActive && result.riskLevel > 0);
  return result;
}

#endif
