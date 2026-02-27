#version 330 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoord;
layout(location = 3) in mat4 aInstanceMatrix; // Takes slots 3,4,5,6
layout(location = 7) in vec2 aTexScale;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoord;
out vec4 FragPosLightSpace;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat4 lightSpaceMatrix;
uniform bool useInstancing;

void main()
{
    mat4 currentModel = useInstancing ? aInstanceMatrix : model;
    vec2 currentTexScale = useInstancing ? aTexScale : vec2(1.0, 1.0); // Default scale 1.0 if not instanced (handled by mesh UVs usually)
    
    // Note: If NOT using instancing, Mesh usually has UVs bake-scaled.
    // If using instancing, Mesh has Unit UVs, so we must scale them.
    // But wait, existing code bakes scale into mesh vertices?
    // If I use Unit Cube with baked UVs 0..1, then aTexScale works.
    // If I use old Mesh logic (non-instanced), TexCoord is already scaled.
    // So for non-instance, scale factor is 1.0 (identity).
    
    FragPos = vec3(currentModel * vec4(aPosition, 1.0));
    Normal = mat3(transpose(inverse(currentModel))) * aNormal;
    
    TexCoord = aTexCoord * currentTexScale;
    
    FragPosLightSpace = lightSpaceMatrix * vec4(FragPos, 1.0);
    
    gl_Position = projection * view * vec4(FragPos, 1.0);
}
