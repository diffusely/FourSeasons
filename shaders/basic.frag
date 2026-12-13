#version 330 core

in vec3 vColor;
in vec2 vUV;

uniform sampler2D uTexture;
uniform sampler2D uSnow;
uniform float uSnowAmount;
out vec4 FragColor;

void main()
{
    vec4 grass = texture(uTexture, vUV);
    vec4 snow = texture(uSnow, vUV);
    FragColor = mix(grass, snow, uSnowAmount);
}
