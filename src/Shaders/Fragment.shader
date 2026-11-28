#version 330 core

in vec2 TexCoord;

out vec4 outTexture;

uniform sampler2D m_texture; 

void main()
{
    outTexture = texture(m_texture, TexCoord);
}