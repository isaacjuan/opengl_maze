#ifndef AXIS_INDICATOR_H
#define AXIS_INDICATOR_H

#include <GL/glew.h>
#include <glm/glm.hpp>
#include "Shader.h"
#include "Camera.h"
#include <memory>

class AxisIndicator {
public:
    AxisIndicator(int screenWidth, int screenHeight);
    ~AxisIndicator();
    
    void Draw(const Camera& camera);
    void UpdateScreenSize(int width, int height);
    
private:
    int screenWidth, screenHeight;
    
    // Buffers para los ejes 3D
    GLuint axesVAO, axesVBO;
    std::unique_ptr<Shader> axesShader;
    
    // Buffers para la brújula 3D (en el suelo)
    GLuint compassVAO, compassVBO;
    std::unique_ptr<Shader> compassShader;
    
    void setupAxesBuffers();
    void setupCompassBuffers();
    void drawAxes(const Camera& camera);
    void drawCompass(const Camera& camera);
};

#endif // AXIS_INDICATOR_H
