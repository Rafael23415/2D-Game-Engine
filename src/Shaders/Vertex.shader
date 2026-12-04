#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec2 texCoord;

out vec2 TexCoord;

uniform vec2 frameSize;
uniform vec2 textureOffset;
uniform mat4 transform;

void main()
{
    TexCoord = texCoord * frameSize + textureOffset;
    gl_Position = transform * vec4(position, 1.0);
}
