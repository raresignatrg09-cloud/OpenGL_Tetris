#include "headers/Tetromino.h"

const std::array<Shape, 7> Tetromino::SHAPES = {
	// I
	Shape{{
		{{0, 0, 0, 0}},
		{{1, 1, 1, 1}},
		{{0, 0, 0, 0}},
		{{0, 0, 0, 0}}
	}},
	// O
	Shape{{
		{{0, 0, 0, 0}},
		{{0, 2, 2, 0}},
		{{0, 2, 2, 0}},
		{{0, 0, 0, 0}}
	}},
	// T
	Shape{{
		{{0, 0, 0, 0}},
		{{3, 3, 3, 0}},
		{{0, 3, 0, 0}},
		{{0, 0, 0, 0}}
	}},
	// S
	Shape{{
		{{0, 0, 0, 0}},
		{{0, 4, 4, 0}},
		{{4, 4, 0, 0}},
		{{0, 0, 0, 0}}
	}},
	// Z
	Shape{{		
		{{0, 0, 0, 0}},
		{{5, 5, 0, 0}},
		{{0, 5, 5, 0}},
		{{0, 0, 0, 0}}
	}},
	// J
	Shape{{
		{{0, 0, 0, 0}},
		{{6, 6, 6, 0}},
		{{6, 0, 0, 0}},
		{{0, 0, 0, 0}}
	}},
	// L
	Shape{{
		{{0, 0, 0, 0}},
		{{7, 7, 7, 0}},
		{{0, 0, 7, 0}},
		{{0, 0, 0, 0}}
	}}
};

Tetromino::Tetromino(Type type, int x, int y)
	:
	type(type),
	row(y),
	col(x),
	shape(SHAPES[static_cast<int>(type)])
{}

void Tetromino::rotate()
{
	Shape rotated{};

	for (int r = 0; r < 4; ++r)
	{
		for (int c = 0; c < 4; ++c)
		{
			rotated[c][3 - r] = shape[r][c];
		}
	}

	shape = rotated;
}

bool Tetromino::canRotate(const Grid & grid, int dRow, int dCol) const
{
	return false;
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
