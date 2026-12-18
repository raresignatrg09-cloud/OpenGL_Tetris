#version 330 core

// Vertex position input.
// Each vertex provides an X and Y coordinate.
layout (location = 0) in vec2 aPos;

// Vertex color input.
// Each vertex provides an RGB color.
layout (location = 1) in vec3 aColor;

// Output variable passed to the fragment shader.
// The GPU interpolates this value between vertices.
out vec3 vColor;

// Uniform variable used to scale the X coordinate.
// Its value is shared by all vertices in a draw call.
uniform float xScale;

void main()
{
    // Transform the vertex position into clip space.
    // X is multiplied by xScale, while Y remains unchanged.
    // Z = 0 because this is a 2D renderer.
    // W = 1 because no perspective transformation is needed.
    gl_Position = vec4(aPos.x * xScale,aPos.y,0.0,1.0);

    // Pass the vertex color to the fragment shader.
    vColor = aColor;
}
