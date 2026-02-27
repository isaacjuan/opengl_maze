// Método unificado para insertar después de processGrid

void StructureBuilder::processRectangularPrism(QMLElement* element) {
    if (!element) return;
    
    try {
        std::string type = element->type;
        float x, y, z, width, height, depth;
        
        if (type == "Floor") {
            z = element->getFloat("z", 0.0f);
            float thickness = element->getFloat("thickness", 0.05f);
            
            if (thickness <= 0.0f || thickness > 1.0f) {
                std::cerr << "WARNING: Floor thickness " << thickness << " invalid. Using 0.05" << std::endl;
                thickness = 0.05f;
            }
            
            width = 22.0f;
            depth = 22.0f;
            height = thickness;
            x = 10.0f;
            y = 10.0f;
            
        } else if (type == "Column") {
            x = element->getFloat("x", 0.0f);
            y = element->getFloat("y", 0.0f);
            width = element->getFloat("width", 0.3f);
            depth = element->getFloat("depth", 0.3f);
            height = element->getFloat("height", 2.0f);
            float baseZ = element->getFloat("baseZ", 0.0f);
            
            if (height <= 0.0f) {
                std::cerr << "WARNING: Column height " << height << " invalid. Skipping." << std::endl;
                return;
            }
            if (width <= 0.0f || depth <= 0.0f) {
                std::cerr << "WARNING: Column dimensions invalid. Skipping." << std::endl;
                return;
            }
            
            z = baseZ + height * 0.5f;
            
        } else if (type == "Beam") {
            x = element->getFloat("x", 0.0f);
            y = element->getFloat("y", 0.0f);
            z = element->getFloat("z", 0.0f);
            width = element->getFloat("width", 1.0f);
            height = element->getFloat("height", 0.2f);
            depth = element->getFloat("depth", 0.1f);
            
        } else {
            std::cerr << "WARNING: processRectangularPrism unsupported type: " << type << std::endl;
            return;
        }
        
        Mesh* mesh = createCubeMesh(x, y, z, width, height, depth);
        processTextureForElement(element, mesh);
        meshes.push_back(std::unique_ptr<Mesh>(mesh));
        
        std::cout << type << " created at (" << x << ", " << y << ", " << z << ")" << std::endl;
                  
    } catch (const std::exception& e) {
        std::cerr << "ERROR creating " << element->type << ": " << e.what() << std::endl;
    }
}

void StructureBuilder::processFloor(QMLElement* floor) {
    processRectangularPrism(floor);
}

void StructureBuilder::processColumn(QMLElement* column) {
    processRectangularPrism(column);
}

void StructureBuilder::processBeam(QMLElement* beam) {
    processRectangularPrism(beam);
}
