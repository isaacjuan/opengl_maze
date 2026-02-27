#version 330 core
layout (location = 0) in vec3 aPos;

layout(location = 3) in mat4 aInstanceMatrix;

uniform mat4 lightSpaceMatrix;
uniform mat4 model;
uniform bool useInstancing;

void main()
{
    mat4 currentModel = useInstancing ? aInstanceMatrix : model;
    
    gl_Position = lightSpaceMatrix * currentModel * vec4(aPos, 1.0);
}
