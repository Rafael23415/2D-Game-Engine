#version 330 core

in vec2 TexCoord;

out vec4 fragColor;

uniform sampler2D m_texture; 

void main()
{
    vec4 texColor = texture(m_texture, TexCoord);

    if(texColor.rgb == vec3(1, 0, 1))
        discard;

    fragColor = texColor;

}