#pragma once
#include <stdint.h>

// Parametros de animacion, independientes del hardware.
constexpr uint8_t NUM_LEDS = 30; // Segmentos direccionables, no diodos fisicos.
constexpr uint8_t BRIGHTNESS = 64;
constexpr uint16_t FRAME_MS = 50;
constexpr uint16_t HEARTBEAT_MS = 500;
constexpr uint16_t FRAMES_PER_MODE = 120; // 6 s por efecto.
constexpr uint8_t NUM_MODES = 3;

struct AnimationState {
    uint8_t mode = 0;
    uint8_t hue = 0;
    uint16_t frame = 0;
    uint8_t position() const { return frame % NUM_LEDS; }
    void advance() {
        hue += 2; // uint8_t vuelve a cero al superar 255.
        if (++frame == FRAMES_PER_MODE) {
            frame = 0;
            mode = (mode + 1) % NUM_MODES;
        }
    }
};
