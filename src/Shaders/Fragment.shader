#version 330 core

in vec2 TexCoord;

out vec4 fragColor;

uniform sampler2D m_texture; 

void main()
{
    fragColor = texture(m_texture, TexCoord);
	
	if(fragColor.rgb == vec3(1, 0, 1)) { discard; }
}