#include "AxisIndicator.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cmath>
#include <vector>

AxisIndicator::AxisIndicator(int w, int h) 
    : screenWidth(w), screenHeight(h) {
    
    // Usar shaders específicos para los ejes
    axesShader = std::make_unique<Shader>("shaders/axis.vert", "shaders/axis.frag");
    // Brújula usa shader 3D con color uniforme
    compassShader = std::make_unique<Shader>("shaders/compass.vert", "shaders/compass.frag");
    
    setupAxesBuffers();
    setupCompassBuffers();
}

AxisIndicator::~AxisIndicator() {
    glDeleteVertexArrays(1, &axesVAO);
    glDeleteBuffers(1, &axesVBO);
    glDeleteVertexArrays(1, &compassVAO);
    glDeleteBuffers(1, &compassVBO);
}

void AxisIndicator::setupAxesBuffers() {
    // Vértices para los ejes X, Y, Z desde el origen
    // Formato: posición (x,y,z), color (r,g,b)
    float axisLength = 1.0f;
    float vertices[] = {
        // Eje X (rojo) - hacia la derecha (Este)
        0.0f, 0.0f, 0.0f,  1.0f, 0.0f, 0.0f,  // Origen
        axisLength, 0.0f, 0.0f,  1.0f, 0.0f, 0.0f,  // X+
        
        // Eje Y (verde) - hacia adelante (Norte)
        0.0f, 0.0f, 0.0f,  0.0f, 1.0f, 0.0f,  // Origen
        0.0f, axisLength, 0.0f,  0.0f, 1.0f, 0.0f,  // Y+
        
        // Eje Z (azul) - hacia arriba (Vertical)
        0.0f, 0.0f, 0.0f,  0.0f, 0.0f, 1.0f,  // Origen
        0.0f, 0.0f, axisLength,  0.0f, 0.0f, 1.0f   // Z+
    };
    
    glGenVertexArrays(1, &axesVAO);
    glGenBuffers(1, &axesVBO);
    
    glBindVertexArray(axesVAO);
    glBindBuffer(GL_ARRAY_BUFFER, axesVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    
    // Posición
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    
    // Color
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    
    glBindVertexArray(0);
}

void AxisIndicator::setupCompassBuffers() {
    // Brújula 3D: círculo + flecha norte en el suelo (plano XY, Z=0)
    // Centro en el origen (0, 0, 0)
    std::vector<float> vertices;
    
    float centerX = 0.0f;
    float centerY = 0.0f;
    float centerZ = 0.01f;  // Ligeramente arriba del suelo para evitar z-fighting
    float radius = 0.5f;    // Radio de 0.5 metros
    int segments = 32;
    
    // Círculo exterior en el plano XY
    for (int i = 0; i <= segments; i++) {
        float angle = (float)i / segments * 2.0f * 3.14159265f;
        vertices.push_back(centerX + cos(angle) * radius);  // X
        vertices.push_back(centerY + sin(angle) * radius);  // Y
        vertices.push_back(centerZ);                         // Z
    }
    
    // Flecha del norte (apunta hacia Y+)
    // Línea vertical en dirección Y
    vertices.push_back(centerX);
    vertices.push_back(centerY);
    vertices.push_back(centerZ);
    vertices.push_back(centerX);
    vertices.push_back(centerY + radius * 0.8f);
    vertices.push_back(centerZ);
    
    // Punta de flecha (triángulo) - dos líneas
    // Lado izquierdo
    vertices.push_back(centerX);
    vertices.push_back(centerY + radius * 0.8f);
    vertices.push_back(centerZ);
    vertices.push_back(centerX - 0.08f);
    vertices.push_back(centerY + radius * 0.65f);
    vertices.push_back(centerZ);
    
    // Lado derecho
    vertices.push_back(centerX);
    vertices.push_back(centerY + radius * 0.8f);
    vertices.push_back(centerZ);
    vertices.push_back(centerX + 0.08f);
    vertices.push_back(centerY + radius * 0.65f);
    vertices.push_back(centerZ);
    
    // Cruz interna para E, W, S
    // Línea E-W (eje X)
    vertices.push_back(centerX - radius * 0.6f);
    vertices.push_back(centerY);
    vertices.push_back(centerZ);
    vertices.push_back(centerX + radius * 0.6f);
    vertices.push_back(centerY);
    vertices.push_back(centerZ);
    
    // Línea S (eje -Y)
    vertices.push_back(centerX);
    vertices.push_back(centerY);
    vertices.push_back(centerZ);
    vertices.push_back(centerX);
    vertices.push_back(centerY - radius * 0.6f);
    vertices.push_back(centerZ);
    
    glGenVertexArrays(1, &compassVAO);
    glGenBuffers(1, &compassVBO);
    
    glBindVertexArray(compassVAO);
    glBindBuffer(GL_ARRAY_BUFFER, compassVBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    
    // Posición (3 floats por vértice)
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    
    glBindVertexArray(0);
}

void AxisIndicator::Draw(const Camera& camera) {
    drawAxes(camera);
    drawCompass(camera); // Restored per user request
}

void AxisIndicator::drawAxes(const Camera& camera) {
    // Guardar estados
    GLboolean depthTest;
    glGetBooleanv(GL_DEPTH_TEST, &depthTest);
    glDisable(GL_DEPTH_TEST);  // Los ejes siempre visibles
    
    GLfloat lineWidth;
    glGetFloatv(GL_LINE_WIDTH, &lineWidth);
    glLineWidth(4.0f);  // Líneas gruesas para los ejes
    
    axesShader->use();
    
    // Posicionar los ejes en el origen del mundo (0,0,0)
    glm::mat4 model = glm::mat4(1.0f);
    
    glm::mat4 view = camera.GetViewMatrix();
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), 
                                            (float)screenWidth / (float)screenHeight, 
                                            0.1f, 100.0f);
    
    axesShader->setMat4("model", model);
    axesShader->setMat4("view", view);
    axesShader->setMat4("projection", projection);
    
    glBindVertexArray(axesVAO);
    glDrawArrays(GL_LINES, 0, 6);  // 3 líneas = 6 vértices
    glBindVertexArray(0);
    
    // Restaurar estados
    glLineWidth(lineWidth);
    if (depthTest) glEnable(GL_DEPTH_TEST);
}

