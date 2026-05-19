#include <cassert>
#include <iostream>

#include "../firmware/esp32-alerta-tempestade/RiskLogic.h"

void testNormalWeather() {
  ForecastSample samples[] = {{0, 0.0f, 10, 12.0f}};
  RiskResult result = calculateStormRisk(samples, 1, RiskThresholds{}, false);
  assert(result.riskLevel == 0);
  assert(!result.stormAlert);
}

void testModerateRainAttention() {
  ForecastSample samples[] = {{61, 2.8f, 65, 20.0f}};
  RiskResult result = calculateStormRisk(samples, 1, RiskThresholds{}, false);
  assert(result.riskLevel == 1);
  assert(!result.stormAlert);
}

void testThunderstormAlert() {
  ForecastSample samples[] = {{95, 1.0f, 60, 30.0f}};
  RiskResult result = calculateStormRisk(samples, 1, RiskThresholds{}, false);
  assert(result.riskLevel == 2);
  assert(result.stormAlert);
}

void testCriticalWindGust() {
  ForecastSample samples[] = {{3, 0.0f, 20, 74.0f}};
  RiskResult result = calculateStormRisk(samples, 1, RiskThresholds{}, false);
  assert(result.riskLevel == 3);
  assert(result.stormAlert);
}

void testHysteresisKeepsAlertDuringAttention() {
  ForecastSample samples[] = {{61, 1.0f, 65, 20.0f}};
  RiskResult result = calculateStormRisk(samples, 1, RiskThresholds{}, true);
  assert(result.riskLevel == 1);
  assert(result.stormAlert);
}

void testHysteresisClearsOnNoRisk() {
  ForecastSample samples[] = {{0, 0.0f, 10, 12.0f}};
  RiskResult result = calculateStormRisk(samples, 1, RiskThresholds{}, true);
  assert(result.riskLevel == 0);
  assert(!result.stormAlert);
}

int main() {
  testNormalWeather();
  testModerateRainAttention();
  testThunderstormAlert();
  testCriticalWindGust();
  testHysteresisKeepsAlertDuringAttention();
  testHysteresisClearsOnNoRisk();

  std::cout << "Todos os testes de risco passaram." << std::endl;
  return 0;
}
