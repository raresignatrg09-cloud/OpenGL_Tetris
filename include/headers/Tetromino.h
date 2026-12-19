#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <array>

#include "Grid.h"

// Represents a Tetromino piece in the Tetris game.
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

// Represents the shape of a Tetromino as a 4x4 grid of integers.
using Shape = std::array<std::array<int, 4>, 4>;

class Tetromino
{
public:
	// Constructs a Tetromino of the specified type at the given grid coordinates (x, y).
	Tetromino(Type type, int x, int y);

	// Rotates the Tetromino 90 degrees clockwise, if possible.
	void rotate();

	// Checks if the Tetromino can rotate within the grid boundaries and without colliding with existing pieces.
	bool canRotate(const Grid& grid, int dRow, int dCol) const;

	// Moves the Tetromino by the specified row and column offsets, if possible. 
	bool move(const Grid& grid,int dRow, int dCol);

	// Returns the type of the Tetromino.
	Type getType() const { return type; }

	// Returns the current row of the Tetromino in the grid.
	int getRow() const { return row; }

	// Returns the current column of the Tetromino in the grid.
	int getCol() const { return col; }
	
	// Returns the current shape of the Tetromino as a 4x4 grid.
	const Shape& getShape() const { return shape; }

private:
	// The type of the Tetromino.
	Type type;

	// The current row and column of the Tetromino in the grid.
	int row = 0, col = 3;

	// The current shape of the Tetromino as a 4x4 grid.
	Shape shape{};

	// Predefined shapes for each Tetromino type.
	static const std::array<Shape, 7> SHAPES;
};