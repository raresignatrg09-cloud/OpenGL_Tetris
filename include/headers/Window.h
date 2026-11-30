#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

static glm::vec4 fromRGBAtoFloat(int r, int g, int b, int a)
{
    return glm::vec4(r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f);
}

// Encapsulate GLFW window management and expose the functionality needed by the application.
class Window
{
public:
    // Initialize a window with the specified dimensions and title.
    Window(int width, int height, const char* title);

    // Release the resources associated with the windowing system.
    ~Window();

    // Present the rendered frame by swapping the front and back buffers.
    void swapBuffers();

    // Check whether the window has received a close request.
    bool shouldClose() const;

    // Process pending window and input events.
    void pollEvents() const;

    // Register a callback that is invoked whenever the framebuffer is resized.
    void setFramebufferSizeCallback(GLFWframebuffersizefun callback) const;

    // Retrieve the dimensions originally supplied when creating the window.
    int getWidth() const;
    int getHeight() const;

    // Retrieve the window's title.
    const char* getTitle() const;

    // Provide access to the underlying GLFW window handle.
    GLFWwindow* getWindow() const;

    // Retrieve the current framebuffer dimensions, which may differ from the window dimensions.
    void getFramebufferSize(int& width, int& height) const;

    void clearColor(const glm::vec4& color);

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

private:
    // Store the GLFW window handle and its original configuration.
    GLFWwindow* m_window;
    int m_width, m_height;
    const char* m_title;
};