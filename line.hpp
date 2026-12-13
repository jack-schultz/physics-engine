#pragma once
#include <cmath>
#include <SDL3/SDL.h>

namespace physics {
    struct Line {
        SDL_FPoint a;
        SDL_FPoint b;
        SDL_FPoint normal;
        SDL_FPoint direction;
        float length;
        float friction;
        float restitution;

        // constructor,
        // means dx, dy and len won't be stored so they won't waste memory
        Line(
            SDL_FPoint a, SDL_FPoint b,
            float friction = 0.2f,
            float restitution = 1.0f
        ) : a(a), b(b), friction(friction), restitution(restitution) {
            // d = √(x2 - x1)2 + (y2 - y1)2
            float dx = b.x - a.x;
            float dy = b.y - a.y;
            length = std::sqrt(dx * dx + dy * dy);
            normal = {dy / length, -dx / length};
            direction = {-normal.y, normal.x};
        }

        void draw(SDL_Renderer* renderer) const {
            SDL_RenderLine(renderer, a.x, a.y, b.x, b.y);
        }
    };
}