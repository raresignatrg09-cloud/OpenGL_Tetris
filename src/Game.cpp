#include "headers/Game.h"
#include <format>
#include <algorithm>

// Initializes the game window and its resources.
Game::Game(int width, int height, const char* title)
	: window(width, height, title),
	shader(RESOURCES_PATH"shaders/vertex.vert", RESOURCES_PATH"shaders/fragment.frag"),
	grid(),
	piece(getNextPiece(), 3, 0),
	lastFrame(glfwGetTime())
{
	// Initialize the font renderer with the specified font and size.
	if (!textRenderer.init(RESOURCES_PATH"fonts/DejaVuSans.ttf", 32))
	{
		std::cerr << "ERROR::TEXT: Failed to initialize TextRenderer\n";
	}
}

// Main game loop.
void Game::run()
{
    while (!window.shouldClose())
    {
		// Calculate delta time for frame rate independent movement.
        float currentFrame = static_cast<float>(glfwGetTime());
        float dt = currentFrame - lastFrame;

		// Limit the frame rate to the target FPS.
        if (dt < FRAME_TIME)
        {
			window.pollEvents();
            continue;
        }

        lastFrame = currentFrame;

		// Process user input and update game state.
        processInput(window.getWindow(), dt);

		// Update game logic only if the game is not over.
		if (!isGameOver)
        {
            update(dt);
        }

		// Render the current frame.
        draw();
    }
}

void Game::draw()
{
	// Clear the screen with a dark background color.
    window.clearColor({ 13,13,20,255 });

	// Get the current framebuffer size to adjust rendering accordingly.
    int width, height;
    window.getFramebufferSize(width, height);

    // Render game objects and UI.
    drawGrid(width, height);
	drawText(width, height);

    // Display the rendered frame and process window events.
    window.swapBuffers();
    window.pollEvents();
}

void Game::update(float dt)
{
    // Accumulate elapsed time for automatic piece falling.
    fallTimer += dt;

	// Move the piece down if enough time has passed.
    if (fallTimer >= currentFallSpeed)
    {
        // If moving down fails, the piece has reached an obstacle.
        if (!piece.move(grid, 1, 0))
        {
            // Add the piece permanently to the grid.
            grid.lockPiece(piece);

			// Clear any full rows and update the score.
            grid.clearFullRows();

			// Spawn a new random piece at the top of the grid.
            piece = Tetromino(getNextPiece(), 3, 0);

			// Check if the new piece can be placed; if not, the game is over.
			if (!canPlacePiece())
			{
				isGameOver = true;
			}
        }

		// Reset the fall timer after moving the piece down.
        fallTimer = 0.0f;
    }

	// Update the high score if the current score exceeds it.
    highScore = std::max(highScore, grid.getScore());
}

// Draws the grid and the currently falling piece.
void Game::drawGrid(int screenWidth, int screenHeight)
{
    // Get a copy of the grid cells for rendering.
    // This allows us to draw the falling piece without
    // permanently modifying the actual grid.
    GridCells renderGrid = grid.getCells();

    // Tetromino shapes are represented by a 4x4 matrix.
    for (int r = 0; r < 4; ++r)
    {
        for (int c = 0; c < 4; ++c)
        {
            int id = piece.getShape()[r][c];

			// Skip empty cells in the Tetromino shape.
            if (id == 0)
                continue;

            // Convert piece-relative coordinates to grid coordinates.
            int gridRow = piece.getRow() + r;
            int gridCol = piece.getCol() + c;

            // Only render cells inside the grid.
            // Do not render the falling piece after game over.
            if (grid.isInside(gridRow, gridCol) && !isGameOver)
            {
                renderGrid[gridRow * COLS + gridCol] = id;
            }
        }
    }

    // Send the grid data to the rendering system.
    grid.draw(shader, renderGrid, screenWidth, screenHeight);
}

