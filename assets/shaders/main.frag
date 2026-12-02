#version 330 core

in vec3 outCol;
in vec2 outTex;

out vec4 fragColor;

uniform sampler2D tex;

void main()
{
    fragColor = texture(tex, outTex) * vec4(outCol, 1.0F);
}