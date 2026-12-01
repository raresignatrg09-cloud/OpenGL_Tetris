#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <array>

#include "Grid.h"

enum class Type :int
{
	I,
	O,
	T,
	S,
	Z,
	J,
	L
};

using Shape = std::array<std::array<int, 4>, 4>;

class Tetromino
{
public:
	Tetromino(Type type, int x, int y);

	void rotate();
	bool canRotate(const Grid& grid, int dRow, int dCol) const;
	bool move(const Grid& grid,int dRow, int dCol);

	Type getType() const { return type; }
	int getRow() const { return row; }
	int getCol() const { return col; }

	const Shape& getShape() const { return shape; }

private:
	Type type;
	int row = 0, col = 3;
	Shape shape{};

	static const std::array<Shape, 7> SHAPES;
};