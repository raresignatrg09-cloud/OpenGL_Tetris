#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <algorithm>
#include <glm/glm.hpp>

#include "headers/Window.h"
#include "headers/Shader.h"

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

// Convert an RGBA color from the 0-255 integer range to OpenGL's 0.0-1.0 range.
static glm::vec4 fromRGBAtoFloat(int r, int g, int b, int a)
{
    return glm::vec4(r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f);
}

// Apply the selected background color and clear the current framebuffer.
static void clearColor(const glm::vec4& color)
{
    glm::vec4 colorFloat = fromRGBAtoFloat(static_cast<int>(color.r), static_cast<int>(color.g), static_cast<int>(color.b), static_cast<int>(color.a));

    glClearColor(colorFloat.r, colorFloat.g, colorFloat.b, colorFloat.a);
    glClear(GL_COLOR_BUFFER_BIT);
}

void drawRectangle(GLuint VAO, GLuint VBO, Shader& shader, float x, float y, float width, float height, float r, float g, float b)
{
    float vertices[] = {
        x,          y,
        x + width,  y,
        x + width,  y + height,

        x,          y,
        x + width,  y + height,
        x,          y + height
    };

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);

    shader.use();
    shader.setVec3("color", r, g, b);

    glDrawArrays(GL_TRIANGLES, 0, 6);
}

const int COLS = 10;
const int ROWS = 20;

int grid[ROWS][COLS] = { 0 };

int main()
{
    Window window(WIDTH, HEIGHT, TITLE);

    // Register a callback to handle framebuffer resizing.
    window.setFramebufferSizeCallback(framebuffer_size_callback);

    Shader shader(RESOURCES_PATH"shaders/vertex.vert", RESOURCES_PATH"shaders/fragment.frag");

    GLuint VAO, VBO;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 12, nullptr, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);

    glEnableVertexAttribArray(0);

    grid[19][4] = 1;
    grid[19][5] = 1;
    grid[19][6] = 1;
    grid[18][5] = 1;

    grid[17][0] = 1;
    grid[18][0] = 1;
    grid[19][0] = 1;

    float cellWidth = 2.0f / COLS;
    float cellHeight = 2.0f / ROWS;

    while (!window.shouldClose())
    {
        processInput(window.getWindow());

        clearColor({ 13,13,20,255 });

        // Retrieve the framebuffer dimensions for rendering and displaying window information.
        int width, height;
        window.getFramebufferSize(width, height);

        float xScale = (cellHeight / cellWidth) * (static_cast<float>(height) / width);

        shader.use();
        shader.setFloat("xScale", xScale);

        for (int row = 0; row < ROWS; row++)
        {
            for (int col=0; col < COLS; col++)
            {
                float x = -1.0 + col * cellWidth;
                float y = 1.0 - (row + 1) * cellHeight;

                if (grid[row][col] == 1)
                {
                    drawRectangle(VAO, VBO, shader, x + 0.005f, y + 0.005f, cellWidth - 0.01f, cellHeight - 0.01f, 0.0f, 0.8f, 1.0f);
                }
                else
                {
                    drawRectangle(VAO, VBO, shader, x + 0.005f, y + 0.005f, cellWidth - 0.01f, cellHeight - 0.01f, 0.15f, 0.15f, 0.20f);
                }
            }
        }

        window.swapBuffers();
        window.pollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}