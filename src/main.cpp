#include <STM32FreeRTOS.h> // Siempre debe ser la primera inclusion.
#include <Arduino.h>
#include <FastLED.h>
#include "animation.h"

constexpr uint8_t DATA_PIN = D6;
CRGB leds[NUM_LEDS];

// Solo esta tarea modifica el arreglo y envia datos a la tira.
void taskAnimation(void *parameter) {
    (void)parameter;
    AnimationState state;
    TickType_t lastWake = xTaskGetTickCount();
    const TickType_t period = pdMS_TO_TICKS(FRAME_MS);

    for (;;) {
        switch (state.mode) {
            case 0: // Arcoiris en movimiento.
                fill_rainbow(leds, NUM_LEDS, state.hue, 8);
                break;
            case 1: // Cometa de color con estela.
                fadeToBlackBy(leds, NUM_LEDS, 70);
                leds[state.position()] = CHSV(state.hue, 255, 255);
                break;
            default: // Respiracion: brillo triangular gradual.
                uint8_t phase = static_cast<uint8_t>(state.frame * 4);
                uint8_t value = phase < 128 ? phase * 2 : (255 - phase) * 2;
                fill_solid(leds, NUM_LEDS, CHSV(state.hue, 255, value));
                break;
        }
        FastLED.show();
        state.advance();
        if (state.frame == 0) fill_solid(leds, NUM_LEDS, CRGB::Black);
        vTaskDelayUntil(&lastWake, period); // Periodo relativo a la activacion previa.
    }
}

// LED integrado de la placa: actividad independiente de la animacion.
void taskHeartbeat(void *parameter) {
    (void)parameter;
    bool on = false;
    TickType_t lastWake = xTaskGetTickCount();
    for (;;) {
        on = !on;
        digitalWrite(LED_BUILTIN, on ? HIGH : LOW);
        vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(HEARTBEAT_MS));
    }
}

void setup() {
    pinMode(LED_BUILTIN, OUTPUT);
    FastLED.addLeds<WS2818, DATA_PIN, RGB>(leds, NUM_LEDS);
    FastLED.setBrightness(BRIGHTNESS);
    FastLED.clear(true);

    const BaseType_t a = xTaskCreate(taskAnimation, "Animation", 768,
                                    nullptr, 2, nullptr);
    const BaseType_t b = xTaskCreate(taskHeartbeat, "Heartbeat", 256,
                                    nullptr, 1, nullptr);
    // Si falla una reserva, no iniciar un scheduler incompleto.
    if (a == pdPASS && b == pdPASS) vTaskStartScheduler();
    digitalWrite(LED_BUILTIN, HIGH); // Indica fallo de inicio.
    for (;;) { }
}

void loop() { } // Normalmente no se ejecuta: FreeRTOS controla las tareas.
