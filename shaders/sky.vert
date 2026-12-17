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

out vec3 vRay;

void main()
{
    vec2 pos = vec2((gl_VertexID << 1) & 2, gl_VertexID & 2) * 2.0 - 1.0;

    vec4 ray = inverse(uProjection * mat4(mat3(uView))) * vec4(pos, 1.0, 1.0);
    vRay = ray.xyz / ray.w;

    gl_Position = vec4(pos, 1.0, 1.0);
}
