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
    vec4 uMoonColor;
    vec4 uFog;
};

in vec3 vRay;
out vec4 FragColor;

float Hash(vec3 p)
{
    p = fract(p * 0.3183099 + 0.1);
    p *= 17.0;
    return fract(p.x * p.y * p.z * (p.x + p.y + p.z));
}

void main()
{
    vec3 dir = normalize(vRay);

    float up = smoothstep(0.0, 0.5, max(dir.y, 0.0));
    vec3 color = mix(uHorizonColor.rgb, uZenithColor.rgb, up);

    float toSun = dot(dir, uSunDir.xyz);
    float disc = smoothstep(0.9995, 0.9998, toSun);
    float glow = pow(max(toSun, 0.0), 8.0) * 0.4;
    color += uSunColor.rgb * (disc + glow);

    float night = 1.0 - smoothstep(-0.1, 0.1, uSunDir.y);
    float aboveHorizon = smoothstep(0.0, 0.1, dir.y);

    // Start
    vec3 cell = floor(dir * 300.0);
    float star = step(0.997, Hash(cell));
    color += vec3(star) * night * aboveHorizon;

    // Moon
    float toMoon = dot(dir, -uSunDir.xyz);
    float moonDisc = smoothstep(0.9990, 0.9993, toMoon);
    float moonGlow = pow(max(toMoon, 0.0), 32.0) * 0.5;
    color += vec3(0.9, 0.92, 1.0) * moonDisc * night;
    color += uMoonColor.rgb * moonGlow;

    FragColor = vec4(color, 1.0);
}