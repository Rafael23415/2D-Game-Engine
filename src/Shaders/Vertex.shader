#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec2 texCoord;

out vec2 TexCoord;

uniform mat4 transform;
uniform vec2 tilling;
uniform vec2 textureSize;
uniform int frame;

void main()
{
    vec2 frameSize = textureSize / tilling;
    vec2 textureOffset = vec2(frameSize.x / textureSize.x * frame, 1 - frameSize.y / textureSize.y);
    
    while (textureOffset.x >= 1)
    {
        textureOffset.x -= 1;
        textureOffset.y -= frameSize.y / textureSize.y;
    }
    
    TexCoord = texCoord / tilling + textureOffset;
    gl_Position = transform * vec4(position, 1.0);
}
