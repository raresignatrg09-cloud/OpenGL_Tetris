#version 330 core

layout (location = 0) in vec2 aPos;

uniform float xScale;

void main()
{
    vec2 pos = aPos;
    pos.x *= xScale;

    gl_Position = vec4(pos, 0.0, 1.0);
}