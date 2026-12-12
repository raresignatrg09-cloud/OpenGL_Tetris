#include "headers/Game.h"

constexpr int WIDTH = 800;
constexpr int HEIGHT = 800;
const char* TITLE = "Tetris!";

int main()
{
	Game game(WIDTH, HEIGHT, TITLE);

	game.run();
}