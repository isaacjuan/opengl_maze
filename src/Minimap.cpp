#include "Minimap.h"
#include <iostream>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Simple 2D shader sources
const char* minimapVertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec2 aPos;

uniform mat4 projection;

void main()
{
    gl_Position = projection * vec4(aPos, 0.0, 1.0);
}
)";

const char* minimapFragmentShaderSource = R"(
#version 330 core
out vec4 FragColor;

uniform vec3 color;

void main()
{
    FragColor = vec4(color, 0.8);
}
)";

Minimap::Minimap(int screenWidth, int screenHeight)
    : screenWidth(screenWidth), screenHeight(screenHeight), isVisible(true)
{
    setupBuffers();
    createShader();
}

Minimap::~Minimap()
{
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);
}

void Minimap::setupBuffers()
{
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    
    // Reserve space for a quad (2 triangles = 6 vertices)
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 12, nullptr, GL_DYNAMIC_DRAW);
    
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Minimap::createShader()
{
    // Compile vertex shader
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &minimapVertexShaderSource, NULL);
    glCompileShader(vertexShader);
    
    // Check for errors
    GLint success;
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "Minimap vertex shader compilation failed:\n" << infoLog << std::endl;
    }
    
    // Compile fragment shader
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &minimapFragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cout << "Minimap fragment shader compilation failed:\n" << infoLog << std::endl;
    }
    
    // Link shader program
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "Minimap shader program linking failed:\n" << infoLog << std::endl;
    }
    
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

void Minimap::drawQuad(float x, float y, float width, float height, glm::vec3 color)
{
    // Convert screen coordinates to NDC (-1 to 1)
    float left = (x / screenWidth) * 2.0f - 1.0f;
    float right = ((x + width) / screenWidth) * 2.0f - 1.0f;
    float top = 1.0f - (y / screenHeight) * 2.0f;
    float bottom = 1.0f - ((y + height) / screenHeight) * 2.0f;
    
    float vertices[] = {
        left, top,
        right, top,
        right, bottom,
        
        left, top,
        right, bottom,
        left, bottom
    };
    
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    
    glUseProgram(shaderProgram);
    glUniform3f(glGetUniformLocation(shaderProgram, "color"), color.r, color.g, color.b);
    
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}

void Minimap::Draw(glm::vec3 cameraPosition, float cameraYaw, const std::vector<std::vector<int>>& layout)
{
    if (!isVisible) {
        return;
    }
    
    // Disable depth test for 2D overlay
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    glUseProgram(shaderProgram);
    
    // Set identity matrix for projection (using NDC directly)
    glm::mat4 projection = glm::mat4(1.0f);
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "projection"), 1, GL_FALSE, &projection[0][0]);
    
    // Minimap configuration
    float mapSize = 200.0f;
    float mapX = screenWidth - mapSize - 20.0f;
    float mapY = 20.0f;
    float cellSize = mapSize / layout.size();
    
    // Draw background
    drawQuad(mapX - 5, mapY - 5, mapSize + 10, mapSize + 10, glm::vec3(0.0f, 0.0f, 0.0f));
    
    // Draw maze layout
    for (size_t z = 0; z < layout.size(); ++z) {
        for (size_t x = 0; x < layout[z].size(); ++x) {
            float cellX = mapX + x * cellSize;
            float cellY = mapY + z * cellSize;
            
            if (layout[z][x] == 1) {
                // Wall - dark gray
                drawQuad(cellX, cellY, cellSize, cellSize, glm::vec3(0.3f, 0.3f, 0.3f));
            } else {
                // Path - light color
                drawQuad(cellX, cellY, cellSize, cellSize, glm::vec3(0.8f, 0.8f, 0.8f));
            }
        }
    }
    
    // Draw camera position
    float gridX = cameraPosition.x / 2.0f;
    float gridZ = cameraPosition.z / 2.0f;
    float playerX = mapX + gridX * cellSize;
    float playerY = mapY + gridZ * cellSize;
    float playerSize = cellSize * 0.5f;
    
    // Draw player as red circle (approximated with square)
    drawQuad(playerX - playerSize/2, playerY - playerSize/2, playerSize, playerSize, glm::vec3(1.0f, 0.0f, 0.0f));
    
    // Draw direction indicator
    float dirLength = cellSize * 0.8f;
    float dirX = cos(glm::radians(cameraYaw)) * dirLength;
    float dirY = sin(glm::radians(cameraYaw)) * dirLength;
    
    // Draw as a small line (using thin rectangle)
    float lineWidth = 2.0f;
    drawQuad(playerX, playerY, dirX, lineWidth, glm::vec3(1.0f, 1.0f, 0.0f));
    
    // Re-enable depth test
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
}
