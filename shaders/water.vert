#version 330 core

layout (location = 0) in vec3 aPos;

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

uniform float uTime;

out vec3 vWorldPos;
out vec3 vNormal;

// Wave
float Height(vec2 p)
{
    return sin(p.x * 0.2 + uTime * 1.0) * 0.15
         + sin(p.y * 0.3 + uTime * 1.3) * 0.10
         + sin((p.x + p.y) * 0.5 + uTime * 1.7) * 0.05;
}

void main()
{
    vec2 p = aPos.xz;
    vec3 pos = vec3(p.x, Height(p), p.y);

    // Normal
    float e = 0.1;
    vNormal = normalize(vec3(
        Height(p - vec2(e, 0.0)) - Height(p + vec2(e, 0.0)),
        2.0 * e,
        Height(p - vec2(0.0, e)) - Height(p + vec2(0.0, e))));

    vWorldPos = pos;
    gl_Position = uProjection * uView * vec4(pos, 1.0);
}