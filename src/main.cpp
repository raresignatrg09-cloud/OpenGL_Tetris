#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <algorithm>
#include <glm/glm.hpp>

#include "headers/Window.h"
#include "headers/Shader.h"
#include "headers/Grid.h"
#include "headers/Tetromino.h"

#include "headers/Game.h"

constexpr int WIDTH = 800;
constexpr int HEIGHT = 800;
const char* TITLE = "Tetris!";

int main()
{
	Game game(WIDTH, HEIGHT, TITLE);

	game.run();
}