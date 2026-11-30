#include "headers/Grid.h"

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

void Grid::draw(Shader& shader, int screenWidth, int screenHeight)
{
	vertices.clear();

	for (int r = 0; r < ROWS; ++r)
	{
		for (int c = 0; c < COLS; ++c)
		{
			float x = -1.0f + c * CELL_WIDTH + PAD;
			float y = 1.0f - (r + 1) * CELL_HEIGHT + PAD;

			int id = (*this)(r, c);
			const glm::vec3& color = (id >= 0 && id < static_cast<int>(COLORS.size()))
				? COLORS[id]
				: COLORS[0];

			addQuad(x, y, CELL_WIDTH - PAD * 2, CELL_HEIGHT - PAD * 2, color);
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

void Grid::addQuad(float x, float y, float w, float h, const glm::vec3 & color)
{
	vertices.insert(vertices.end(), {
		{ { x,     y     }, color },
		{ { x + w, y     }, color },
		{ { x + w, y + h }, color },
		{ { x,     y     }, color },
		{ { x + w, y + h }, color },
		{ { x,     y + h }, color }
	});
}
