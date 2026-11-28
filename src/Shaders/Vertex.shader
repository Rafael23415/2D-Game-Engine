#version 330 core

in vec3 position;
in vec2 texCoord;

out vec2 TextCoord;

uniform mat4 transform;

void main()
{
    TextCoord = texCoord;
    gl_Position = transform * vec4(position, 1.0);
}