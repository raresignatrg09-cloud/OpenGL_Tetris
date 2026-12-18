#version 330 core

// Receives the interpolated color from the vertex shader.
in vec3 vColor;

// Output color of the current fragment (pixel).
out vec4 FragColor;

void main()
{
    // Convert RGB into RGBA.
    // Alpha is set to 1.0, meaning completely opaque.
    FragColor = vec4(vColor, 1.0);
}
