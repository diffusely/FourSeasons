#version 330 core

in vec2 vUV;

uniform sampler2D uScene;
uniform float uExposure;

out vec4 FragColor;

void main()
{
    vec3 color = texture(uScene, vUV).rgb;

    color = 1.0 - exp(-color * uExposure);
    // Gamma: convert light to monitor values, always the last step
    color = pow(color, vec3(1.0 / 2.2));
    
    FragColor = vec4(color, 1.0);
}