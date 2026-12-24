#version 330 core
#include "frame.glsl"

in vec3 vWorldPos;
in vec3 vNormal;
in float vSeabed;

out vec4 FragColor;

void main()
{
    vec3 normal = normalize(vNormal);
    vec3 sunDir = uSunDir.xyz;
    vec3 viewDir = normalize(uCameraPos.xyz - vWorldPos);

    // Lighting, same as the terrain
    vec3 waterColor = pow(vec3(0.02, 0.15, 0.22), vec3(2.2));
    float diffuse = max(dot(normal, sunDir), 0.0);
    float moonDiffuse = max(dot(normal, -sunDir), 0.0);
    vec3 light = uSunColor.a + diffuse * uSunColor.rgb + moonDiffuse * uMoonColor.rgb;
    vec3 color = waterColor * light;

    // Sky reflection
    vec3 reflected = reflect(-viewDir, normal);
    float up = smoothstep(0.0, 0.5, max(reflected.y, 0.0));
    vec3 sky = mix(uHorizonColor.rgb, uZenithColor.rgb, up);

    // Fresnel: looking down shows the water, looking far shows the reflection
    float fresnel = pow(1.0 - max(dot(normal, viewDir), 0.0), 5.0);
    color = mix(color, sky, fresnel);

    // Sun glint: sharp and bright
    vec3 halfDir = normalize(sunDir + viewDir);
    float specular = pow(max(dot(normal, halfDir), 0.0), 128.0);
    color += specular * uSunColor.rgb;

    // More transparent when looking down
    float alpha = mix(0.6, 1.0, fresnel);
    float depth = vWorldPos.y - vSeabed;
    float foam = 1.0 - smoothstep(0.0, 0.6, depth);

    color = mix(color, vec3(1.0) * light, foam);
    alpha = mix(alpha, 1.0, foam);

    // Fog
    float distance = length(uCameraPos.xyz - vWorldPos);
    float fogAmount = 1.0 - exp(-distance * uFog.x);
    color = mix(color, uHorizonColor.rgb, fogAmount);
    alpha = mix(alpha, 1.0, fogAmount);

    FragColor = vec4(color, alpha);
}