#pragma once
#include <cmath>
#include <iostream>
#include <vector>
#include <SDL3/SDL.h>
#include "line.hpp"
#include "math.hpp"

namespace physics {
    struct Circle {
        float cx {};
        float cy {};
        int radius {};
        float speed_x {500};
        float speed_y {500};
        float restitution {1}; // 0 = slime,       1 = bouncy ball
        float friction    {0}; // 0 = no friction, 1 = max friction
        float acceleration_x {}; // px p s
        float acceleration_y {}; // px p s

        float left()   const { return cx - radius; }
        float right()  const { return cx + radius; }
        float top()    const { return cy - radius; }
        float bottom() const { return cy + radius; }
        void set_left(  float x) { cx = x + radius; }
        void set_right( float x) { cx = x - radius; }
        void set_top(   float y) { cy = y + radius; }
        void set_bottom(float y) { cy = y - radius; }

        void simulate(std::vector<physics::Line> lines, float dt) {
            acceleration_x = 0;
            acceleration_y = 1800; // gravity
            // s = ut + 1/2at^2
            // curr_vel = initial_vel * time_elapsed + 1/2 * acceleration * time_elapsed^2
            cx += speed_x * dt + 0.5f * acceleration_x * dt * dt;
            cy += speed_y * dt + 0.5f * acceleration_y * dt * dt;
            speed_x += acceleration_x * dt;
            speed_y += acceleration_y * dt;

            // collide w all lines
            for (int i = 0; i < (int)lines.size(); i++) {
                collide_line(lines[i]);
            }
        }

        void collide_line(const Line& line) {
            float dist_along_line = dot({cx - line.a.x, cy - line.a.y}, line.direction);
            // closest point on the line to the circle without going off the line
            float dist_along_line_clamp = std::clamp(dist_along_line, 0.0f, line.length);
            SDL_FPoint closest {line.a.x + dist_along_line_clamp * line.direction.x, line.a.y + dist_along_line_clamp * line.direction.y};

            // offset from the closest point to the circle
            SDL_FPoint offset {cx - closest.x, cy - closest.y};

            // check if touching from squared as its quicker to calculate
            float dist_squared = dot(offset, offset);
            if (dist_squared >= radius * radius) return; // not touching
            float dist_to_point = std::sqrt(dist_squared);

            // normal points from the closest point on the line to the circle
            // this means the ends of lines are handled properly
            SDL_FPoint normal = line.normal;
            if (dist_to_point > 0) normal = {offset.x / dist_to_point, offset.y / dist_to_point};
            SDL_FPoint tangent {-normal.y, normal.x};

            // calc and rectify overlap
            float overlap = radius - dist_to_point;
            cx += overlap * normal.x;
            cy += overlap * normal.y;


            // only bounce if moving towards the line
            float speed_along_normal = dot({speed_x, speed_y}, normal);
            if (speed_along_normal < 0) {
                float speed_parallel = dot({speed_x, speed_y}, tangent);

                // speed at the moment of contact, before it sank in by overlap
                // This reduces speed along normal by the amount stolen when correcting overlap
                float acceleration_along_normal = dot({acceleration_x, acceleration_y}, normal);
                float impact_squared = speed_along_normal * speed_along_normal + 2 * acceleration_along_normal * overlap;
                // v^2 = u^2 + 2as (s is displacement)
                // u^2 = v^2 + 2a * overlap
                speed_along_normal = -std::sqrt(std::max(impact_squared, 0.0f));

                speed_along_normal *= -restitution; // reverse and scale the bounce
                speed_parallel *= 1 - friction;     // slow the slide speed

                // recombine
                speed_x = speed_along_normal * normal.x + speed_parallel * tangent.x;
                speed_y = speed_along_normal * normal.y + speed_parallel * tangent.y;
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
