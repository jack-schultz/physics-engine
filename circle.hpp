#pragma once
#include <cmath>
#include <iostream>
#include <vector>
#include <SDL3/SDL.h>
#include "line.hpp"
#include "math.hpp"
#include <algorithm>

namespace physics {
    struct Circle {
        float cx {};
        float cy {};
        int radius {};
        float speed_x {100};
        float speed_y {0};
        float restitution {0.95}; // 0 = slime, 1 = perfect bouncy ball
        float friction    {0.1}; // friction coefficient; rubber on concrete 0.8; steel on steel 0.6; ice on ice 0.03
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

        void move(float dt) {
            acceleration_x = 0;
            acceleration_y = 1800; // gravity
            // s = ut + 1/2at^2
            // curr_vel = initial_vel * time_elapsed + 1/2 * acceleration * time_elapsed^2
            cx += speed_x * dt + 0.5f * acceleration_x * dt * dt;
            cy += speed_y * dt + 0.5f * acceleration_y * dt * dt;
            speed_x += acceleration_x * dt;
            speed_y += acceleration_y * dt;
        }

        void collide_circle(Circle &circle) {
            SDL_FPoint offset {cx - circle.cx, cy - circle.cy};
            float dist_squared = dot(offset, offset); // c^2 = a^2 + b^2

            float sum_radii = radius + circle.radius;
            if (dist_squared > sum_radii*sum_radii) { return; } // not touching

            float dist = std::sqrt(dist_squared);
            if (dist == 0) { return; }

            // normal points from other circle
            SDL_FPoint normal {offset.x / dist, offset.y / dist};
            SDL_FPoint parallel {-normal.y, normal.x};

            // calc and rectify overlap
            float overlap = sum_radii - dist;
            cx += overlap/2 * normal.x;
            cy += overlap/2 * normal.y;
            circle.cx -= overlap/2 * normal.x;
            circle.cy -= overlap/2 * normal.y;

            SDL_FPoint speed_relative {speed_x - circle.speed_x, speed_y - circle.speed_y};
            float speed_along_normal = dot(speed_relative, normal);
            if (speed_along_normal > 0) { return; } // not moving towards collision
            float speed_along_parallel = dot(speed_relative, parallel);

            float bounce = std::min(restitution, circle.restitution);
            float grip = std::sqrt(friction * circle.friction);

            // each circle takes half of the change
            float change_normal = -(1 + bounce) * speed_along_normal / 2;
            float max_change = grip * change_normal;
            float change_parallel = std::clamp(-speed_along_parallel / 2, -max_change, max_change);

            // recombine
            float change_x = change_normal * normal.x + change_parallel * parallel.x;
            float change_y = change_normal * normal.y + change_parallel * parallel.y;
            speed_x += change_x;
            speed_y += change_y;
            circle.speed_x -= change_x;
            circle.speed_y -= change_y;
        }

        void collide_line(const Line &line) {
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

            float speed_along_normal = dot({speed_x, speed_y}, normal);
            if (speed_along_normal > 0) { return; } // not moving towards collision
            float speed_along_parallel = dot({speed_x, speed_y}, tangent);

            float speed_along_normal_before = speed_along_normal;

            // speed at the moment of contact, before it sank in by overlap
            // This reduces speed along normal by the amount stolen when correcting overlap
            float acceleration_along_normal = dot({acceleration_x, acceleration_y}, normal);
            float impact_squared = speed_along_normal * speed_along_normal + 2 * acceleration_along_normal * overlap;
            // v^2 = u^2 + 2as (s is displacement)
            // u^2 = v^2 + 2a * overlap
            speed_along_normal = -std::sqrt(std::max(impact_squared, 0.0f));
            float bounce = std::min(restitution, line.restitution);
            speed_along_normal *= -bounce; // reverse and scale the bounce

            // friction can only change the slide speed by an amount based on the normal change
            // because this is calculated using friction coefficient
            // F <= muN (F is friction force, mu is friction coefficient, N is normal force)
            // convert to speed its Force x time = mass x change in speed
            // F = m * slide_change / dt; N = m * normal_change / dt; mu=mu
            // so m * slide_change / dt <= mu * m * normal_change / dt
            // mass and time cancel from both sides
            // slide_change <= mu * normal_change
            // so max_change = mu * normal_change
            float speed_along_normal_change = speed_along_normal - speed_along_normal_before;
            float grip = std::sqrt(friction * line.friction);
            float max_change = grip * speed_along_normal_change;
            float friction_change = std::clamp(speed_along_parallel, -max_change, max_change);
            speed_along_parallel -= friction_change;

            // recombine
            speed_x = speed_along_normal * normal.x + speed_along_parallel * tangent.x;
            speed_y = speed_along_normal * normal.y + speed_along_parallel * tangent.y;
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
