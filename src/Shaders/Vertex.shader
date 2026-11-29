#version 330 core

in vec3 position;
in vec2 texCoord;

out vec2 TexCoord;

uniform mat4 transform;

void main()
{
    TexCoord = texCoord;
    gl_Position = transform * vec4(position, 1.0);
}