#include <cassert>
#include <iostream>
#include "animation.h"
int main() {
    AnimationState s;
    assert(s.mode == 0 && s.frame == 0 && s.hue == 0);
    for (int i = 0; i < 360; ++i) {
        assert(s.mode == (i / 120));
        assert(s.frame == (i % 120));
        assert(s.position() == (i % 30));
        assert(s.hue == static_cast<uint8_t>(i * 2));
        s.advance();
    }
    assert(s.mode == 0 && s.frame == 0);
    std::cout << "PASS: 360 fotogramas; posiciones, tono y ciclo de 3 modos correctos.\n";
}
