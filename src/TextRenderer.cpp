#include "headers/TextRenderer.h"

#include <iostream>
#include <cstddef>
#include <limits>

TextRenderer::~TextRenderer()
{
    shutdown();
}

bool TextRenderer::init(const std::string& fontPath, unsigned int fontSize)
{
    if (initialized || ft || face || VAO || VBO)
        shutdown();

    if (fontSize == 0)
    {
        std::cerr << "ERROR::TEXT: Font size cannot be zero\n";
        return false;
    }

    if (FT_Init_FreeType(&ft))
    {
        std::cerr << "ERROR::FREETYPE: Could not initialize FreeType\n";
        return false;
    }

    if (FT_New_Face(ft, fontPath.c_str(), 0, &face))
    {
        std::cerr << "ERROR::FREETYPE: Failed to load font: "
            << fontPath << '\n';

        shutdown();
        return false;
    }

    if (FT_Set_Pixel_Sizes(face, 0, fontSize))
    {
        std::cerr << "ERROR::FREETYPE: Failed to set pixel size\n";

        shutdown();
        return false;
    }

    // Uses your existing Shader constructor.
    shader = Shader(
        RESOURCES_PATH "shaders/text.vert",
        RESOURCES_PATH "shaders/text.frag"
    );

    if (!initBuffers())
    {
        shutdown();
        return false;
    }

    shader.use();
    shader.setInt("text", 0);

    shader.use();

    std::cout << "Projection location: "
        << glGetUniformLocation(shader.ID, "projection") << '\n';

    std::cout << "Text color location: "
        << glGetUniformLocation(shader.ID, "textColor") << '\n';

    std::cout << "Texture location: "
        << glGetUniformLocation(shader.ID, "text") << '\n';

    initialized = true;
    return true;
}

bool TextRenderer::initBuffers()
{
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    if (VAO == 0 || VBO == 0)
        return false;

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, nullptr, GL_DYNAMIC_DRAW);

    glEnableVertexAttribArray(0);

    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), nullptr);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    return true;
}

void TextRenderer::setProjection(float screenWidth, float screenHeight)
{
    if (!initialized)
        return;

    if (screenWidth <= 0.0f || screenHeight <= 0.0f)
        return;

    glm::mat4 projection = glm::ortho(
        0.0f,
        screenWidth,
        screenHeight,
        0.0f
    );

    shader.use();
    shader.setMat4("projection", projection);
}

bool TextRenderer::loadCharacter(uint32_t codepoint)
{
    if (!face)
        return false;

    if (characters.find(codepoint) != characters.end())
        return true;

    if (!FT_Get_Char_Index(face, codepoint))
    {
        std::cerr << "WARNING::TEXT: Font does not contain codepoint U+"
            << std::hex << codepoint << std::dec << '\n';
        return false;
    }

    if (FT_Load_Char(face, codepoint, FT_LOAD_RENDER))
    {
        std::cerr << "WARNING::FREETYPE: Failed to load glyph U+"
            << std::hex << codepoint << std::dec << '\n';
        return false;
    }

    const FT_Bitmap& bitmap = face->glyph->bitmap;

    Character character;

    character.size = glm::ivec2(static_cast<int>(bitmap.width), static_cast<int>(bitmap.rows));

    character.bearing = glm::ivec2(face->glyph->bitmap_left, face->glyph->bitmap_top);

    character.advance = static_cast<GLuint>(face->glyph->advance.x);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    if (bitmap.width > 0 && bitmap.rows > 0)
    {
        if (bitmap.pixel_mode != FT_PIXEL_MODE_GRAY)
        {
            std::cerr << "WARNING::TEXT: Unsupported FreeType bitmap mode\n";
            return false;
        }

        glGenTextures(1, &character.textureId);
        glBindTexture(GL_TEXTURE_2D, character.textureId);

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, bitmap.width, bitmap.rows, 0, GL_RED, GL_UNSIGNED_BYTE, nullptr);

        // Copy rows individually to handle negative pitch
        // and avoid assuming tightly packed source data.
        std::vector<unsigned char> pixels(static_cast<size_t>(bitmap.width) * bitmap.rows);

        const int pitch = bitmap.pitch;

        for (unsigned int row = 0; row < bitmap.rows; ++row)
        {
            const unsigned char* sourceRow;

            if (pitch >= 0)
            {
                sourceRow = bitmap.buffer + row * pitch;
            }
            else
            {
                sourceRow = bitmap.buffer + (bitmap.rows - 1 - row) * (-pitch);
            }

            std::copy_n(sourceRow, bitmap.width, pixels.data() + row * bitmap.width);
        }

        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, bitmap.width, bitmap.rows, GL_RED, GL_UNSIGNED_BYTE, pixels.data());

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    }

    glBindTexture(GL_TEXTURE_2D, 0);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

    characters.emplace(codepoint, character);

    return true;
}

