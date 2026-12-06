#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <array>
#include <vector>

#include "Shader.h"
#include "Utilities.hpp"

class Tetromino;

constexpr int COLS = 10;
constexpr int ROWS = 20;

// Color lookup table: index 0 = empty, 1..7 = Tetromino colors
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

using GridCells = std::array<int, ROWS* COLS>;

class Grid
{
public:
	Grid();
	~Grid();

	Grid(const Grid&) = delete;
	Grid& operator=(const Grid&) = delete;

	void clear();

	int& operator()(int r, int c){return cells[r * COLS + c]; }
	const int& operator()(int r, int c) const { return cells[r * COLS + c]; }

	bool isInside(int r, int c) const;
	bool isEmpty(int r, int c) const;

	void draw(const Shader& shader,const GridCells& gridCells, int screenWidth, int screenHeight);

	const GridCells& getCells() const { return cells; }

	void lockPiece(const Tetromino& piece);

private:
	static constexpr float CELL_WIDTH  = 2.0f / COLS;
	static constexpr float CELL_HEIGHT = 2.0f / ROWS;
	static constexpr float PAD         = 0.005f;

	GridCells cells{};
	std::vector<Vertex> vertices;
	GLuint VBO = 0, VAO = 0;
};