#include "headers/Tetromino.h"
#include <algorithm>

// Defines the initial 4x4 shape matrices for all seven Tetromino types.
// Non-zero values represent occupied cells and determine their colors.
const std::array<Shape, 7> Tetromino::SHAPES = {
	// I
	Shape{{
		{{1, 1, 1, 1}},
		{{0, 0, 0, 0}},
	}},
	// O
	Shape{{
		{{0, 2, 2, 0}},
		{{0, 2, 2, 0}},
	}},
	// T
	Shape{{
		{{3, 3, 3, 0}},
		{{0, 3, 0, 0}},
	}},
	// S
	Shape{{
		{{0, 4, 4, 0}},
		{{4, 4, 0, 0}},
	}},
	// Z
	Shape{{		
		{{5, 5, 0, 0}},
		{{0, 5, 5, 0}},
	}},
	// J
	Shape{{
		{{6, 6, 6, 0}},
		{{6, 0, 0, 0}},
	}},
	// L
	Shape{{
		{{7, 7, 7, 0}},
		{{0, 0, 7, 0}},
	}}
};

// Constructs a Tetromino of the specified type at the given grid coordinates (x, y).
Tetromino::Tetromino(Type type, int x, int y)
	:type(type),
	 row(y),
	 col(x),
	 shape(SHAPES[static_cast<int>(type)])
{}

// Rotates the Tetromino 90 degrees clockwise, if possible.
void Tetromino::rotate()
{
	// The O Tetromino does not change shape when rotated, so we can skip rotation for it.
	if (type == Type::O)
		return;

	// Create a new shape matrix to hold the rotated version of the current shape.
	Shape rotated{};

	// Perform a 90-degree clockwise rotation of the shape matrix.
	for (int r = 0; r < 4; ++r)
	{
		for (int c = 0; c < 4; ++c)
		{
			rotated[c][3 - r] = shape[r][c];
		}
	}

	// Normalize the rotated shape to remove leading empty columns, ensuring it aligns correctly in the grid.
	int minCol = 4;

	// Find the leftmost occupied column in the rotated shape.
	for (int r = 0; r < 4; ++r)
	{
		for (int c = 0; c < 4; ++c)
		{
			if (rotated[r][c] != 0)
			{
				minCol = std::min(minCol, c);
			}
		}
	}

	// Create a new shape matrix that is normalized to the leftmost occupied column.
	Shape normalized{};

	// Copy the rotated shape into the normalized shape, shifting it left by minCol columns.
	for (int r = 0; r < 4; ++r)
	{
		for (int c = 0; c < 4; ++c)
		{
			if (c - minCol >= 0)
				normalized[r][c - minCol] = rotated[r][c];
		}
	}

	// Store the current shape in case we need to revert due to collision or out-of-bounds after rotation.
	Shape oldShape = shape;

	// Update the shape to the normalized rotated version.
	shape = normalized;

	// Check if the rotated piece can be placed in the grid; if not, revert to the original shape.
	if (!canRotate(Grid(), 0, 0))
	{
		shape = oldShape; 
		return;
	}
}

// Checks if the Tetromino can rotate within the grid boundaries and without colliding with existing pieces.
bool Tetromino::canRotate(const Grid& grid, int dRow, int dCol) const
{
	// The O Tetromino does not change shape when rotated, so it can always rotate.
	if (type == Type::O)
		return true;

	// Create a new shape matrix to hold the rotated version of the current shape.
	Shape rotated{};

	// Perform a 90-degree clockwise rotation of the shape matrix.
	for (int r = 0; r < 4; ++r)
	{
		for (int c = 0; c < 4; ++c)
		{
			rotated[c][3 - r] = shape[r][c];
		}
	}

	// Check every occupied cell of the rotated shape.
	for (int r = 0; r < 4; ++r)
	{
		for (int c = 0; c < 4; ++c)
		{
			// Skip empty cells.
			if (rotated[r][c] == 0)
				continue;

			// Calculate the destination coordinates after rotation and offset.
			int newRow = row + r + dRow;
			int newCol = col + c + dCol;

			// Reject the rotation if any cell would be outside the grid.
			if (!grid.isInside(newRow, newCol))
				return false;

			// Reject the rotation if any cell would overlap an occupied cell.
			if (!grid.isEmpty(newRow, newCol))
				return false;
		}
	}

	// All occupied cells can be placed without collisions.
	return true;
}

// Attempts to move the Tetromino in the specified direction.
bool Tetromino::move(const Grid& grid, int dRow, int dCol)
{
	// Check whether every occupied cell can move to its new position.
	for (int r = 0; r < 4; ++r)
	{
		for (int c = 0; c < 4; ++c)
		{
			// Skip empty cells in the shape matrix.
			if (shape[r][c] == 0)
				continue;

			// Calculate the destination coordinates.
			int newRow = row + r + dRow;
			int newCol = col + c + dCol;

			// Prevent movement outside the grid boundaries.
			if (!grid.isInside(newRow, newCol))
				return false;

			// Prevent movement into cells already occupied by other pieces.
			if(!grid.isEmpty(newRow, newCol))
				return false;
		}
	}

	// Apply the movement after all collision checks have passed.
	row += dRow;
	col += dCol;

	return true;
}
