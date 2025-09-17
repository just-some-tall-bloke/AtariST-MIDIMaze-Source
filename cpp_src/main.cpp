#include "Game.h"
#include "Renderer.h"

Game game;
Renderer renderer;

int main(int argc, char** argv) {
    game.start();

    bool running = true;
    while(running) {
        // Handle input
        // ...

        // Update game state
        game.update();

        // Render the scene
        renderer.render();
    }

    return 0;
}
