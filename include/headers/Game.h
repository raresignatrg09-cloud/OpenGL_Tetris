#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <iostream>
#include <algorithm>
#include <array>
#include <random>

#include "headers/Window.h"
#include "headers/Shader.h"
#include "headers/Grid.h"
#include "headers/Tetromino.h"
#include "headers/TextRenderer.h"

class Game
{
public:
    // Initializes the game window and its resources.
    Game(int width, int height, const char* title);

    // Main game loop. Handles input, updates and rendering.
    void run();

    // Renders the entire game.
    void draw();

    // Updates game logic based on elapsed time (delta time).
    void update(float dt);

    // Draws the grid and the currently falling piece.
    void drawGrid(int screenWidth, int screenHeight);

    // Draws score, high score and game-over messages.
    void drawText(int screenWidth, int screenHeight);

    // Resets the game to its initial state.
    void resetGame();

    // Checks whether the current piece can occupy its position.
    bool canPlacePiece();

private:
    // Core systems responsible for the window and shaders.
    Window window;
    Shader shader;

    // Contains all 7 tetromino types.
    std::array<Type, 7> pieceBag;

    // Keeps track of the next piece to spawn.
    int bagIndex = 7;

    // Random number generator.
    std::mt19937 rng{ std::random_device{}() };

    // Game objects.
    Grid grid;
    Tetromino piece;
    TextRenderer textRenderer;

    // Time tracking for piece movement.
    float fallTimer = 0.0f;
    float lastFrame = 0.0f;

    // Game state.
    bool isGameOver = false;

    // Stores the highest score achieved during this session.
    unsigned int highScore = 0;

	// Current falling speed of the Tetromino piece.
	float currentFallSpeed = FALL_SPEED;

private:
    // Returns the next randomized piece.
    Type getNextPiece();

    // Processes keyboard input.
    void processInput(GLFWwindow* window, float dt);

    // GLFW callback called when the framebuffer is resized.
    static void framebuffer_size_callback(GLFWwindow* window, int width, int height);
};
