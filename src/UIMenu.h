#ifndef UI_MENU_H
#define UI_MENU_H

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include "Shader.h"
#include <vector>
#include <functional>
#include <string>
#include <memory>

struct Button {
    float x, y, width, height;
    std::string label;
    std::function<void()> onClick;
    bool hovered = false;
};

class UIMenu {
public:
    UIMenu(int screenWidth, int screenHeight);
    ~UIMenu();
    
    void Draw();
    void AddButton(const std::string& label, std::function<void()> callback);
    bool HandleMouseClick(double mouseX, double mouseY);
    void HandleMouseMove(double mouseX, double mouseY);
    void UpdateScreenSize(int width, int height);
    
private:
    int screenWidth, screenHeight;
    std::vector<Button> buttons;
    
    GLuint VAO, VBO;
    std::unique_ptr<Shader> shader;
    
    void setupBuffers();
    void drawRect(float x, float y, float w, float h, glm::vec4 color);
    void drawButton(const Button& btn);
};

#endif // UI_MENU_H
