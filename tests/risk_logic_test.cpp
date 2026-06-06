#include <cassert>
#include <iostream>

#include "../firmware/esp32-alerta-tempestade/RiskLogic.h"

void testBrightLightNormal() {
  LightSensorSample samples[] = {{4095, 100.0f, 0.0f, false, true}};
  RiskResult result = calculateStormRisk(samples, 1, RiskThresholds{}, false);
  assert(result.riskLevel == 0);
  assert(result.stormAlert == false);
}

void testDarknessDetectedAttention() {
  LightSensorSample samples[] = {{2600, 63.5f, 36.5f, true, true}};
  RiskResult result = calculateStormRisk(samples, 1, RiskThresholds{}, false);
  assert(result.riskLevel == 1);
  assert(result.stormAlert == false);
}

void testLowLightAlert() {
  LightSensorSample samples[] = {{1600, 39.1f, 60.9f, true, true}};
  RiskResult result = calculateStormRisk(samples, 1, RiskThresholds{}, false);
  assert(result.riskLevel == 2);
  assert(result.stormAlert);
}

void testVeryDarkCritical() {
  LightSensorSample samples[] = {{600, 14.7f, 85.3f, true, true}};
  RiskResult result = calculateStormRisk(samples, 1, RiskThresholds{}, false);
  assert(result.riskLevel == 3);
  assert(result.stormAlert);
}

void testSensorFailureDoesNotCreateRisk() {
  LightSensorSample samples[] = {{0, 0.0f, 100.0f, true, false}};
  RiskResult result = calculateStormRisk(samples, 1, RiskThresholds{}, false);
  assert(result.riskLevel == 0);
  assert(result.stormAlert == false);
}

void testHysteresisKeepsAlertDuringAttention() {
  LightSensorSample samples[] = {{2600, 63.5f, 36.5f, true, true}};
  RiskResult result = calculateStormRisk(samples, 1, RiskThresholds{}, true);
  assert(result.riskLevel == 1);
  assert(result.stormAlert);
}

void testHysteresisClearsOnNoRisk() {
  LightSensorSample samples[] = {{4095, 100.0f, 0.0f, false, true}};
  RiskResult result = calculateStormRisk(samples, 1, RiskThresholds{}, true);
  assert(result.riskLevel == 0);
  assert(result.stormAlert == false);
}

int main() {
  testBrightLightNormal();
  testDarknessDetectedAttention();
  testLowLightAlert();
  testVeryDarkCritical();
  testSensorFailureDoesNotCreateRisk();
  testHysteresisKeepsAlertDuringAttention();
  testHysteresisClearsOnNoRisk();

  std::cout << "Todos os testes de risco passaram." << std::endl;
  return 0;
}
