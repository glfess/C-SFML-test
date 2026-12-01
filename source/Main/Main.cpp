#include "Game.h"
#include <filesystem>
#include <iostream>

int main(int argc, char* argv[]) {
    try {
        if (argc > 0) {
            std::filesystem::current_path(std::filesystem::absolute(argv[0]).parent_path());
        }
        Game game;
        game.gameLoad();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
