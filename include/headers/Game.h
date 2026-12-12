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
	
	void drawGrid(int screenWidth, int screenHeight);
	void drawText(int screenWidth, int screenHeight);
	void resetGame();
	bool canPlacePiece();

private:
	Window window;
	Shader shader;

	Grid grid;
	Tetromino piece;
	TextRenderer textRenderer;

	float fallTimer = 0.0f;
	float lastFrame = 0.0f;
	bool isGameOver = false;
	unsigned int highScore = 0;

	void processInput(GLFWwindow* window, float dt);
	static void framebuffer_size_callback(GLFWwindow* window, int width, int height);
};