#include <cassert>
#include <iostream>

#include "../firmware/esp32-alerta-tempestade/RiskLogic.h"

void testDrySensorNormal() {
  RainSensorSample samples[] = {{4095, 0.0f, false, true}};
  RiskResult result = calculateStormRisk(samples, 1, RiskThresholds{}, false);
  assert(result.riskLevel == 0);
  assert(result.stormAlert == false);
}

void testDigitalRainAttention() {
  RainSensorSample samples[] = {{3900, 4.0f, true, true}};
  RiskResult result = calculateStormRisk(samples, 1, RiskThresholds{}, false);
  assert(result.riskLevel == 1);
  assert(result.stormAlert == false);
}

void testModerateRainAttention() {
  RainSensorSample samples[] = {{3000, 27.0f, true, true}};
  RiskResult result = calculateStormRisk(samples, 1, RiskThresholds{}, false);
  assert(result.riskLevel == 1);
  assert(result.stormAlert == false);
}

void testHeavyRainAlert() {
  RainSensorSample samples[] = {{1800, 56.0f, true, true}};
  RiskResult result = calculateStormRisk(samples, 1, RiskThresholds{}, false);
  assert(result.riskLevel == 2);
  assert(result.stormAlert);
}

void testCriticalRain() {
  RainSensorSample samples[] = {{500, 88.0f, true, true}};
  RiskResult result = calculateStormRisk(samples, 1, RiskThresholds{}, false);
  assert(result.riskLevel == 3);
  assert(result.stormAlert);
}

void testSensorFailureDoesNotCreateRisk() {
  RainSensorSample samples[] = {{0, 100.0f, true, false}};
  RiskResult result = calculateStormRisk(samples, 1, RiskThresholds{}, false);
  assert(result.riskLevel == 0);
  assert(result.stormAlert == false);
}

void testHysteresisKeepsAlertDuringAttention() {
  RainSensorSample samples[] = {{3000, 27.0f, true, true}};
  RiskResult result = calculateStormRisk(samples, 1, RiskThresholds{}, true);
  assert(result.riskLevel == 1);
  assert(result.stormAlert);
}

void testHysteresisClearsOnNoRisk() {
  RainSensorSample samples[] = {{4095, 0.0f, false, true}};
  RiskResult result = calculateStormRisk(samples, 1, RiskThresholds{}, true);
  assert(result.riskLevel == 0);
  assert(result.stormAlert == false);
}

int main() {
  testDrySensorNormal();
  testDigitalRainAttention();
  testModerateRainAttention();
  testHeavyRainAlert();
  testCriticalRain();
  testSensorFailureDoesNotCreateRisk();
  testHysteresisKeepsAlertDuringAttention();
  testHysteresisClearsOnNoRisk();

  std::cout << "Todos os testes de risco passaram." << std::endl;
  return 0;
}
