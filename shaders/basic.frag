#version 330 core

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;
in vec4 FragPosLightSpace;

out vec4 FragColor;

uniform sampler2D texture1;
uniform sampler2D shadowMap;
uniform bool hasTexture;
uniform bool shadowsEnabled;
uniform vec3 lightPos;
uniform vec3 viewPos;
uniform vec3 lightColor;
uniform float sunElevation;
uniform float materialAlpha;
uniform bool wireframeMode;

// Parámetros configurables de iluminación ambiental
uniform float ambientBaseStrength;
uniform float ambientSunBoost;
uniform float skyLightBase;
uniform float skyLightSunBoost;
uniform float groundLightStrength;
uniform float aoMin;
uniform float aoMax;
uniform float shadowStrength;

// Pre-calculated environment colors from CPU
uniform vec3 envAmbientColor; // Includes strength
uniform vec3 envSkyColor;     // Includes strength
uniform vec3 envGroundColor;  // Includes strength

uniform vec2 texScaleUniform; // For non-instanced meshes
uniform vec3 objectColor;     // Color for non-textured objects (wireframes, etc)

float ShadowCalculation(vec4 fragPosLightSpace, vec3 normal, vec3 lightDir)
{
    if (!shadowsEnabled) {
        return 0.0;
    }
    
    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    projCoords = projCoords * 0.5 + 0.5;
    
    float closestDepth = texture(shadowMap, projCoords.xy).r;
    float currentDepth = projCoords.z;
    
    float bias = max(0.005 * (1.0 - dot(normal, lightDir)), 0.001);
    
    float shadow = 0.0;
    vec2 texelSize = 1.0 / textureSize(shadowMap, 0);
    for(int x = -1; x <= 1; ++x)
    {
        for(int y = -1; y <= 1; ++y)
        {
            float pcfDepth = texture(shadowMap, projCoords.xy + vec2(x, y) * texelSize).r;
            shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;
        }
    }
    shadow /= 9.0;
    
    if(projCoords.z > 1.0)
        shadow = 0.0;
    
    return shadow;
}

void main()
{
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    vec3 viewDir = normalize(viewPos - FragPos);
    
    // Simplified main shading
    float skyFactor = norm.z * 0.5 + 0.5;
    vec3 skyLight = skyFactor * envSkyColor;
    
    float groundFactor = max(-norm.z, 0.0);
    vec3 groundLight = groundFactor * envGroundColor;
    
    float ao = aoMin + (aoMax - aoMin) * (norm.z * 0.5 + 0.5);
    
    vec3 ambient = (envAmbientColor + skyLight + groundLight) * ao;
    
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor;
    
    float specularStrength = 0.4;
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    vec3 specular = specularStrength * spec * lightColor;
    
    float shadow = ShadowCalculation(FragPosLightSpace, norm, lightDir);
    
    // Use texture IF present, otherwise use objectColor
    vec3 baseColor = hasTexture ? texture(texture1, TexCoord).rgb : objectColor;
    
    vec3 result = (ambient + (1.0 - shadow * shadowStrength) * (diffuse + specular)) * baseColor;
    
    result = pow(result, vec3(0.95));
    
    float finalAlpha = wireframeMode ? 1.0 : max(materialAlpha, 0.001);
    FragColor = vec4(result, finalAlpha);
}
