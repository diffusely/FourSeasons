#version 330 core

in vec3 vNormal;
in vec3 vWorldPos;
in vec2 vUV;

uniform sampler2D uTexture;
uniform sampler2D uSnow;
uniform float uSnowAmount;
uniform sampler2D uSand;
uniform sampler2D uRock;


out vec4 FragColor;

layout (std140) uniform Frame
{
    mat4 uView;
    mat4 uProjection;
    vec4 uCameraPos;
    vec4 uSunDir;
    vec4 uSunColor;   // w = ambient
    vec4 uZenithColor;
    vec4 uHorizonColor;
};

void main()
{
    vec3 sunDir = uSunDir.xyz;
    vec3 sunColor = uSunColor.rgb;
    float ambient = uSunColor.a;

    vec3 grass = texture(uTexture, vUV).rgb;
    vec3 snow = texture(uSnow, vUV).rgb;
    vec3 sand = texture(uSand, vUV).rgb;
    vec3 rock = texture(uRock, vUV).rgb;

    vec3 normal = normalize(vNormal);
    float height = vWorldPos.y;
    float steepness = 1.0 - normal.y;

    float grassAmount = smoothstep(0.5, 1.5, height);
    float rockAmount = smoothstep(0.12, 0.22, steepness);

    vec3 color = mix(sand, grass, grassAmount);
    color = mix(color, rock, rockAmount);
    color = mix(color, snow, uSnowAmount * (1.0 - rockAmount * 0.7));

    vec3 viewDir = normalize(uCameraPos.xyz - vWorldPos);
    vec3 halfDir = normalize(sunDir + viewDir);

    float diffuse = max(dot(normal, sunDir), 0.0);

    float specular = 0.0;
    if (diffuse > 0.0)
        specular = pow(max(dot(normal, halfDir), 0.0), 32.0) * 0.05;

    vec3 light = ambient + diffuse * sunColor;
    FragColor = vec4(color * light + specular * sunColor, 1.0);
}
