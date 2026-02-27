#include "UIMenu.h"
#include <iostream>
#include <glm/gtc/matrix_transform.hpp>

UIMenu::UIMenu(int w, int h) 
    : screenWidth(w), screenHeight(h),
      shader(std::make_unique<Shader>("shaders/ui.vert", "shaders/ui.frag")) {
    setupBuffers();
}

UIMenu::~UIMenu() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    // shader se destruye automáticamente (unique_ptr)
}

void UIMenu::setupBuffers() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    
    // Position attribute
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    
    glBindVertexArray(0);
}

void UIMenu::AddButton(const std::string& label, std::function<void()> callback) {
    float buttonHeight = 40.0f;
    float buttonWidth = 180.0f;
    float padding = 10.0f;
    float startX = 10.0f;
    float startY = 10.0f;
    
    Button btn;
    btn.x = startX;
    btn.y = startY + buttons.size() * (buttonHeight + padding);
    btn.width = buttonWidth;
    btn.height = buttonHeight;
    btn.label = label;
    btn.onClick = callback;
    
    buttons.push_back(btn);
}

void UIMenu::Draw() {
    // Guardar estado OpenGL completo
    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    
    GLboolean depthTest;
    glGetBooleanv(GL_DEPTH_TEST, &depthTest);
    glDisable(GL_DEPTH_TEST);
    
    GLboolean blend;
    glGetBooleanv(GL_BLEND, &blend);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    GLboolean cullFace;
    glGetBooleanv(GL_CULL_FACE, &cullFace);
    glDisable(GL_CULL_FACE);
    
    shader->use();
    
    // Establecer matriz de proyección ortográfica
    glm::mat4 projection = glm::ortho(0.0f, (float)screenWidth, (float)screenHeight, 0.0f, -1.0f, 1.0f);
    shader->setMat4("projection", projection);
    
    // Dibujar panel de fondo semi-transparente
    float panelWidth = 200.0f;
    float panelHeight = 10.0f + buttons.size() * 50.0f + 10.0f;
    drawRect(0, 0, panelWidth, panelHeight, glm::vec4(0.1f, 0.1f, 0.15f, 0.7f));
    
    // Dibujar botones
    for (const auto& btn : buttons) {
        drawButton(btn);
    }
    
    // Restaurar estado OpenGL
    if (depthTest) glEnable(GL_DEPTH_TEST);
    if (!blend) glDisable(GL_BLEND);
    if (cullFace) glEnable(GL_CULL_FACE);
    glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
}

void UIMenu::drawRect(float x, float y, float w, float h, glm::vec4 color) {
    float vertices[] = {
        x, y,
        x + w, y,
        x + w, y + h,
        x, y,
        x + w, y + h,
        x, y + h
    };
    
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);
    
    shader->setVec4("color", color);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    
    glBindVertexArray(0);
}

void UIMenu::drawButton(const Button& btn) {
    // Color del botón según estado
    glm::vec4 bgColor = btn.hovered ? 
        glm::vec4(0.3f, 0.8f, 0.3f, 0.95f) :  // Hover: verde brillante
        glm::vec4(0.2f, 0.3f, 0.5f, 0.85f);   // Normal: azul oscuro
    
    // Fondo del botón
    drawRect(btn.x, btn.y, btn.width, btn.height, bgColor);
    
    // Borde del botón
    float borderWidth = 2.0f;
    glm::vec4 borderColor(0.4f, 0.6f, 0.9f, 1.0f);
    
    // Top border
    drawRect(btn.x, btn.y, btn.width, borderWidth, borderColor);
    // Bottom border
    drawRect(btn.x, btn.y + btn.height - borderWidth, btn.width, borderWidth, borderColor);
    // Left border
    drawRect(btn.x, btn.y, borderWidth, btn.height, borderColor);
    // Right border
    drawRect(btn.x + btn.width - borderWidth, btn.y, borderWidth, btn.height, borderColor);
    
    // TODO: Agregar texto (requiere librería de texto como FreeType)
    // Por ahora el texto se mostrará en consola cuando se pase el mouse
}

bool UIMenu::HandleMouseClick(double mouseX, double mouseY) {
    std::cout << "UI Click at: " << mouseX << ", " << mouseY << std::endl;
    std::cout << "Checking " << buttons.size() << " buttons" << std::endl;
    
    for (size_t i = 0; i < buttons.size(); i++) {
        auto& btn = buttons[i];
        std::cout << "  Button " << i << " [" << btn.label << "]: "
                  << "x=" << btn.x << "-" << (btn.x + btn.width)
                  << ", y=" << btn.y << "-" << (btn.y + btn.height) << std::endl;
        
        if (mouseX >= btn.x && mouseX <= btn.x + btn.width &&
            mouseY >= btn.y && mouseY <= btn.y + btn.height) {
            std::cout << ">>> Button clicked: " << btn.label << " <<<" << std::endl;
            if (btn.onClick) {
                btn.onClick();
            }
            return true;
        }
    }
    std::cout << "No button clicked" << std::endl;
    return false;
}

void UIMenu::HandleMouseMove(double mouseX, double mouseY) {
    static int moveCount = 0;
    if (moveCount++ % 30 == 0) {  // Solo cada 30 frames para no saturar
        std::cout << "Mouse at: " << mouseX << ", " << mouseY << std::endl;
    }
    
    for (auto& btn : buttons) {
        bool wasHovered = btn.hovered;
        btn.hovered = (mouseX >= btn.x && mouseX <= btn.x + btn.width &&
                      mouseY >= btn.y && mouseY <= btn.y + btn.height);
        
        if (btn.hovered && !wasHovered) {
            std::cout << ">>> HOVER: " << btn.label << " <<<" << std::endl;
        }
    }
}

void UIMenu::UpdateScreenSize(int width, int height) {
    screenWidth = width;
    screenHeight = height;
}
