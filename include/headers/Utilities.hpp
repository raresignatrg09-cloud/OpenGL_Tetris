#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <vector>

struct Vertex
{
	glm::vec2 pos;
	glm::vec3 color;
};

static void addQuad(std::vector<Vertex>& vertices,float x, float y, float w, float h, const glm::vec3& color)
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

static constexpr float TARGET_FPS = 60.0;
static constexpr float FRAME_TIME = 1.0 / TARGET_FPS;
static constexpr float FALL_SPEED = 0.5f;

constexpr int COLS = 10;
constexpr int ROWS = 20;

static constexpr float CELL_WIDTH = 2.0f / COLS;
static constexpr float CELL_HEIGHT = 2.0f / ROWS;
static constexpr float PAD = 0.005f;

static glm::vec4 fromRGBAtoFloat(int r, int g, int b, int a)
{
	return glm::vec4(r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f);
}