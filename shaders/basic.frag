#version 330 core

in vec3 vNormal;
in vec3 vWorldPos;
in vec2 vUV;

uniform sampler2D uTexture;
uniform sampler2D uSnow;
uniform float uSnowAmount;

uniform vec3 uSunDir;
uniform vec3 uSunColor;
uniform vec3 uCameraPos;
uniform float uAmbient;

out vec4 FragColor;

void main()
{
    vec3 grass = texture(uTexture, vUV).rgb;
    vec3 snow = texture(uSnow, vUV).rgb;
    vec3 color = mix(grass, snow, uSnowAmount);

    vec3 normal = normalize(vNormal);
    vec3 viewDir = normalize(uCameraPos - vWorldPos);
    vec3 halfDir = normalize(uSunDir + viewDir);

    float diffuse = max(dot(normal, uSunDir), 0.0);

    float specular = 0.0;
    if (diffuse > 0.0)
        specular = pow(max(dot(normal, halfDir), 0.0), 32.0) * 0.3;

    vec3 light = uAmbient + diffuse * uSunColor;
    FragColor = vec4(color * light + specular * uSunColor, 1.0);
}
