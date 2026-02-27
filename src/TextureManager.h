#pragma once

#include <GL/glew.h>
#include <string>
#include <map>
#include <memory>
#include <iostream>

struct TextureData {
    GLuint id;
    int width;
    int height;
    int channels;
    std::string path;
};

class TextureManager {
public:
    static TextureManager& getInstance() {
        static TextureManager instance;
        return instance;
    }

    // Prevents copying
    TextureManager(const TextureManager&) = delete;
    void operator=(const TextureManager&) = delete;

    // Get a texture (loads it if not already in cache)
    std::shared_ptr<TextureData> getTexture(const std::string& path);
    
    // Clear all cache
    void clear();

private:
    TextureManager() {}
    
    // Map path -> texture data
    std::map<std::string, std::shared_ptr<TextureData>> textures;
    
    // Load texture from disk
    std::shared_ptr<TextureData> loadTexture(const std::string& path);
};
