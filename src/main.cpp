#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <algorithm>
#include <glm/glm.hpp>

#include "headers/Window.h"
#include "headers/Shader.h"
#include "headers/Grid.h"
#include "headers/Tetromino.h"

constexpr int WIDTH = 600;
constexpr int HEIGHT = 800;
const char* TITLE = "Tetris!";

constexpr float TARGET_FPS = 60.0;
constexpr float FRAME_TIME = 1.0 / TARGET_FPS;
constexpr float FALL_SPEED = 0.5f;

// Handle application-level keyboard input, allowing the user to close the window with ESC.
static void processInput(GLFWwindow* window, const Grid& grid, Tetromino& piece, float dt)
{
    static float moveTimer = 0.0f;
    constexpr float MOVE_DELAY = 0.15f;

    moveTimer += dt;

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (moveTimer < MOVE_DELAY)
        return;

    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    {
        piece.move(grid, 0, -1);
        moveTimer = 0.0f;
    }
    else if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    {
        piece.move(grid, 0, 1);
        moveTimer = 0.0f;
    }
    else if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    {
        piece.move(grid, 1, 0);
        moveTimer = 0.0f;
    }
	else if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
	{
		piece.rotate();
		moveTimer = 0.0f;
	}
}

// Keep the OpenGL viewport synchronized with the actual framebuffer dimensions.
static void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

int main()
{
    Window window(WIDTH, HEIGHT, TITLE);

    // Register a callback to handle framebuffer resizing.
    window.setFramebufferSizeCallback(framebuffer_size_callback);

    Shader shader(RESOURCES_PATH"shaders/vertex.vert", RESOURCES_PATH"shaders/fragment.frag");
    
    Grid grid;

    Tetromino piece = Tetromino(static_cast<Type>(rand() % 7), 3, 0);

    float fallTimer = 0.0f;
	float lastFrame = glfwGetTime();

    while (!window.shouldClose())
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        float dt = currentFrame - lastFrame;

        if(dt < FRAME_TIME)
            continue;

        lastFrame = currentFrame;
        
        processInput(window.getWindow(), grid, piece, dt);

		fallTimer += dt;
		if (fallTimer >= FALL_SPEED)
		{
			if (!piece.move(grid, 1, 0))
			{
				grid.lockPiece(piece);
				piece = Tetromino(static_cast<Type>(rand() % 7), 3, 0);
			}
			fallTimer = 0.0f;
		}

        window.clearColor({ 13,13,20,255 });

        // Retrieve the framebuffer dimensions for rendering and displaying window information.
        int width, height;
        window.getFramebufferSize(width, height);

		GridCells renderGrid = grid.getCells();

		for (int r = 0; r < 4; ++r)
		{
			for (int c = 0; c < 4; ++c)
			{
				int id = piece.getShape()[r][c];

                if (id == 0)
                    continue;
                
				int gridRow = piece.getRow() + r;
				int gridCol = piece.getCol() + c;
                   
				if (grid.isInside(gridRow, gridCol))
				{
					renderGrid[gridRow * COLS + gridCol] = id;
				}
			}
		}

		grid.draw(shader, renderGrid, width, height);

        window.swapBuffers();
        window.pollEvents();
    }
}