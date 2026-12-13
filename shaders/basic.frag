#version 330 core

in vec3 vColor;
uniform float uBrightness;
out vec4 FragColor;

void main()
{
    FragColor = vec4(vColor * uBrightness, 1.0);
}
