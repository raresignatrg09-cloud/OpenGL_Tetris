#include "headers/Tetromino.h"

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

Tetromino::Tetromino(Type type, int x, int y)
	:type(type),
	 row(y),
	 col(x),
	 shape(SHAPES[static_cast<int>(type)])
{}

void Tetromino::rotate()
{
	if (type == Type::O)
		return;

	Shape rotated{};

	for (int r = 0; r < 4; ++r)
	{
		for (int c = 0; c < 4; ++c)
		{
			rotated[c][3 - r] = shape[r][c];
		}
	}

	int minCol = 4;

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

	Shape normalized{};

	for (int r = 0; r < 4; ++r)
	{
		for (int c = 0; c < 4; ++c)
		{
			if (c - minCol >= 0)
				normalized[r][c - minCol] = rotated[r][c];

		}
	}

	Shape oldShape = shape;
	shape = normalized;

	if (!canRotate(Grid(), 0, 0))
	{
		shape = oldShape; 
		return;
	}
}

bool Tetromino::canRotate(const Grid& grid, int dRow, int dCol) const
{
	Shape rotated{};

	for (int r = 0; r < 4; ++r)
	{
		for (int c = 0; c < 4; ++c)
		{
			rotated[c][3 - r] = shape[r][c];
		}
	}

	for (int r = 0; r < 4; ++r)
	{
		for (int c = 0; c < 4; ++c)
		{
			if (rotated[r][c] == 0)
				continue;

			int newRow = row + r + dRow;
			int newCol = col + c + dCol;

			if (!grid.isInside(newRow, newCol))
				return false;
			if (!grid.isEmpty(newRow, newCol))
				return false;
		}
	}

	return true;
}

bool Tetromino::move(const Grid& grid, int dRow, int dCol)
{
	for (int r = 0; r < 4; ++r)
	{
		for (int c = 0; c < 4; ++c)
		{
			if (shape[r][c] == 0)
				continue;

			int newRow = row + r + dRow;
			int newCol = col + c + dCol;

			if (!grid.isInside(newRow, newCol))
				return false;

			if(!grid.isEmpty(newRow, newCol))
				return false;
		}
	}

	row += dRow;
	col += dCol;

	return true;
}
