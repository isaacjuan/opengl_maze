#pragma once

#include <GL/glew.h>
#include <vector>
#include <glm/glm.hpp>

class Minimap
{
public:
    Minimap(int screenWidth, int screenHeight);
    ~Minimap();
    
    void Draw(glm::vec3 cameraPosition, float cameraYaw, const std::vector<std::vector<int>>& layout);
    void SetVisible(bool visible) { isVisible = visible; }
    bool IsVisible() const { return isVisible; }
    void ToggleVisible() { isVisible = !isVisible; }
    
private:
    GLuint VAO, VBO;
    GLuint shaderProgram;
    int screenWidth, screenHeight;
    bool isVisible;
    
    void setupBuffers();
    void createShader();
    void drawQuad(float x, float y, float width, float height, glm::vec3 color);
};
