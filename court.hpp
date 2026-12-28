#pragma once
#include <algorithm>
#include <cmath>

struct Court {
    static constexpr int width = 74, height = 18, size = 4, goal = 15;
    int left = 7, right = 7, home = 0, away = 0, rally = 0;
    float x = width/2, y = height/2, dx = 1, dy = .6f, speed = .5f;
    bool paused = false;

    bool finished() const { return home >= goal || away >= goal; }

    static void move(int& paddle, int step) {
        paddle = std::clamp(paddle + step, 0, height-size);
    }

    void computer() {
        int target = dx > 0 ? static_cast<int>(std::round(y)) : height/2;
        if (target < right+1) move(right, -1);
        if (target > right+2) move(right, 1);
    }

    void serve(int direction) {
        x = width/2;
        y = height/2;
        dx = direction;
        dy = (home+away)%2 ? -.6f : .6f;
        speed = .5f;
        rally = 0;
    }

    void step() {
        if (paused || finished()) return;
        float prev = x;
        x += dx * speed;
        y += dy * speed;
        if (y < 0 || y > height-1) {
            y = y < 0 ? -y : 2*(height-1)-y;
            dy = -dy;
        }
        // Cross the contact plane once, even at fractional speeds.
        bool hitLeft = prev > 2 && x <= 2;
        bool hitRight = prev < width-3 && x >= width-3;
        if (hitLeft || hitRight) {
            int paddle = hitLeft ? left : right;
            int row = static_cast<int>(std::round(y)) - paddle;
            if (row >= 0 && row < size) {
                x = hitLeft ? 2 : width-3;
                dx = -dx;
                dy = (row - (size-1)*.5f) * .55f;
                speed = std::min(1.25f, speed*1.05f);
                ++rally;
            }
        }
        if (x < 0) { ++away; serve(1); }
        if (x > width-1) { ++home; serve(-1); }
    }
};
