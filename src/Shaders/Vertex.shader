#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec2 texCoord;

out vec2 TexCoord;

uniform mat4 transform;
uniform vec2 tilling;

void main()
{
    TexCoord = texCoord / tilling;
    gl_Position = transform * vec4(position, 1.0);
}