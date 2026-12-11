#include "headers/Grid.h"
#include "headers/Tetromino.h"

#include <iostream>
#include <format>

Grid::Grid()
{
	glGenBuffers(1, &VBO);
	glGenVertexArrays(1, &VAO);

	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(Vertex) * 6 * ROWS * COLS, nullptr, GL_DYNAMIC_DRAW);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, pos));
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));
	glEnableVertexAttribArray(1);
}

Grid::~Grid()
{
	glDeleteBuffers(1, &VBO);
	glDeleteVertexArrays(1, &VAO);
}

void Grid::clear()
{
	cells.fill(0);
}

bool Grid::isInside(int r, int c) const
{
	return r >= 0 && r < ROWS && c >= 0 && c < COLS;
}

bool Grid::isEmpty(int r, int c) const
{
	return isInside(r, c) && (*this)(r, c) == 0;
}

void Grid::draw(const Shader& shader, const GridCells& gridCells, int screenWidth, int screenHeight)
{
	if (screenWidth == 0 || screenHeight == 0)
		return;

	vertices.clear();

	for (int r = 0; r < ROWS; ++r)
	{
		for (int c = 0; c < COLS; ++c)
		{
			float x = -1.0f + c * CELL_WIDTH + PAD;
			float y = 1.0f - (r + 1) * CELL_HEIGHT + PAD;

			int id = gridCells[r * COLS + c];
			const glm::vec3& color = (id >= 0 && id < static_cast<int>(COLORS.size()))
				? COLORS[id]
				: COLORS[0];

			addQuad(vertices, x, y, CELL_WIDTH - PAD * 2, CELL_HEIGHT - PAD * 2, color);
		}
	}

	float xScale = (CELL_HEIGHT / CELL_WIDTH) * (static_cast<float>(screenHeight) / screenWidth);

	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferSubData(GL_ARRAY_BUFFER, 0, vertices.size()*sizeof(Vertex),vertices.data());

	shader.use();
	shader.setFloat("xScale", xScale);
	glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(vertices.size()));
}

void Grid::lockPiece(const Tetromino& piece)
{
	const Shape& shape = piece.getShape();

	for (int r = 0; r < 4; ++r)
	{
		for (int c = 0; c < 4; ++c)
		{
			int id = shape[r][c];

			if (id == 0)
				continue;

			int gridRow = piece.getRow() + r;
			int gridCol = piece.getCol() + c;

			if (isInside(gridRow, gridCol))
				cells[gridRow * COLS + gridCol] = id;
		}
	}
}

void Grid::clearFullRows()
{
	for (int r = ROWS - 1; r >= 0; --r)
	{
		bool isFull = true;

		for (int c = 0; c < COLS; ++c)
		{
			if (cells[r * COLS + c] == 0)
			{
				isFull = false;
				break;
			}
		}
		if (isFull)
		{
			for (int rowToMove = r; rowToMove > 0; --rowToMove)
			{
				for (int c = 0; c < COLS; ++c)
				{
					cells[rowToMove * COLS + c] = cells[(rowToMove - 1) * COLS + c];
				}
			}

			for (int c = 0; c < COLS; ++c)
			{
				cells[c] = 0;
			}

			r++;

			score += 10;

			std::cout <<std::format("Score: {}\n", score);
		}
	}
}
