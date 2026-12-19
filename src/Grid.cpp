#include "headers/Grid.h"
#include "headers/Tetromino.h"

// Constructs a new Grid object, initializing OpenGL buffers for rendering.
Grid::Grid()
{
	// Generate and bind OpenGL buffers for rendering the grid.
	glGenBuffers(1, &VBO);
	glGenVertexArrays(1, &VAO);

	// Set up the vertex array and buffer for rendering the grid.
	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);

	// Allocate enough GPU memory for six vertices per grid cell.
	// GL_DYNAMIC_DRAW allows the vertex data to be updated frequently.
	glBufferData(GL_ARRAY_BUFFER, sizeof(Vertex) * 6 * ROWS * COLS, nullptr, GL_DYNAMIC_DRAW);

	// Configure vertex attribute 0 to store the position of each vertex.
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, pos));
	glEnableVertexAttribArray(0);

	// Configure vertex attribute 1 to store the color of each vertex.
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));
	glEnableVertexAttribArray(1);
}

// Cleans up OpenGL resources associated with the grid.
Grid::~Grid()
{
	// Delete the OpenGL buffers to free GPU resources.
	glDeleteBuffers(1, &VBO);
	glDeleteVertexArrays(1, &VAO);
}

// Clears the grid by setting all cells to empty (ID 0).
void Grid::clear()
{
	cells.fill(0);
}

// Checks if the specified row and column are within the grid boundaries.
bool Grid::isInside(int r, int c) const
{
	return r >= 0 && r < ROWS && c >= 0 && c < COLS;
}

// Checks if the specified cell is empty (ID 0) and within the grid boundaries.
bool Grid::isEmpty(int r, int c) const
{
	return isInside(r, c) && (*this)(r, c) == 0;
}

// Draws the grid and its contents using the provided shader and screen dimensions.
void Grid::draw(const Shader& shader, const GridCells& gridCells, int screenWidth, int screenHeight)
{
	// If the screen dimensions are zero, skip rendering to avoid division by zero errors.
	if (screenWidth == 0 || screenHeight == 0)
		return;

	// Clear the vertices vector to prepare for new vertex data.
	vertices.clear();

	// Iterate through each cell in the grid to generate vertex data for rendering.
	for (int r = 0; r < ROWS; ++r)
	{
		for (int c = 0; c < COLS; ++c)
		{
			// Calculate the normalized position of the cell in OpenGL coordinates.
			float x = -1.0f + c * CELL_WIDTH + PAD;
			float y = 1.0f - (r + 1) * CELL_HEIGHT + PAD;

			// Get the ID of the Tetromino occupying the cell to determine its color.
			int id = gridCells[r * COLS + c];

			// Use the ID to select the appropriate color from the COLORS array.
			const glm::vec3& color = (id >= 0 && id < static_cast<int>(COLORS.size()))
				? COLORS[id]
				: COLORS[0];

			// Generate two triangles to represent the current grid cell.
			// Padding creates a small gap between neighboring cells.
			addQuad(vertices, x, y, CELL_WIDTH - PAD * 2, CELL_HEIGHT - PAD * 2, color);
		}
	}

	// Calculate the x-axis scaling factor to maintain the correct aspect ratio based on the screen dimensions.
	float xScale = (CELL_HEIGHT / CELL_WIDTH) * (static_cast<float>(screenHeight) / screenWidth);

	// Bind the Vertex Array Object and Vertex Buffer Object for rendering.
	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);

	// Update the vertex buffer with the new vertex data for the grid.
	glBufferSubData(GL_ARRAY_BUFFER, 0, vertices.size()*sizeof(Vertex),vertices.data());

	// Use the provided shader program for rendering and set the x-axis scaling uniform.
	shader.use();
	shader.setFloat("xScale", xScale);

	// Draw the grid using the updated vertex data.
	glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(vertices.size()));
}

// Locks the specified Tetromino piece into the grid, marking its occupied cells with the piece's ID.
void Grid::lockPiece(const Tetromino& piece)
{
	// Get the shape of the Tetromino piece to determine which cells it occupies.
	const Shape& shape = piece.getShape();

	// Iterate through the 4x4 shape of the Tetromino to lock its occupied cells into the grid.
	for (int r = 0; r < 4; ++r)
	{
		for (int c = 0; c < 4; ++c)
		{
			// Get the ID of the Tetromino occupying the current cell in the shape.
			int id = shape[r][c];

			// Skip empty cells.
			if (id == 0)
				continue;

			// Convert piece-relative coordinates to grid coordinates.
			int gridRow = piece.getRow() + r;
			int gridCol = piece.getCol() + c;

			// Only lock the cell if it is inside the grid boundaries.
			if (isInside(gridRow, gridCol))
				cells[gridRow * COLS + gridCol] = id;
		}
	}
}

// Clears any full rows in the grid, shifting down the rows above and updating the score accordingly.
void Grid::clearFullRows()
{
	// Iterate from the bottom row to the top row to check for full rows.
	for (int r = ROWS - 1; r >= 0; --r)
	{
		// Assume the row is full until proven otherwise.
		bool isFull = true;

		// Check each cell in the current row to see if it is occupied.
		for (int c = 0; c < COLS; ++c)
		{
			// If any cell is empty, the row is not full.
			if (cells[r * COLS + c] == 0)
			{
				isFull = false;
				break;
			}
		}

		// If the row is full, shift all rows above it down by one and clear the top row.
		if (isFull)
		{
			// Shift all rows above the full row down by one.
			for (int rowToMove = r; rowToMove > 0; --rowToMove)
			{
				for (int c = 0; c < COLS; ++c)
				{
					cells[rowToMove * COLS + c] = cells[(rowToMove - 1) * COLS + c];
				}
			}

			// Clear the top row after shifting down.
			for (int c = 0; c < COLS; ++c)
			{
				cells[c] = 0;
			}

			// After clearing a row, check the same row index again since rows have shifted down.
			r++;

			// Update the score for clearing a row. Each cleared row adds 10 points.
			score += 10;
		}
	}
}