void AxisIndicator::drawCompass(const Camera& camera) {
    // Guardar estados
    GLfloat lineWidth;
    glGetFloatv(GL_LINE_WIDTH, &lineWidth);
    glLineWidth(3.0f);
    
    GLboolean blend;
    glGetBooleanv(GL_BLEND, &blend);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    compassShader->use();
    
    // Transformaciones 3D (brújula en el suelo en el origen)
    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 view = camera.GetViewMatrix();
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), 
                                            (float)screenWidth / (float)screenHeight, 
                                            0.1f, 100.0f);
    
    compassShader->setMat4("model", model);
    compassShader->setMat4("view", view);
    compassShader->setMat4("projection", projection);
    
    glBindVertexArray(compassVAO);
    
    // Dibujar círculo exterior (blanco)
    compassShader->setVec4("color", glm::vec4(1.0f, 1.0f, 1.0f, 0.9f));
    glDrawArrays(GL_LINE_LOOP, 0, 33);
    
    // Dibujar flecha norte (rojo brillante)
    compassShader->setVec4("color", glm::vec4(1.0f, 0.2f, 0.2f, 1.0f));
    glDrawArrays(GL_LINES, 33, 2);  // Línea vertical hacia norte
    glDrawArrays(GL_LINES, 35, 2);  // Lado izquierdo de la punta
    glDrawArrays(GL_LINES, 37, 2);  // Lado derecho de la punta
    
    // Dibujar cruz E-W-S (gris claro)
    compassShader->setVec4("color", glm::vec4(0.7f, 0.7f, 0.7f, 0.9f));
    glDrawArrays(GL_LINES, 39, 2);  // Línea horizontal E-W
    glDrawArrays(GL_LINES, 41, 2);  // Línea vertical S
    
    glBindVertexArray(0);
    
    // Restaurar estados
    glLineWidth(lineWidth);
    if (!blend) glDisable(GL_BLEND);
}

void AxisIndicator::UpdateScreenSize(int width, int height) {
    screenWidth = width;
    screenHeight = height;
}
