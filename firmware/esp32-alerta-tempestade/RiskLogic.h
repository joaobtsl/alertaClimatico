#ifndef RISK_LOGIC_H
#define RISK_LOGIC_H

#include <stddef.h>

struct LightSensorSample {
  int lightRaw;
  float lightPercent;
  float darknessPercent;
  bool darknessDetected;
  bool sensorOk;
};

struct RiskThresholds {
  float attentionDarknessPercent;
  float alertDarknessPercent;
  float criticalDarknessPercent;

  RiskThresholds()
      : attentionDarknessPercent(35.0f),
        alertDarknessPercent(60.0f),
        criticalDarknessPercent(80.0f) {}

  RiskThresholds(float attentionDarkness, float alertDarkness, float criticalDarkness)
      : attentionDarknessPercent(attentionDarkness),
        alertDarknessPercent(alertDarkness),
        criticalDarknessPercent(criticalDarkness) {}
};

struct RiskResult {
  int riskLevel;
  bool stormAlert;
  size_t triggerIndex;
  LightSensorSample triggerSample;
};

inline int riskForSample(const LightSensorSample& sample, const RiskThresholds& thresholds) {
  if (sample.sensorOk == false) {
    return 0;
  }

  if (sample.darknessPercent >= thresholds.criticalDarknessPercent) {
    return 3;
  }

  if (sample.darknessPercent >= thresholds.alertDarknessPercent) {
    return 2;
  }

  if (sample.darknessDetected || sample.darknessPercent >= thresholds.attentionDarknessPercent) {
    return 1;
  }

  return 0;
}

inline RiskResult calculateStormRisk(const LightSensorSample* samples,
                                     size_t count,
                                     const RiskThresholds& thresholds,
                                     bool previousAlertActive) {
  RiskResult result;
  result.riskLevel = 0;
  result.stormAlert = false;
  result.triggerIndex = 0;
  result.triggerSample = LightSensorSample{0, 0.0f, 100.0f, true, false};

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
