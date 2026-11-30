#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <algorithm>
#include <glm/glm.hpp>

#include "headers/Window.h"
#include "headers/Shader.h"
#include "headers/Grid.h"

constexpr int WIDTH = 600;
constexpr int HEIGHT = 800;
const char* TITLE = "Tetris!";

// Handle application-level keyboard input, allowing the user to close the window with ESC.
static void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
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

    grid(19, 5) = 1;
    grid(19,4) = 2;
    grid(19,5) = 1;
    grid(19,6) = 1;
    grid(18,5) = 6;

    grid(17,0) = 1;
    grid(18,0) = 1;
    grid(19,0) = 1;

    while (!window.shouldClose())
    {
        processInput(window.getWindow());

        window.clearColor({ 13,13,20,255 });

        // Retrieve the framebuffer dimensions for rendering and displaying window information.
        int width, height;
        window.getFramebufferSize(width, height);

        grid.draw(shader, width, height);

        window.swapBuffers();
        window.pollEvents();
    }

}