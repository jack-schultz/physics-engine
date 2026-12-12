#pragma once
#include <cmath>
#include <vector>
#include <SDL3/SDL.h>
#include "line.hpp"
#include "math.hpp"

namespace physics {
    struct Circle {
        float cx {};
        float cy {};
        int radius {};
        float speed_x {300};
        float speed_y {300};
        float restitution {1}; // 0 = slime,       1 = bouncy ball
        float friction    {0}; // 0 = no friction, 1 = max friction

        float left()   const { return cx - radius; }
        float right()  const { return cx + radius; }
        float top()    const { return cy - radius; }
        float bottom() const { return cy + radius; }
        void set_left(  float x) { cx = x + radius; }
        void set_right( float x) { cx = x - radius; }
        void set_top(   float y) { cy = y + radius; }
        void set_bottom(float y) { cy = y - radius; }

        void simulate(std::vector<physics::Line> lines, float dt) {
            cx += speed_x * dt;
            cy += speed_y * dt;

            // collide w all lines
            for (int i = 0; i < (int)lines.size(); i++) {
                collide_line(lines[i].a, lines[i].normal);
            }
        }

        void collide_line(SDL_FPoint point, SDL_FPoint normal) {
            // dot product gives distance to line
            float dist = dot({cx - point.x, cy - point.y}, normal);
            if (dist < radius) {
                // calc and rectify overlap
                float overlap = radius - dist;
                cx += overlap * normal.x;
                cy += overlap * normal.y;

                // vel_along_normal is vel towards the line, along the normal vector
                float speed_along_normal = dot({speed_x, speed_y}, normal);
                // vn < 0 means moving toward line
                // vn > 0 means moving away from like
                // vn == 0 means moving parallel
                if (speed_along_normal < 0) {
                    // tangent is normal rotated 90 degrees
                    SDL_FPoint tangent {-normal.y, normal.x};
                    float speed_along_tangent = dot({speed_x, speed_y}, tangent);

                    // restitution affects speed along normal
                    // friction affects speed along tangent
                    speed_along_normal  *= -restitution; // reverse and scale the bounce
                    speed_along_tangent *= 1 - friction; // slow the slide

                    // recombine
                    speed_x = speed_along_normal * normal.x + speed_along_tangent * tangent.x;
                    speed_y = speed_along_normal * normal.y + speed_along_tangent * tangent.y;
                }
            }
        }

        void draw(SDL_Renderer* renderer) const {
            // iterates over every y pixel from bottom to top (one per horizontal line)
            for (int dy = -radius; dy <= radius; ++dy) {
                // y^2 + x^2 = r^2 cuz pythag (we want x, we have y & r)
                // half_width = sqrt(r^2 - dy^2)
                float half_width = std::sqrt(radius * radius - dy * dy);
                SDL_RenderLine(renderer, cx - half_width, cy + dy, cx + half_width, cy + dy);
            }
        }
    };
}
