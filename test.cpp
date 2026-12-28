#include "court.hpp"
#include <cassert>

int main() {
    Court c;
    c.dx = -1;
    c.x = 2.25f;
    c.step();
    assert(c.dx == 1 && c.rally == 1);
    c.step();
    assert(c.dx == 1 && c.x > 2);
    c.x = Court::width - 3.1f;
    c.speed = 1.25f;
    c.step();
    assert(c.dx == -1 && c.rally == 2 && c.speed <= 1.25f);
    c.y = .01f;
    c.dy = -.5f;
    c.step();
    assert(c.y >= 0 && c.dy > 0);
    c.away = 14;
    c.x = .1f;
    c.step();
    assert(c.finished() && c.away == 15 && c.rally == 0);
    c.step();
    assert(c.x == Court::width/2);
    Court::move(c.left, -100);
    assert(c.left == 0);
}
