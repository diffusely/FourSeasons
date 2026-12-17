#version 330 core

layout (std140) uniform Frame
{
    mat4 uView;
    mat4 uProjection;
    vec4 uCameraPos;
    vec4 uSunDir;
    vec4 uSunColor;
    vec4 uZenithColor;
    vec4 uHorizonColor;
};

in vec3 vRay;
out vec4 FragColor;

void main()
{
    vec3 dir = normalize(vRay);

    float up = smoothstep(0.0, 0.5, max(dir.y, 0.0));
    vec3 color = mix(uHorizonColor.rgb, uZenithColor.rgb, up);

    float toSun = dot(dir, uSunDir.xyz);
    float disc = smoothstep(0.9995, 0.9998, toSun);
    float glow = pow(max(toSun, 0.0), 8.0) * 0.4;
    color += uSunColor.rgb * (disc + glow);

    FragColor = vec4(color, 1.0);
}