void TextRenderer::renderText(const std::string_view text, float x, float y, float scale, const glm::vec3& color)
{
    if (!initialized || scale <= 0.0f)
        return;

    std::vector<uint32_t> codepoints;

    if (!decodeUTF8(text, codepoints))
    {
        std::cerr << "WARNING::TEXT: Invalid UTF-8 string\n";
        return;
    }

    // Save relevant OpenGL state.
    GLint previousProgram = 0;
    GLint previousVAO = 0;
    GLint previousArrayBuffer = 0;
    GLint previousActiveTexture = 0;
    GLint previousTexture = 0;
    GLint previousUnpackAlignment = 4;

    const GLboolean wasBlendEnabled = glIsEnabled(GL_BLEND);
    const GLboolean wasDepthEnabled = glIsEnabled(GL_DEPTH_TEST);

    glGetIntegerv(GL_CURRENT_PROGRAM, &previousProgram);
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &previousVAO);
    glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &previousArrayBuffer);
    glGetIntegerv(GL_ACTIVE_TEXTURE, &previousActiveTexture);
    glGetIntegerv(GL_UNPACK_ALIGNMENT, &previousUnpackAlignment);

    glActiveTexture(GL_TEXTURE0);
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &previousTexture);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glDisable(GL_DEPTH_TEST);

    shader.use();
    shader.setVec3("textColor", color);
    shader.setInt("text", 0);

    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(VAO);

    for (uint32_t codepoint : codepoints)
    {
        if (!loadCharacter(codepoint))
        {
            // Advance over unsupported glyphs using a fallback width.
            x += 10.0f * scale;
            continue;
        }

        const Character& character = characters.at(codepoint);

        //std::cout << "Rendering codepoint: " << codepoint
        //    << ", texture: " << character.textureId
        //    << ", size: " << character.size.x
        //    << "x" << character.size.y << '\n';

        const float xpos = x + character.bearing.x * scale;

        const float ypos = y - character.bearing.y * scale;

        const float width = character.size.x * scale;

        const float height = character.size.y * scale;

        if (character.textureId != 0)
        {
            const float vertices[6][4] =
            {
                { xpos,         ypos + height, 0.0f, 1.0f },
                { xpos,         ypos,          0.0f, 0.0f },
                { xpos + width, ypos,          1.0f, 0.0f },

                { xpos,         ypos + height, 0.0f, 1.0f },
                { xpos + width, ypos,          1.0f, 0.0f },
                { xpos + width, ypos + height, 1.0f, 1.0f }
            };

            glBindTexture(GL_TEXTURE_2D, character.textureId);

            glBindBuffer(GL_ARRAY_BUFFER, VBO);

            glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);

            glDrawArrays(GL_TRIANGLES, 0, 6);
        }

        // FreeType advance is in 1/64 pixel units.
        x += (character.advance >> 6) * scale;
    }

    // Restore OpenGL state.
    glBindVertexArray(previousVAO);
    glBindBuffer(GL_ARRAY_BUFFER, previousArrayBuffer);

    glBindTexture(GL_TEXTURE_2D, previousTexture);
    glActiveTexture(previousActiveTexture);

    glPixelStorei(GL_UNPACK_ALIGNMENT, previousUnpackAlignment);

    glUseProgram(previousProgram);

    if (wasBlendEnabled)
        glEnable(GL_BLEND);
    else
        glDisable(GL_BLEND);

    if (wasDepthEnabled)
        glEnable(GL_DEPTH_TEST);
    else
        glDisable(GL_DEPTH_TEST);
}

bool TextRenderer::decodeUTF8(const std::string_view& str,std::vector<uint32_t>& codepoints)
{
    codepoints.clear();

    size_t i = 0;

    while (i < str.size())
    {
        const unsigned char c = static_cast<unsigned char>(str[i]);

        uint32_t codepoint = 0;
        size_t length = 0;

        if (c <= 0x7F)
        {
            codepoint = c;
            length = 1;
        }
        else if ((c & 0xE0) == 0xC0)
        {
            codepoint = c & 0x1F;
            length = 2;
        }
        else if ((c & 0xF0) == 0xE0)
        {
            codepoint = c & 0x0F;
            length = 3;
        }
        else if ((c & 0xF8) == 0xF0)
        {
            codepoint = c & 0x07;
            length = 4;
        }
        else
        {
            return false;
        }

        if (i + length > str.size())
            return false;

        for (size_t j = 1; j < length; ++j)
        {
            const unsigned char continuation = static_cast<unsigned char>(str[i + j]);

            if ((continuation & 0xC0) != 0x80)
                return false;

            codepoint = (codepoint << 6) | (continuation & 0x3F);
        }

        // Reject overlong encodings, surrogates and invalid scalars.
        if ((length == 2 && codepoint < 0x80) ||
            (length == 3 && codepoint < 0x800) ||
            (length == 4 && codepoint < 0x10000) ||
            (codepoint >= 0xD800 && codepoint <= 0xDFFF) ||
            codepoint > 0x10FFFF)
        {
            return false;
        }

        codepoints.push_back(codepoint);
        i += length;
    }

    return true;
}

void TextRenderer::shutdown()
{
    // This function must run while the OpenGL context is current.

    for (auto& [codepoint, character] : characters)
    {
        if (character.textureId != 0)
        {
            glDeleteTextures(1, &character.textureId);
            character.textureId = 0;
        }
    }

    characters.clear();

    if (VBO != 0)
    {
        glDeleteBuffers(1, &VBO);
        VBO = 0;
    }

    if (VAO != 0)
    {
        glDeleteVertexArrays(1, &VAO);
        VAO = 0;
    }

    if (face)
    {
        FT_Done_Face(face);
        face = nullptr;
    }

    if (ft)
    {
        FT_Done_FreeType(ft);
        ft = nullptr;
    }

    initialized = false;
}
