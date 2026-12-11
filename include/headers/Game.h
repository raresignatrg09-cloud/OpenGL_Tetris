#pragma once 

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <algorithm>
#include <glm/glm.hpp>

#include "headers/Window.h"
#include "headers/Shader.h"
#include "headers/Grid.h"
#include "headers/Tetromino.h"
#include "headers/TextRenderer.h"

class Game
{
public:
	Game(int width, int height, const char* title);
	void run();

	void draw();
	void update(float dt);

private:
	Window window;
	Shader shader;

	Grid grid;
	Tetromino piece;
	TextRenderer textRenderer;

	float fallTimer = 0.0f;
	float lastFrame = 0.0f;

	static void processInput(GLFWwindow* window, const Grid& grid, Tetromino& piece, float dt);
	static void framebuffer_size_callback(GLFWwindow* window, int width, int height);
};