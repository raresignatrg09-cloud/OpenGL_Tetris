#include "headers/Game.h"
#include <format>

Game::Game(int width, int height, const char* title)
	: window(width, height, title),
	shader(RESOURCES_PATH"shaders/vertex.vert", RESOURCES_PATH"shaders/fragment.frag"),
	grid(),
	piece(static_cast<Type>(rand() % 7), 3, 0),
	fallTimer(0.0f),
	lastFrame(glfwGetTime())
{
	if (!textRenderer.init(RESOURCES_PATH"fonts/DejaVuSans.ttf", 32))
	{
		std::cerr << "ERROR::TEXT: Failed to initialize TextRenderer\n";
	}
}

void Game::run()
{
    while (!window.shouldClose())
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        float dt = currentFrame - lastFrame;

        if (dt < FRAME_TIME)
            continue;

        lastFrame = currentFrame;

        update(dt);
        draw();
    }
}

void Game::draw()
{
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

    textRenderer.setProjection(
        static_cast<float>(width),
        static_cast<float>(height)
    );
    
    textRenderer.renderText(
        std::format("ניקוד: {}", grid.getScore()),
        10.0f,
        30.0f,
        1.0f,
		fromRGBAtoFloat(255, 255, 255, 255)
    );

    window.swapBuffers();
    window.pollEvents();
}

void Game::update(float dt)
{
    processInput(window.getWindow(), grid, piece, dt);

    fallTimer += dt;
    if (fallTimer >= FALL_SPEED)
    {
        if (!piece.move(grid, 1, 0))
        {
            grid.lockPiece(piece);
            grid.clearFullRows();
            piece = Tetromino(static_cast<Type>(rand() % 7), 3, 0);
        }

        fallTimer = 0.0f;
    }
}

void Game::processInput(GLFWwindow * window, const Grid & grid, Tetromino & piece, float dt)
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
        FALL_SPEED = 1.f;
        moveTimer = 0.0f;
    }
    else if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
    {
        piece.rotate();
        moveTimer = 0.0f;
    }

    FALL_SPEED = 0.5f;
}

void Game::framebuffer_size_callback(GLFWwindow * window, int width, int height)
{
    glViewport(0, 0, width, height);
}
