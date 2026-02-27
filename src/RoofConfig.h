#ifndef ROOF_CONFIG_H
#define ROOF_CONFIG_H

#include <string>
#include <map>
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

struct RoofConfig {
    // Dimensiones del laberinto
    float mazeWidth = 20.0f;
    float mazeDepth = 20.0f;
    
    // Alturas
    float baseHeight = 2.0f;
    float peakHeight = 5.5f;
    float overhang = 1.0f;
    
    // Dimensiones de vigas
    float beamWidth = 0.1f;
    float beamHeight = 0.2f;
    
    // Cumbrero
    float ridgeWidth = 0.1f;
    float ridgeHeight = 0.2f;
    
    // Vigas inclinadas
    int numRafters = 12;
    float rafterSpacing = 0.0f; // 0 = AUTO
    
    // Tipo de cubierta
    enum RoofType { GABLE, HIP, FLAT };
    RoofType roofType = GABLE;
    
    // Columnas
    bool useColumns = true;
    float columnWidth = 0.3f;
    float columnDepth = 0.3f;
    int columnInterval = 2;  // Cada cuántas vigas
    float columnBaseY = 0.0f;
    
    // Paredes
    bool showMazeWalls = false;
    
    // Piso
    bool showFloor = true;
    float floorY = 0.0f;
    
    // Textura
    bool useTexture = true;
    float textureScale = 1.0f;
    
    // Cargar configuración desde archivo
    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "No se pudo abrir: " << filename << std::endl;
            std::cerr << "Usando configuración por defecto." << std::endl;
            return false;
        }
        
        std::string line;
        int lineNum = 0;
        while (std::getline(file, line)) {
            lineNum++;
            // Ignorar comentarios y líneas vacías
            line = trim(line);
            if (line.empty() || line[0] == '#') continue;
            
            // Buscar el signo =
            size_t eqPos = line.find('=');
            if (eqPos == std::string::npos) {
                std::cerr << "Línea " << lineNum << ": formato inválido (falta =)" << std::endl;
                continue;
            }
            
            std::string key = trim(line.substr(0, eqPos));
            std::string value = trim(line.substr(eqPos + 1));
            
            // Remover comentarios al final de la línea
            size_t commentPos = value.find('#');
            if (commentPos != std::string::npos) {
                value = trim(value.substr(0, commentPos));
            }
            
            // Parsear el valor
            parseParameter(key, value);
        }
        
        file.close();
        std::cout << "Configuración cargada desde: " << filename << std::endl;
        printConfig();
        return true;
    }
    
    void printConfig() {
        std::cout << "\n=== Configuración de Cubierta ===" << std::endl;
        std::cout << "Dimensiones: " << mazeWidth << "x" << mazeDepth << std::endl;
        std::cout << "Altura base: " << baseHeight << " | Altura pico: " << peakHeight << std::endl;
        std::cout << "Voladizo: " << overhang << std::endl;
        std::cout << "Viga: " << beamWidth << "x" << beamHeight << std::endl;
        std::cout << "Cumbrero: " << ridgeWidth << "x" << ridgeHeight << std::endl;
        std::cout << "Número de cerchas: " << numRafters << std::endl;
        std::cout << "Tipo: " << roofTypeToString() << std::endl;
        std::cout << "Columnas: " << (useColumns ? "SI" : "NO");
        if (useColumns) {
            std::cout << " (" << columnWidth << "x" << columnDepth 
                      << " cada " << columnInterval << " vigas)";
        }
        std::cout << std::endl;
        std::cout << "Paredes del laberinto: " << (showMazeWalls ? "SI" : "NO") << std::endl;
        std::cout << "================================\n" << std::endl;
    }
    
private:
    std::string trim(const std::string& str) {
        size_t first = str.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) return "";
        size_t last = str.find_last_not_of(" \t\r\n");
        return str.substr(first, (last - first + 1));
    }
    
    void parseParameter(const std::string& key, const std::string& value) {
        if (key == "MAZE_WIDTH") mazeWidth = std::stof(value);
        else if (key == "MAZE_DEPTH") mazeDepth = std::stof(value);
        else if (key == "BASE_HEIGHT") baseHeight = std::stof(value);
        else if (key == "PEAK_HEIGHT") peakHeight = std::stof(value);
        else if (key == "OVERHANG") overhang = std::stof(value);
        else if (key == "BEAM_WIDTH") beamWidth = std::stof(value);
        else if (key == "BEAM_HEIGHT") beamHeight = std::stof(value);
        else if (key == "RIDGE_WIDTH") ridgeWidth = std::stof(value);
        else if (key == "RIDGE_HEIGHT") ridgeHeight = std::stof(value);
        else if (key == "NUM_RAFTERS") numRafters = std::stoi(value);
        else if (key == "RAFTER_SPACING") {
            if (value == "AUTO") rafterSpacing = 0.0f;
            else rafterSpacing = std::stof(value);
        }
        else if (key == "ROOF_TYPE") {
            if (value == "GABLE") roofType = GABLE;
            else if (value == "HIP") roofType = HIP;
            else if (value == "FLAT") roofType = FLAT;
        }
        else if (key == "USE_COLUMNS") {
            useColumns = (value == "true" || value == "TRUE" || value == "1");
        }
        else if (key == "COLUMN_WIDTH") columnWidth = std::stof(value);
        else if (key == "COLUMN_DEPTH") columnDepth = std::stof(value);
        else if (key == "COLUMN_INTERVAL") columnInterval = std::stoi(value);
        else if (key == "COLUMN_BASE_Y") columnBaseY = std::stof(value);
        else if (key == "SHOW_MAZE_WALLS") {
            showMazeWalls = (value == "true" || value == "TRUE" || value == "1");
        }
        else if (key == "SHOW_FLOOR") {
            showFloor = (value == "true" || value == "TRUE" || value == "1");
        }
        else if (key == "FLOOR_Y") floorY = std::stof(value);
        else if (key == "USE_TEXTURE") {
            useTexture = (value == "true" || value == "TRUE" || value == "1");
        }
        else if (key == "TEXTURE_SCALE") textureScale = std::stof(value);
        else {
            std::cerr << "Parámetro desconocido: " << key << std::endl;
        }
    }
    
    std::string roofTypeToString() const {
        switch (roofType) {
            case GABLE: return "GABLE (dos aguas)";
            case HIP: return "HIP (cuatro aguas)";
            case FLAT: return "FLAT (plana)";
            default: return "DESCONOCIDO";
        }
    }
};

#endif // ROOF_CONFIG_H
