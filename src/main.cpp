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

    int dCol = 0;
    int dRow = 0;

    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        dCol = -1;
    else if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        dCol = 1;
    else if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        dRow = 1;

    if (dRow != 0 || dCol != 0)
    {
        piece.move(grid, dRow, dCol);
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

	Tetromino piece(Type::T, 3, 0);

	float lastFrame = glfwGetTime();

    while (!window.shouldClose())
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        float dt = currentFrame - lastFrame;

        if(dt < FRAME_TIME)
            continue;

        lastFrame = currentFrame;
        
        processInput(window.getWindow(), grid, piece, dt);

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
                
				int gridRow = piece.getRow() + r - 1;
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