// Draws score, high score and game-over messages.
void Game::drawText(int screenWidth, int screenHeight)
{
	// Set up the projection matrix for text rendering based on the current screen dimensions.
    textRenderer.setProjection(
        static_cast<float>(screenWidth),
        static_cast<float>(screenHeight)
    );

	// Render the current score and high score at fixed positions on the screen.
    textRenderer.renderText(
        std::format("Score: {}", grid.getScore()),
        10.0f,
        30.0f,
        1.0f,
        fromRGBAtoFloat(255, 255, 255, 255)
    );

	// Render the high score below the current score.
    textRenderer.renderText(
        std::format("High Score: {}", highScore),
        10.0f,
        60.0f,
        1.0f,
        fromRGBAtoFloat(255, 255, 255, 255)
    );

	// If the game is over, display a "Game Over!" message in red at the center of the screen.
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

// Resets the game to its initial state.
void Game::resetGame()
{
	// Clear the grid and reset the score.
    grid.clear();

	// Spawn a new random piece at the top of the grid.
    piece = Tetromino(getNextPiece(), 3, 0);

    // Force a new bag to be generated.
    bagIndex = 7;

	// Reset the fall timer and game-over state.
    fallTimer = 0.0f;

	// Reset the current fall speed to the default value.
    isGameOver = false;

	// Reset the score to zero.
    grid.setScore(0);
}

// Checks whether the current piece can occupy its position.
bool Game::canPlacePiece()
{
	// Get the shape of the current Tetromino piece.
	const auto& shape = piece.getShape();

	// Check each cell in the 4x4 Tetromino shape.
	for (int r = 0; r < 4; ++r)
	{
		for (int c = 0; c < 4; ++c)
		{
			int id = shape[r][c];

			// Skip empty cells in the Tetromino shape.
			if (id == 0)
				continue;

			// Convert piece-relative coordinates to grid coordinates.
			int gridRow = piece.getRow() + r;
			int gridCol = piece.getCol() + c;

			// If the cell is outside the grid or already occupied, the piece cannot be placed.
			if (!grid.isInside(gridRow, gridCol) || !grid.isEmpty(gridRow, gridCol))
				return false;
		}
	}

    return true;
}

// Returns the next Tetromino type from the bag, shuffling if necessary.
Type Game::getNextPiece()
{
    // Generate a new bag when the current one is exhausted.
    if (bagIndex == pieceBag.size())
    {
        // Fill the bag with all available types.
        for (std::size_t i = 0; i < pieceBag.size(); ++i)
        {
            pieceBag[i] = static_cast<Type>(i);
        }

        // Shuffle the pieces.
        std::shuffle(pieceBag.begin(), pieceBag.end(), rng);

        bagIndex = 0;
    }

    // Retrieve the next piece.
    Type nextPiece = pieceBag.at(bagIndex);

    // Advance to the next position.
    ++bagIndex;

    return nextPiece;
}

// Processes keyboard input.
void Game::processInput(GLFWwindow* window, float dt)
{
	// Static timer to control the rate of piece movement based on user input.
    static float moveTimer = 0.0f;
    constexpr float MOVE_DELAY = 0.15f;

    moveTimer += dt;
    
	// If the move timer hasn't reached the delay threshold, skip processing input.
    if (moveTimer < MOVE_DELAY)
        return;

    // Close the application when Escape is pressed.
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true);
    }

	// Move the piece left when Left Arrow or 'A' is pressed.
    else if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    {
        piece.move(grid, 0, -1);
        moveTimer = 0.0f;
    }

	// Move the piece right when Right Arrow or 'D' is pressed.
	else if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
	{
		piece.move(grid, 0, 1);
		moveTimer = 0.0f;
	}

	// Move the piece down faster when Down Arrow or 'S' is pressed.
	else if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
	{
		piece.move(grid, 1, 0);
		currentFallSpeed = 1.f;
		moveTimer = 0.0f;
	}

	// Rotate the piece when 'R' is pressed.
    static bool rWasPressed = false;

    bool rIsPressed = (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)|| (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS);

    if (rIsPressed && !rWasPressed)
    {
        piece.rotate();
        moveTimer = 0.0f;
    }

    rWasPressed = rIsPressed;
	
    // Detect a new press of Space.
    // This prevents the action from repeating while held.
    static bool spaceWasPressed = false;

    bool spaceIsPressed = glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS;

    if (spaceIsPressed && !spaceWasPressed)
    {
        resetGame();
    }

    spaceWasPressed = spaceIsPressed;

    // Restore the normal falling speed.
    currentFallSpeed = FALL_SPEED;
}

// GLFW callback that updates the OpenGL viewport
// whenever the framebuffer dimensions change.
void Game::framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}