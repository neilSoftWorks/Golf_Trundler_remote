#include "input.h"

void initInput() {
    pinMode(BTN_FWD, INPUT_PULLUP);
    pinMode(BTN_REV, INPUT_PULLUP);
    pinMode(BTN_LEFT, INPUT_PULLUP);
    pinMode(BTN_RIGHT, INPUT_PULLUP);
    pinMode(BTN_STOP, INPUT_PULLUP);
    
    // ADC configuration for C3
    analogReadResolution(12);
    analogSetAttenuation(ADC_11db); // Allow reading up to ~2.5V (3.3V max limit)
}

InputState readInput() {
    InputState s;
    // Low = Pressed (because Pull-up)
    s.fwd   = !digitalRead(BTN_FWD);
    s.rev   = !digitalRead(BTN_REV);
    s.left  = !digitalRead(BTN_LEFT);
    s.right = !digitalRead(BTN_RIGHT);
    s.stop  = !digitalRead(BTN_STOP);
    
    // Read Battery (100k/100k divider means voltage is halved)
    // C3 ADC_11db maxes out at ~2.5V reading 4095.
    // 4095 / 2.5V = 1638 raw units per volt.
    // Real Volts = (Raw / 1638) * 2
    int rawAdc = analogRead(PIN_BATT_ADC);
    float realVolts = ((float)rawAdc / 1638.0) * 2.0;
    
    // Store as Volts * 10 to fit in uint8_t (e.g., 4.2V -> 42)
    s.vBatt = (uint8_t)(realVolts * 10.0);
    
    return s;
}
