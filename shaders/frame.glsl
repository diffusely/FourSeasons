// Shared per-frame data. Must match FrameData.h
layout (std140) uniform Frame
{
    mat4 uView;
    mat4 uProjection;
    vec4 uCameraPos;
    vec4 uSunDir;
    vec4 uSunColor;      // w = ambient
    vec4 uZenithColor;
    vec4 uHorizonColor;
    vec4 uMoonColor;
    vec4 uFog;           // x = density
};