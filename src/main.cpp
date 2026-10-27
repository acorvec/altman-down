#include "Window.hpp"

int main() {
    auto logger = Magdalene::ConsoleLogger();
    bool is_running = true;
    auto quit_function = [&]() {
        is_running = false;
    };
    auto window = Magdalene::Window(
        &logger,
        "Magdalene",
        { 1600, 900 },
        quit_function
    );
    while (is_running) {
        window.OnFrameBegin();
        window.OnFrameEnd();
    }
    window.OnProgramExit();
    return 0;
}