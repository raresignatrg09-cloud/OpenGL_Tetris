#include "headers/Game.h"
#include <format>
#include <algorithm>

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
        {
			window.pollEvents();
            continue;
        }

        lastFrame = currentFrame;

        processInput(window.getWindow(), dt);

		if (!isGameOver)
        {
            update(dt);
        }

        draw();
    }
}

void Game::draw()
{
    window.clearColor({ 13,13,20,255 });

    // Retrieve the framebuffer dimensions for rendering and displaying window information.
    int width, height;
    window.getFramebufferSize(width, height);

	drawGrid(width, height);
	drawText(width, height);

    window.swapBuffers();
    window.pollEvents();
}

void Game::update(float dt)
{
    fallTimer += dt;
    if (fallTimer >= FALL_SPEED)
    {
        if (!piece.move(grid, 1, 0))
        {
            grid.lockPiece(piece);
            grid.clearFullRows();
            piece = Tetromino(static_cast<Type>(rand() % 7), 3, 0);

			if (!canPlacePiece())
			{
				isGameOver = true;
			}
        }

        fallTimer = 0.0f;
    }

    highScore = std::max(highScore, grid.getScore());
}

void Game::drawGrid(int screenWidth, int screenHeight)
{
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

            if (grid.isInside(gridRow, gridCol) && !isGameOver)
            {
                renderGrid[gridRow * COLS + gridCol] = id;
            }
        }
    }

    grid.draw(shader, renderGrid, screenWidth, screenHeight);
}

void Game::drawText(int screenWidth, int screenHeight)
{
    textRenderer.setProjection(
        static_cast<float>(screenWidth),
        static_cast<float>(screenHeight)
    );

    textRenderer.renderText(
        std::format("Score: {}", grid.getScore()),
        10.0f,
        30.0f,
        1.0f,
        fromRGBAtoFloat(255, 255, 255, 255)
    );

    textRenderer.renderText(
        std::format("High Score: {}", highScore),
        10.0f,
        60.0f,
        1.0f,
        fromRGBAtoFloat(255, 255, 255, 255)
    );

	if (isGameOver)
	{
		textRenderer.renderText(
			"Game Over!",
			static_cast<float>(screenWidth) / 2.0f - 100.0f,
			static_cast<float>(screenHeight) / 2.0f,
			1.5f,
			fromRGBAtoFloat(255, 0, 0, 255)
		);
	}
}

void Game::resetGame()
{
    grid.clear();
    piece = Tetromino(static_cast<Type>(rand() % 7), 3, 0);
    fallTimer = 0.0f;
    isGameOver = false;
    grid.setScore(0);
}

bool Game::canPlacePiece()
{
	const auto& shape = piece.getShape();

	for (int r = 0; r < 4; ++r)
	{
		for (int c = 0; c < 4; ++c)
		{
			int id = shape[r][c];

			if (id == 0)
				continue;

			int gridRow = piece.getRow() + r;
			int gridCol = piece.getCol() + c;

			if (!grid.isInside(gridRow, gridCol) || !grid.isEmpty(gridRow, gridCol))
				return false;
		}
	}

    return true;
}

void Game::processInput(GLFWwindow* window, float dt)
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

    static bool rWasPressed = false;

    bool rIsPressed = glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS;

    if (rIsPressed && !rWasPressed)
    {
        piece.rotate();
    }

    rWasPressed = rIsPressed;
	
    static bool spaceWasPressed = false;

    bool spaceIsPressed = glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS;

    if (spaceIsPressed && !spaceWasPressed)
    {
        resetGame();
    }

    spaceWasPressed = spaceIsPressed;

    FALL_SPEED = 0.5f;
}

void Game::framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}