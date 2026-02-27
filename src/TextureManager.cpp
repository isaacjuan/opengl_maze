#include "TextureManager.h"
#include "stb_image.h"

std::shared_ptr<TextureData> TextureManager::getTexture(const std::string& path) {
    // Check if texture is already in cache
    auto it = textures.find(path);
    if (it != textures.end()) {
        return it->second;
    }
    
    // Not in cache, load it
    std::shared_ptr<TextureData> texture = loadTexture(path);
    if (texture) {
        textures[path] = texture;
    }
    
    return texture;
}

std::shared_ptr<TextureData> TextureManager::loadTexture(const std::string& path) {
    std::cout << "TextureManager: Loading " << path << "..." << std::endl;
    
    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    
    // Set texture wrapping/filtering options
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    // Load image
    int width, height, nrChannels;
    // stbi_set_flip_vertically_on_load is global, make sure it is set if needed elsewhere, 
    // or set it here. Mesh.cpp had it set to true.
    stbi_set_flip_vertically_on_load(true); 
    
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &nrChannels, 0);
    
    if (data) {
        GLenum format = GL_RGB;
        if (nrChannels == 1)
            format = GL_RED;
        else if (nrChannels == 3)
            format = GL_RGB;
        else if (nrChannels == 4)
            format = GL_RGBA;
        
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        
        stbi_image_free(data);
        
        std::cout << "  Cached successfully (" << width << "x" << height << ")" << std::endl;
        
        auto texData = std::make_shared<TextureData>();
        texData->id = textureID;
        texData->width = width;
        texData->height = height;
        texData->channels = nrChannels;
        texData->path = path;
        
        return texData;
    } else {
        std::cerr << "TextureManager: Failed to load texture: " << path << std::endl;
        stbi_image_free(data);
        return nullptr;
    }
}

void TextureManager::clear() {
    for (auto& pair : textures) {
        glDeleteTextures(1, &pair.second->id);
    }
    textures.clear();
}
