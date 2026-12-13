#pragma once
#include <SDL3/SDL.h>

namespace physics {
    inline float dot(SDL_FPoint a, SDL_FPoint b) {
        return a.x * b.x + a.y * b.y;
    }
}
