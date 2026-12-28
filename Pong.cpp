#include "court.hpp"
#include <chrono>
#include <csignal>
#include <iostream>
#include <string>
#include <termios.h>
#include <thread>
#include <unistd.h>

static volatile std::sig_atomic_t interrupted = 0;

struct Terminal {
    termios old{};
    bool active = false;
    Terminal() {
        if (tcgetattr(STDIN_FILENO, &old) != 0) return;
        termios raw = old;
        raw.c_lflag &= ~(ICANON | ECHO);
        raw.c_cc[VMIN] = raw.c_cc[VTIME] = 0;
        active = tcsetattr(STDIN_FILENO, TCSANOW, &raw) == 0;
        if (active) std::cout << "\033[2J\033[?25l";
    }
    ~Terminal() {
        if (active) {
            tcsetattr(STDIN_FILENO, TCSANOW, &old);
            std::cout << "\033[0m\033[?25h\n";
        }
    }
};

void render(const Court& c, bool solo) {
    std::string frame = "\033[H\033[1;96m  P1   " + std::to_string(c.home)
        + "           \033[97mP O N G    /    RALLY " + std::to_string(c.rally)
        + "          \033[95m" + (solo ? "CPU" : "P2") + "   " + std::to_string(c.away)
        + "\033[0m\033[K\n";
    std::string edge = "\033[90m+" + std::string(Court::width, '-') + "+\033[0m\n";
    frame += edge;
    for (int y=0; y<Court::height; ++y) {
        frame += "\033[90m|";
        for (int x=0; x<Court::width; ++x) {
            if (x == std::round(c.x) && y == std::round(c.y)) frame += "\033[93m@";
            else if (x == 1 && y >= c.left && y < c.left+Court::size) frame += "\033[96m#";
            else if (x == Court::width-2 && y >= c.right && y < c.right+Court::size) frame += "\033[95m#";
            else if (x == Court::width/2 && y%2) frame += "\033[90m:";
            else frame += ' ';
        }
        frame += "\033[90m|\033[0m\n";
    }
    frame += edge;
    if (c.finished()) {
        frame += c.home == Court::goal ? "  P1 wins!" : solo ? "  CPU wins!" : "  P2 wins!";
        frame += "   R rematch";
    } else if (c.paused) frame += "  PAUSED   P resume";
    else frame += solo ? "  W/S move    P pause" : "  W/S left    O/L right    P pause";
    std::cout << frame << "    Q quit     First to 15\033[K" << std::flush;
}

int main(int argc, char** argv) {
    bool solo = argc > 1 && std::string(argv[1]) == "--solo";
    std::signal(SIGINT, [](int){ interrupted = 1; });
    Terminal terminal;
    if (!terminal.active) {
        std::cerr << "Run Pong in an interactive terminal.\n";
        return 1;
    }
    Court c;
    c.paused = true;
    int ticks = 0;
    render(c, solo);
    while (!interrupted) {
        auto start = std::chrono::steady_clock::now();
        char keys[16];
        auto count = read(STDIN_FILENO, keys, sizeof keys);
        if (count < 0) break;
        for (int i = 0; i < count; ++i) {
            char k = keys[i];
            if (k == 'q' || k == 'Q') return 0;
            if (c.finished()) {
                if (k == 'r') c = Court{};
                continue;
            }
            if (k == 'p' || k == '\n' || k == ' ') c.paused = !c.paused;
            if (c.paused) continue;
            if (k == 'w' || k == 's') Court::move(c.left, k == 'w' ? -1 : 1);
            if (!solo && (k == 'o' || k == 'l')) Court::move(c.right, k == 'o' ? -1 : 1);
        }
        if (!c.paused && !c.finished()) {
            if (solo && ++ticks % 6 == 0) c.computer();
            c.step();
            render(c, solo);
        } else if (count > 0) render(c, solo);
        std::this_thread::sleep_until(start + std::chrono::milliseconds(16));
    }
}
