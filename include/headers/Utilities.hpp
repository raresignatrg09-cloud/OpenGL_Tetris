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

static glm::vec4 fromRGBAtoFloat(int r, int g, int b, int a)
{
	return glm::vec4(r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f);
}