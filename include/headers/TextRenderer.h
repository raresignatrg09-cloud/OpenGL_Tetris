#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <ft2build.h>
#include FT_FREETYPE_H

#include <string>
#include <unordered_map>
#include <string_view>
#include <cstdint>

#include "Shader.h"

struct Character 
{
	GLuint textureId = 0;

	glm::ivec2 size{ 0, 0 };
	glm::ivec2 bearing{ 0, 0 };

	GLuint advance = 0;
};

class TextRenderer
{
public:
	TextRenderer() = default;
	~TextRenderer();

	bool init(const std::string& fontPath, unsigned int fontSize);

	void renderText(const std::string_view text, float x, float y, float scale, const glm::vec3& color);

	void setProjection(float screenWidth, float screenHeight);

	void shutdown();

private:
	bool loadCharacter(uint32_t codepoint);
	bool initBuffers();
	static bool decodeUTF8(const std::string_view& str, std::vector<uint32_t>& codepoints);

private:

	FT_Library ft = nullptr;
	FT_Face face = nullptr;

	std::unordered_map<uint32_t, Character> characters;

	Shader shader;

	GLuint VAO = 0, VBO = 0;

	bool initialized = false;
};