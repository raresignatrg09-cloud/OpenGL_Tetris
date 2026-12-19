#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <array>
#include <vector>

#include "Shader.h"
#include "Utilities.hpp"

// Forward declaration of the Tetromino class.
class Tetromino;

// Color lookup table used to determine the color of each cell.
// Index 0 represents an empty cell, while indices 1-7 represent Tetromino types.
static constexpr std::array<glm::vec3, 8> COLORS = {
	glm::vec3(0.15f, 0.15f, 0.20f), // 0: Empty cell
	glm::vec3(0.00f, 0.80f, 1.00f), // 1: I (Cyan)
	glm::vec3(1.00f, 0.85f, 0.00f), // 2: O (Yellow)
	glm::vec3(0.65f, 0.00f, 1.00f), // 3: T (Purple)
	glm::vec3(0.00f, 0.85f, 0.20f), // 4: S (Green)
	glm::vec3(1.00f, 0.15f, 0.15f), // 5: Z (Red)
	glm::vec3(0.10f, 0.35f, 1.00f), // 6: J (Blue)
	glm::vec3(1.00f, 0.50f, 0.00f)  // 7: L (Orange)
};

// Represents the entire game grid as a one-dimensional array.
// Each element stores the ID of the Tetromino occupying that cell.
using GridCells = std::array<int, ROWS* COLS>;

class Grid
{
public:
	// Constructs a new Grid object, initializing OpenGL buffers for rendering.
	Grid();

	// Cleans up OpenGL resources associated with the grid.
	~Grid();

	// Prevent copying of the Grid object to avoid resource management issues.
	Grid(const Grid&) = delete;
	Grid& operator=(const Grid&) = delete;

	// Clears the grid by setting all cells to empty (ID 0).
	void clear();

	// Provides access to the grid cells using row and column indices.
	int& operator()(int r, int c){return cells[r * COLS + c]; }
	const int& operator()(int r, int c) const { return cells[r * COLS + c]; }

	// Checks if the specified row and column are within the grid boundaries.
	bool isInside(int r, int c) const;

	// Checks if the specified cell is empty (ID 0) and within the grid boundaries.
	bool isEmpty(int r, int c) const;

	// Draws the grid and its contents using the provided shader and screen dimensions.
	void draw(const Shader& shader,const GridCells& gridCells, int screenWidth, int screenHeight);

	// Returns a constant reference to the grid cells for external access.
	const GridCells& getCells() const { return cells; }

	// Returns the current score stored in the grid.
	unsigned int getScore() const { return score; }

	// Sets the score to a new value.
	void setScore(unsigned int newScore) { score = newScore; }

	// Locks the specified Tetromino piece into the grid, marking its occupied cells with the piece's ID.
	void lockPiece(const Tetromino& piece);

	// Clears any full rows in the grid, shifting down the rows above and updating the score accordingly.
	void clearFullRows();

private:
	// The current score of the game, representing the number of cleared rows.
	unsigned int score = 0;

	// The grid cells, stored as a one-dimensional array of integers.
	GridCells cells{};

	// A vector of vertices used for rendering the grid and its contents.
	std::vector<Vertex> vertices;

	// OpenGL Vertex Buffer Object and Vertex Array Object for rendering the grid.
	GLuint VBO = 0, VAO = 0;
};