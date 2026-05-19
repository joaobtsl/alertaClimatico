#ifndef RISK_LOGIC_H
#define RISK_LOGIC_H

#include <stddef.h>

struct ForecastSample {
  int weatherCode;
  float precipitationMm;
  int precipitationProbability;
  float windGustKmh;
};

struct RiskThresholds {
  float moderateRainMm;
  float heavyRainMm;
  int highPrecipitationProbability;
  float strongWindGustKmh;
  float criticalWindGustKmh;

  RiskThresholds()
      : moderateRainMm(2.5f),
        heavyRainMm(7.5f),
        highPrecipitationProbability(75),
        strongWindGustKmh(50.0f),
        criticalWindGustKmh(70.0f) {}

  RiskThresholds(float moderateRain,
                 float heavyRain,
                 int highProbability,
                 float strongGust,
                 float criticalGust)
      : moderateRainMm(moderateRain),
        heavyRainMm(heavyRain),
        highPrecipitationProbability(highProbability),
        strongWindGustKmh(strongGust),
        criticalWindGustKmh(criticalGust) {}
};

struct RiskResult {
  int riskLevel;
  bool stormAlert;
  size_t triggerIndex;
  ForecastSample triggerSample;
};

inline bool isThunderstormCode(int code) {
  return code == 95 || code == 96 || code == 99;
}

inline bool isCriticalThunderstormCode(int code) {
  return code == 96 || code == 99;
}

inline bool isRainCode(int code) {
  return (code >= 51 && code <= 67) || (code >= 80 && code <= 82);
}

inline int riskForSample(const ForecastSample& sample, const RiskThresholds& thresholds) {
  if (isCriticalThunderstormCode(sample.weatherCode) ||
      sample.windGustKmh >= thresholds.criticalWindGustKmh ||
      (isThunderstormCode(sample.weatherCode) && sample.precipitationMm >= thresholds.heavyRainMm)) {
    return 3;
  }

  if (isThunderstormCode(sample.weatherCode) ||
      sample.precipitationMm >= thresholds.heavyRainMm ||
      sample.windGustKmh >= thresholds.strongWindGustKmh ||
      (sample.precipitationProbability >= thresholds.highPrecipitationProbability &&
       sample.precipitationMm >= thresholds.moderateRainMm)) {
    return 2;
  }

  if ((isRainCode(sample.weatherCode) && sample.precipitationMm > 0.0f) ||
      sample.precipitationMm >= thresholds.moderateRainMm ||
      sample.precipitationProbability >= 60 ||
      sample.windGustKmh >= 35.0f) {
    return 1;
  }

  return 0;
}

inline RiskResult calculateStormRisk(const ForecastSample* samples,
                                     size_t count,
                                     const RiskThresholds& thresholds,
                                     bool previousAlertActive) {
  RiskResult result;
  result.riskLevel = 0;
  result.stormAlert = false;
  result.triggerIndex = 0;
  result.triggerSample = ForecastSample{0, 0.0f, 0, 0.0f};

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
