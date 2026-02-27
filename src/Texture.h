#pragma once

#include <GL/glew.h>
#include <string>

class Texture
{
public:
    GLuint ID;
    
    Texture(const char* imagePath);
    ~Texture();
    
    void Bind(unsigned int slot = 0);
    void Unbind();
    
private:
    int width, height, nrChannels;
};
