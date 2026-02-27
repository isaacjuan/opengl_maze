#include "StructureBuilder.h"
#include "InstancedMesh.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

// ========== Implementación de LocalTransform ==========

glm::vec3 LocalTransform::toGlobal(const glm::vec3& localPos) const {
    // Aplicar transformación completa: escala → rotación → traslación
    glm::mat4 transform = glm::mat4(1.0f);
    
    // 1. Trasladar a la posición del padre
    transform = glm::translate(transform, position);
    
    // 2. Aplicar rotaciones del padre
    if (rotation.z != 0.0f)
        transform = glm::rotate(transform, glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
    if (rotation.y != 0.0f)
        transform = glm::rotate(transform, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    if (rotation.x != 0.0f)
        transform = glm::rotate(transform, glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    
    // 3. Aplicar escala del padre
    transform = glm::scale(transform, scale);
    
    // 4. Transformar la posición local
    glm::vec4 globalPos = transform * glm::vec4(localPos, 1.0f);
    return glm::vec3(globalPos);
}

glm::vec3 LocalTransform::toGlobalRotation(const glm::vec3& localRot) const {
    // Las rotaciones se suman (simple para empezar, luego se puede mejorar con quaternions)
    return rotation + localRot;
}

// ========== Fin LocalTransform ==========

std::vector<std::unique_ptr<Mesh>> StructureBuilder::buildFromQML(const std::string& filename) {
    meshes.clear();
    
    QMLParser parser;
    auto root = parser.parse(filename);
    
    // Extract base directory
    size_t lastSlash = filename.find_last_of('/');
    if (lastSlash != std::string::npos) {
        baseDir = filename.substr(0, lastSlash);
    } else {
        baseDir = ".";
    }
    std::cout << "Base Dir: " << baseDir << std::endl;
    
    // Store root for external access
    rootElement = root;
    
    if (!root) {
        std::cerr << "Error parsing QML file: " << filename << std::endl;
        return std::move(meshes);
    }
    
    // std::cout << "\n=== Estructura QML parseada ===" << std::endl;
    // root->print();
    // std::cout << "==============================\n" << std::endl;
    
    // Iniciar con transformación identidad en el nivel raíz
    LocalTransform rootTransform;
    processElement(root.get(), root.get(), rootTransform);
    
    // Move instanced meshes to the final list
    for (auto& pair : instancedMeshes) {
        if (pair.second->getInstanceCount() > 0) {
            std::cout << "Adding InstancedMesh group '" << pair.first << "' with " 
                      << pair.second->getInstanceCount() << " instances." << std::endl;
            meshes.push_back(std::unique_ptr<Mesh>(pair.second));
        } else {
            delete pair.second;
        }
    }
    instancedMeshes.clear();
    
    std::cout << "Total de meshes generados: " << meshes.size() << std::endl;
    
    // std::cout << "\n=== FINAL MESH POSITIONS LOG ===" << std::endl;
    // std::cout << "Index, X, Y, Z" << std::endl;
    // int meshIdx = 0;
    // for (const auto& mesh : meshes) {
    //     // Individual meshes
    //     if (!dynamic_cast<InstancedMesh*>(mesh.get())) {
    //          glm::vec3 pos = mesh->transform.position;
    //          std::cout << "Mesh_" << meshIdx << ", " << pos.x << ", " << pos.y << ", " << pos.z << std::endl;
    //     } else {
    //         // Instanced meshes
    //         InstancedMesh* im = dynamic_cast<InstancedMesh*>(mesh.get());
    //         std::cout << "InstancedGroup_" << meshIdx << " (Count: " << im->getInstanceCount() << ")" << std::endl;
    //         // Optionally log instances if needed, but might be too verbose
    //     }
    //     meshIdx++;
    // }
    // std::cout << "================================\n" << std::endl;

    return std::move(meshes);
}

InstancedMesh* StructureBuilder::getOrCreateInstancedMesh(const std::string& texturePath, float alpha) {
    // Key: path + alpha
    // We assume scaleU/V are handled per-instance, so we don't need them in the key
    std::string key = texturePath + "_" + std::to_string(alpha);
    
    auto it = instancedMeshes.find(key);
    if (it != instancedMeshes.end()) {
        return it->second;
    }
    
    // Create new InstancedMesh with Unit Cube geometry
    // We can temporarily use createCubeMesh to get the vertices/indices
    // But createCubeMesh returns a Mesh*, we want vertices.
    // Let's create a temporary Unit Mesh (1x1x1 at 0,0,0) with createCubeMesh(0,0,0, 1,1,1)
    // Note: createCubeMesh logic was updated to produce 1x1x1 unit cube vertices around 0,0,0
    
    Mesh* tempMesh = createCubeMesh(0, 0, 0, 1.0f, 1.0f, 1.0f);
    
    InstancedMesh* instMesh = new InstancedMesh(tempMesh->vertices, tempMesh->indices);
    
    // Set properties
    instMesh->SetAlpha(alpha);
    if (!texturePath.empty()) {
        instMesh->SetTexture(texturePath); // TextureManager handles cache
        instMesh->LoadTexture();
    }
    
    delete tempMesh;
    
    instancedMeshes[key] = instMesh;
    return instMesh;
}

void StructureBuilder::processElement(QMLElement* element, QMLElement* root, const LocalTransform& parentTransform) {
    if (!element) return;
    
    // Validar propiedades no soportadas
    if (element->properties.count("anchors") > 0) {
        std::cerr << "WARNING: 'anchors' property not supported yet in element '" 
                  << element->type << "'. Ignoring anchors." << std::endl;
        // Continuar procesando sin anchors
    }
    
    // Calcular transformación local del elemento actual (si es un prisma)
    LocalTransform currentTransform = parentTransform;
    
    // Los elementos de tipo Box (y legacy Floor/Column/Beam) y Container necesitan transform
    bool isPrism = (element->type == "Box" || element->type == "Floor" || element->type == "Column" || 
                   element->type == "Beam" || element->type == "Rafter" || element->type == "Container");
    
    if (isPrism) {
        // Calcular la transformación de este elemento para sus hijos
        currentTransform = calculateLocalTransform(element, parentTransform);
    }
    
    if (element->type == "Repeater") {
        processRepeater(element, root, parentTransform);
    } else if (element->type == "Grid") {
        processGrid(element, root, parentTransform);
    } else if (element->type == "Box" || element->type == "Floor" || element->type == "Column" || 
               element->type == "Beam") {
        // Box es la primitiva estándar (se aceptan nombres legacy por compatibilidad)
        processRectangularPrism(element, root, currentTransform, parentTransform);
    } else if (element->type == "Rafter") {
        processRafter(element, parentTransform);
    } else if (element->type == "Sun") {
        processSun(element);
    } else if (element->type == "Environment") {
        processEnvironment(element);
    } else if (element->type == "Structure" || element->type == "Row" || element->type == "Container" || 
               element->type == "Light" || element->type == "Camera" ||
               element->type == "ListModel") {
        // Elementos contenedores - solo procesar hijos
        
        // Si es un Container, crear un gizmo en su origen local
        if (element->type == "Container") {
            createAxisGizmo(currentTransform.position, currentTransform.rotation);
        }
    } else {
        // Unknown type - Try to load as Component (File)
        std::string compFilename = baseDir + "/" + element->type + ".qml";
        std::ifstream f(compFilename);
        if (f.good()) {
            f.close();
            std::cout << "Loading Component: " << compFilename << std::endl;
            
            QMLParser parser;
            auto compRoot = parser.parse(compFilename);
            if (compRoot) {
                // Generate unique suffix for this instance to prevent ID collisions
                static int instanceCounter = 0;
                std::string suffix = "_comp" + std::to_string(++instanceCounter);
                
                // Map: oldId -> newId
                std::map<std::string, std::string> idMap;
                
                // 1. Collect and Rename IDs
                std::function<void(QMLElement*)> renameIds;
                renameIds = [&](QMLElement* el) {
                    if (!el->id.empty()) {
                        std::string oldId = el->id;
                        std::string newId = oldId + suffix;
                        idMap[oldId] = newId;
                        el->id = newId;
                        el->set("id", newId);
                    }
                    for (auto& child : el->children) {
                        renameIds(child.get());
                    }
                };
                renameIds(compRoot.get());
                
                // 2. Patch Properties and Bindings
                std::function<void(QMLElement*)> patchRefs;
                patchRefs = [&](QMLElement* el) {
                    // Patch Properties (SupportOn, etc.)
                    for (auto& [key, obs] : el->properties) {
                        PropertyValue val = obs->get();
                        if (std::holds_alternative<std::string>(val)) {
                            std::string strVal = std::get<std::string>(val);
                            if (idMap.count(strVal)) {
                                el->set(key, idMap[strVal]);
                                // std::cout << "  Patched property '" << key << "': " << strVal << " -> " << idMap[strVal] << std::endl;
                            }
                        }
                    }
                    
                    // Patch Bindings
                    for (auto& [key, binding] : el->bindings) {
                        if (idMap.count(binding.targetId)) {
                            // std::cout << "  Patched binding '" << key << "': " << binding.targetId << " -> " << idMap[binding.targetId] << std::endl;
                            binding.targetId = idMap[binding.targetId];
                            el->bindings[key] = binding; // Update map
                        }
                    }
                    
                    for (auto& child : el->children) {
                        patchRefs(child.get());
                    }
                };
                patchRefs(compRoot.get());

                // Merge properties: Usage (element) overwrites Definition (compRoot)
                // compRoot already has default properties.
                // We apply element's properties ON TOP of compRoot.
                compRoot->copyPropertiesFrom(*element);
                
                // Inherit ID if specified in usage (overwrites the auto-generated root ID if any)
                if (!element->id.empty()) {
                    compRoot->id = element->id;
                    compRoot->set("id", element->id);
                }
                
                // Add usage children (content) to component
                for (auto& child : element->children) {
                    child->parent = compRoot.get();
                    compRoot->children.push_back(child);
                }
                
                // CRITICAL FIX for ID Resolution:
                // Attach compRoot to the main tree
                element->children.clear();
                element->children.push_back(compRoot);
                compRoot->parent = element;
            }

        } else {
            std::cerr << "WARNING: Unknown element type '" << element->type << "' and file '" << compFilename << "' not found. Skipping." << std::endl;
        }
    }
    
    // Procesar hijos con la transformación del elemento actual
    for (auto& child : element->children) {
        processElement(child.get(), root, currentTransform);
    }
}

void StructureBuilder::processRepeater(QMLElement* repeater, QMLElement* root, const LocalTransform& parentTransform) {
    if (repeater->children.empty()) {
        std::cerr << "WARNING: Repeater has no delegate (no children). Skipping." << std::endl;
        return;
    }
    
    // El delegate es el primer hijo
    // Clonamos el delegate porque vamos a limpiar children
    std::shared_ptr<QMLElement> delegate = repeater->children[0];
    
    // Detectar si model es un array o un entero
    std::vector<float> modelData;
    int modelCount = 0;
    bool isArrayModel = false;
    
    auto obs = repeater->getObservable("model");
    PropertyValue modelVal = obs->get();
    
    if (std::holds_alternative<std::vector<float>>(modelVal)) {
        modelData = std::get<std::vector<float>>(modelVal);
        modelCount = modelData.size();
        isArrayModel = true;
        std::cout << "Expanding Repeater (Array): " << modelCount << " items" << std::endl;
    } else if (std::holds_alternative<int>(modelVal)) {
        modelCount = std::get<int>(modelVal);
        std::cout << "Expanding Repeater (Int): " << modelCount << " items" << std::endl;
    } else if (std::holds_alternative<float>(modelVal)) {
        modelCount = static_cast<int>(std::get<float>(modelVal));
        std::cout << "Expanding Repeater (Float->Int): " << modelCount << " items" << std::endl;
    }
    
    if (modelCount <= 0 || modelCount > 1000) {
        std::cerr << "WARNING: Repeater count " << modelCount << " invalid. Skipping." << std::endl;
        return;
    }

    // Limpiar hijos actuales (el delegate template)
    repeater->children.clear();
    
    // Generar instancias como nuevos hijos
    for (int i = 0; i < modelCount; ++i) {
        try {
            // 1. Recursive Deep Clone specific for Repeater
            // This ensures all children hierarchy is recreated with new QMLElements
            std::function<std::shared_ptr<QMLElement>(const QMLElement*)> deepClone;
            deepClone = [&](const QMLElement* source) -> std::shared_ptr<QMLElement> {
                auto clone = std::make_shared<QMLElement>(source->type);
                clone->id = source->id; // CRITICAL: Copy ID member
                clone->copyPropertiesFrom(*source);
                // Note: copyPropertiesFrom copies bindings too
                
                // Inherit dynamic property explicitly
                if (source->getBool("dynamic", false)) {
                    clone->set("dynamic", true);
                }
                
                for (auto& child : source->children) {
                    auto childClone = deepClone(child.get());
                    childClone->parent = clone.get();
                    clone->children.push_back(childClone);
                }
                return clone;
            };
            
            // Create root of the instance (clone of delegate)
            auto instance = deepClone(delegate.get());
            
            // Mark root as dynamic
            instance->set("dynamic", true);
            
            // 2. Identify and rename IDs to prevent collisions
            // Map: oldId -> newId
            std::map<std::string, std::string> idMap;
            std::string suffix = "_" + std::to_string(i);
            
            std::function<void(QMLElement*)> collectAndRenameIds;
            collectAndRenameIds = [&](QMLElement* el) {
                if (!el->id.empty()) {
                    std::string oldId = el->id;
                    std::string newId = oldId + suffix;
                    idMap[oldId] = newId;
                    el->id = newId; // Rename element
                    el->set("id", newId); // Update property too
                }
                for (auto& child : el->children) {
                    collectAndRenameIds(child.get());
                }
            };
            collectAndRenameIds(instance.get());
            
            // 3. Helper for property resolution (Value Substitution + Expression Eval)
            auto resolveValue = [&](std::string valStr, float mData, int idx, bool useModel) -> PropertyValue {
                 // Check if it's an ID reference that needs update
                 if (idMap.count(valStr)) {
                     return idMap[valStr];
                 }
                
                // 1. Simple exact matches
                if (valStr == "modelData" && useModel) return mData;
                if (valStr == "index") return idx;
                
                // 2. String substitutions
                std::string processed = valStr;
                
                if (useModel) {
                    // Replace "modelData"
                    size_t pos = 0;
                    std::string mStr = std::to_string(mData);
                    if (mStr.find('.') != std::string::npos) {
                        mStr.erase(mStr.find_last_not_of('0') + 1, std::string::npos);
                        if (mStr.back() == '.') mStr.pop_back();
                    }
                    while ((pos = processed.find("modelData", pos)) != std::string::npos) {
                        processed.replace(pos, 9, mStr);
                        pos += mStr.length();
                    }
                }
                // Replace "index"
                {
                    size_t pos = 0;
                    std::string iStr = std::to_string(idx);
                    while ((pos = processed.find("index", pos)) != std::string::npos) {
                        bool startOk = (pos == 0 || !std::isalnum(processed[pos-1]));
                        bool endOk = (pos + 5 >= processed.length() || !std::isalnum(processed[pos+5]));
                        if (startOk && endOk) {
                            processed.replace(pos, 5, iStr);
                            pos += iStr.length();
                        } else {
                            pos += 5;
                        }
                    }
                }
                
                // 3. Ternary Operator (Condition ? A : B)
                size_t qPos = processed.find('?');
                size_t cPos = processed.rfind(':'); 
                if (qPos != std::string::npos && cPos != std::string::npos && cPos > qPos) {
                     std::string cond = processed.substr(0, qPos);
                     std::string truePart = processed.substr(qPos + 1, cPos - qPos - 1);
                     std::string falsePart = processed.substr(cPos + 1);
                     
                     bool result = false;
                     size_t eqPos = cond.find("==");
                     size_t neqPos = cond.find("!=");
                     try {
                         if (eqPos != std::string::npos) {
                             float left = std::stof(cond.substr(0, eqPos));
                             float right = std::stof(cond.substr(eqPos + 2));
                             result = (std::abs(left - right) < 0.001f);
                         } else if (neqPos != std::string::npos) {
                             float left = std::stof(cond.substr(0, neqPos));
                             float right = std::stof(cond.substr(neqPos + 2));
                             result = (std::abs(left - right) > 0.001f);
                         } else {
                             result = std::stof(cond) != 0.0f;
                         }
                     } catch (...) { result = false; }
                     
                     std::string resStr = result ? truePart : falsePart;
                     auto trim = [](std::string& s) {
                        while(!s.empty() && std::isspace(s.front())) s.erase(0,1);
                        while(!s.empty() && std::isspace(s.back())) s.pop_back();
                     };
                     trim(resStr);
                     try { return std::stof(resStr); } catch(...) { return resStr; }
                }
                
                try { return std::stof(processed); } catch(...) { return processed; }
            };
            
            // 4. Apply resolution to tree
            std::function<void(QMLElement*, bool)> patchProperties;
            patchProperties = [&](QMLElement* el, bool shadowed) {
                // Patch Properties (Value Substitution) - Only if not shadowed by inner scope
                if (!shadowed) {
                    for (auto const& [key, obs] : el->properties) {
                        PropertyValue val = obs->get();
                        if (std::holds_alternative<std::string>(val)) {
                            std::string strValue = std::get<std::string>(val);
                            el->set(key, resolveValue(strValue, isArrayModel ? modelData[i] : 0, i, isArrayModel));
                        }
                    }
                }
                
                // Patch Bindings (targetId) - ALWAYS done (Global/Relative ID resolution)
                for (auto& [key, binding] : el->bindings) {
                    if (idMap.count(binding.targetId)) {
                        binding.targetId = idMap[binding.targetId];
                    }
                }
                
                // Determine shadowing for children
                // If this element is a Repeater, its children (delegates) are in a new Scope
                // so they shadow 'modelData' and 'index'.
                bool childrenShadowed = shadowed || (el->type == "Repeater");
                
                for (auto& child : el->children) {
                    patchProperties(child.get(), childrenShadowed);
                }
            };
            patchProperties(instance.get(), false);
            
            // Agregar a la lista de hijos del Repeater
            repeater->children.push_back(instance);
            
        } catch (const std::exception& e) {
            std::cerr << "Error creating Repeater instance " << i << ": " << e.what() << std::endl;
        }
    }

    
    std::cout << "Repeater expansion complete. New child count: " << repeater->children.size() << std::endl;
    
    // No llamamos a processRectangularPrism aquí.
    // `processElement` continuará y procesará estos nuevos hijos.
}

void StructureBuilder::processGrid(QMLElement* grid, QMLElement* root, const LocalTransform& parentTransform) {
    try {
        // Obtener parámetros del Grid
        // NEW COORDINATE SYSTEM: X,Y are horizontal (floor plane), Z is vertical (height)
        // Grid uses X and Y to position elements on the horizontal plane
        int columns = grid->getInt("columns", 1);
        int rows = grid->getInt("rows", 1);
        float spacing = grid->getFloat("spacing", 1.0f);
        float x = grid->getFloat("x", 0.0f);  // Horizontal axis 1
        float y = grid->getFloat("y", 0.0f);  // Horizontal axis 2 (was "z" in old system)
        
        // Validar parámetros del Grid
        float validColumns;
        if (!validateDimension(static_cast<float>(columns), "Grid columns", 1.0f, 100.0f, 1.0f, validColumns)) {
            return;
        }
        columns = static_cast<int>(validColumns);
        
        float validRows;
        if (!validateDimension(static_cast<float>(rows), "Grid rows", 1.0f, 100.0f, 1.0f, validRows)) {
            return;
        }
        rows = static_cast<int>(validRows);
        
        validateDimension(spacing, "Grid spacing", 0.0f, 100.0f, 1.0f, spacing);
        
        std::cout << "Processing Grid: " << columns << "x" << rows 
                  << " spacing=" << spacing << " at (" << x << ", " << y << ")" << std::endl;
        
        // Procesar cada hijo del Grid y colocarlo en posiciones de la grilla
        int childIndex = 0;
        for (int row = 0; row < rows; ++row) {
            for (int col = 0; col < columns; ++col) {
                // Para cada posición de la grilla, instanciar los hijos
                for (auto& child : grid->children) {
                    try {
                        // Calcular la posición en la grilla (NEW: using X,Y for horizontal plane)
                        float gridX = x + col * spacing;
                        float gridY = y + row * spacing;
                        
                        // Si el hijo es un Repeater, lo procesamos normalmente
                        // pero ajustamos las posiciones de sus elementos
                        if (child->type == "Repeater") {
                            // Crear una copia temporal del Repeater
                            auto tempRepeater = std::make_shared<QMLElement>(*child);
                            
                            // Ajustar las posiciones de los elementos del Repeater
                            // Este Repeater ahora usará gridX y gridY como base
                            // Lo procesamos con un contexto especial
                            
                            int model = tempRepeater->getInt("model", 0);
                            if (model <= 0 || model > 1000) continue;
                            
                            if (tempRepeater->children.empty()) continue;
                            
                            QMLElement* delegate = tempRepeater->children[0].get();
                            
                            for (int i = 0; i < model; ++i) {
                                auto tempDelegate = std::make_shared<QMLElement>(delegate->type);
                                tempDelegate->copyPropertiesFrom(*delegate);
                                tempDelegate->children = delegate->children;
                                
                                // Ajustar posición base del delegate con la posición del Grid
                                tempDelegate->set("x", gridX);
                                tempDelegate->set("y", gridY);
                                
                                // Calculate Global Transform for this cell
                                LocalTransform delegateGlobal = parentTransform;
                                glm::vec3 delLocalPos(gridX, gridY, 0.0f); 
                                delegateGlobal.position = parentTransform.toGlobal(delLocalPos);
                                
                                if (delegate->type == "Column" || delegate->type == "Box") {
                                    processRectangularPrism(tempDelegate.get(), root, delegateGlobal, parentTransform);
                                }
                            }
                        } else {
                            // Crear una copia del elemento hijo
                            auto tempChild = std::make_shared<QMLElement>(child->type);
                            tempChild->copyPropertiesFrom(*child);
                            tempChild->children = child->children;
                            
                            // Ajustar posición (NEW: x and y are horizontal positions on floor plane)
                            tempChild->set("x", gridX);
                            tempChild->set("y", gridY);
                            
                            // Calculate Global Transform for this cell
                            LocalTransform cellGlobal = parentTransform;
                            // Note: Grid uses X/Y plane logic (Z=0 implicit here, or handled by child properties?)
                            glm::vec3 cellLocalPos(gridX, gridY, 0.0f); 
                            cellGlobal.position = parentTransform.toGlobal(cellLocalPos);
                            
                            // Procesar según el tipo
                            if (child->type == "Column" || child->type == "Beam" || child->type == "Box") {
                                processRectangularPrism(tempChild.get(), root, cellGlobal, parentTransform);
                            } else {
                                std::cerr << "WARNING: Grid child type '" << child->type 
                                          << "' not supported yet. Skipping." << std::endl;
                            }
                        }
                        
                        childIndex++;
                    } catch (const std::exception& e) {
                        std::cerr << "ERROR processing Grid child at (" << col << ", " << row 
                                  << "): " << e.what() << std::endl;
                    }
                }
            }
        }
        
        std::cout << "Grid processed: " << columns << "x" << rows << " = " 
                  << (columns * rows) << " positions" << std::endl;
                  
    } catch (const std::exception& e) {
        std::cerr << "ERROR processing Grid: " << e.what() << std::endl;
    }
}

// Método unificado para insertar después de processGrid

void StructureBuilder::processRectangularPrism(QMLElement* element, QMLElement* root, const LocalTransform& globalTransform, const LocalTransform& parentTransform) {
    if (!element) return;
    
    try {
        // =====================================================================
        // NUEVA ARQUITECTURA: El Box se construye a sí mismo
        // =====================================================================
        
        // Crear función para crear meshes (delegada desde StructureBuilder)
        auto meshCreator = [this](float x, float y, float z, float width, float height, float depth) -> Mesh* {
            return this->createCubeMesh(x, y, z, width, height, depth);
        };
        
        // El elemento se construye a sí mismo y retorna sus meshes
        // Note: build() returns meshes with LOCAL position (x,y,z derived from properties)
        // El elemento se construye a sí mismo y retorna sus meshes
        // Note: build() returns meshes with LOCAL position (x,y,z derived from properties)
        // NOW Pass Global Rotation (Parent Rotation) so it can calculate offsets correctly
        // AND Pass Global Scale (Parent Scale) so it can mirror/scale offsets correctly
        std::vector<Mesh*> elementMeshes = element->build(root, meshCreator, parentTransform.rotation, parentTransform.scale);

        // CRITICAL FIX: element->build() recalculates position based on properties.
        // - For simple elements (x,y), it returns LOCAL position (ignoring parent transform).
        //   We MUST overwrite it with globalTransform (Parent + Local).
        // - For supported elements (supportOn), build() calculates the GLOBAL position based on target.
        //   We MUST NOT overwrite it with globalTransform (which is usually 0,0 for these elements as they lack x/y).
        
        bool usesSupport = element->properties.count("supportOn") > 0 || element->bindings.count("supportOn") > 0;
        
        if (!usesSupport) {
            // For non-supported elements (e.g. Columns), we manually set the global transform
            // because build() only knew about local properties (x,y).
            // But we must also update the element's internal worldRotation to match global!
            // This is critical effectively because other elements might support on THIS element
            // and ask for its rotation.
            element->worldPosition = globalTransform.position;
            element->worldRotation = globalTransform.rotation; // Update internal state to Global
            element->hasWorldPosition = true;
        } 
        // Else: element->worldPosition AND worldRotation are already set correctly by build() 
        // (including parentRotation effects on offsets).

        // Set initial color (Primitive parsing)
        std::string initColor = element->getString("color", "#FFFFFF");
        glm::vec3 colorVec(1.0f);
        if (initColor == "red") colorVec = glm::vec3(1.0f, 0.0f, 0.0f);
        else if (initColor == "green") colorVec = glm::vec3(0.0f, 1.0f, 0.0f);
        else if (initColor == "blue") colorVec = glm::vec3(0.0f, 0.0f, 1.0f);
        else if (initColor == "gray" || initColor == "grey") colorVec = glm::vec3(0.5f);
        else if (initColor == "black") colorVec = glm::vec3(0.1f);
        else if (initColor == "yellow") colorVec = glm::vec3(1.0f, 1.0f, 0.0f);
        
        for (auto* m : elementMeshes) {
            m->SetColor(colorVec.r, colorVec.g, colorVec.b);
            
            // DEBUG LOG
            std::cout << "ProcessRectPrism [" << element->type << "] (" << element->id << "): "
                      << "GlobalTransform(" << globalTransform.position.x << "," << globalTransform.position.y << ")"
                      << " Parent(" << parentTransform.position.x << "," << parentTransform.position.y << ")" << std::endl;
            
            // CRITICAL FIX: Overwrite Mesh position with Calculated Global Transform ONLY if not supported.
            // If supported, build() placed it correctly. If we overwrite, we might move it to (0,0,0) (parent pos).
            if (!usesSupport) {
                // element->build() creates meshes at LOCAL property coordinates (e.g. 1, 16).
                // We need them at GLOBAL coordinates (e.g. 6, 21).
                m->SetPosition(globalTransform.position.x, globalTransform.position.y, globalTransform.position.z);
                
                // Also apply Global Rotation
                // Note: createCubeMesh likely creates axis-aligned box. We need to rotate it.
                m->SetRotation(globalTransform.rotation.x, globalTransform.rotation.y, globalTransform.rotation.z);
            } else {
                // Supported elements have position calculated by build() (following support).
                // build() now incorporates parentRotation into position calculation (offsets).
                // AND build() returns meshes with rotation = local + parent.
                // So we do NOT need to do anything here except trust the mesh state returned by build().
                // (SetPosition/SetRotation were called inside build())
            }
            
            // Scale is tricky if baked into mesh dimensions.
            // createCubeMesh uses Width/Height/Depth.
            // globalTransform.scale might include hierarchy scale.
            // If scale is non-uniform, we should check if createCubeMesh handled it?
            // createCubeMesh sets Mesh Scale to w, d, h. 
            // We should multiply by global scale?
            // For now, assume globalTransform.scale is dealt with or 1.0 (Mirroring uses -1 scaleX, handle later?)
        }
        
        // Procesar meshes generados
        for (Mesh* mesh : elementMeshes) {
            if (!mesh) continue;
            
            processTextureForElement(element, mesh);
            
            // Extract properties for instancing
            std::string texPath = mesh->textureInfo.path;
            float alpha = mesh->alpha;
            
            // Allow bypassing instancing for dynamic elements (animations)
            bool isDynamic = element->getBool("dynamic", false);
            
            // Get or create InstancedMesh group
            InstancedMesh* instGroup = isDynamic ? nullptr : getOrCreateInstancedMesh(texPath, alpha);
            if (instGroup) {
                // Add instance
                instGroup->addInstance(mesh->GetModelMatrix(), mesh->textureInfo.scaleU, mesh->textureInfo.scaleV);
                
                // Delete the temporary mesh as its data is now in the instance buffer
                delete mesh;
                
                // Don't add to 'meshes' list
            } else {
                // Keep as individual mesh
                meshes.push_back(std::unique_ptr<Mesh>(mesh));
                
                // ATTACH REACTIVE LISTENERS ONLY FOR PERSISTENT MESHES
                // Capture parentTransform to apply hierarchy updates correctly
                auto bindTransform = [&](QMLElement* el, Mesh* m, const LocalTransform& pTransform) {
                     // Bind Position
                     auto xObs = el->getObservable("x");
                     auto yObs = el->getObservable("y");
                     auto zObs = el->getObservable("z");
                     
                     auto updatePos = [m, el, pTransform](const PropertyValue&) {
                         // Calculate new local position from properties
                         glm::vec3 localPos(el->getFloat("x"), el->getFloat("y"), el->getFloat("z"));
                         // Convert to global using parent transform
                         glm::vec3 globalPos = pTransform.toGlobal(localPos);
                         m->SetPosition(globalPos.x, globalPos.y, globalPos.z);
                     };
                     
                     // Bind Rotation
                     auto rxObs = el->getObservable("rotX");
                     auto updateRot = [m, el, pTransform](const PropertyValue&) {
                         glm::vec3 localRot(el->getFloat("rotX"), el->getFloat("rotY"), el->getFloat("rotZ"));
                         glm::vec3 globalRot = pTransform.toGlobalRotation(localRot);
                         m->SetRotation(globalRot.x, globalRot.y, globalRot.z);
                     };

                     xObs->subscribe(updatePos);
                     yObs->subscribe(updatePos);
                     zObs->subscribe(updatePos);
    
                     rxObs->subscribe(updateRot);
                     el->getObservable("rotY")->subscribe(updateRot);
                     el->getObservable("rotZ")->subscribe(updateRot);
                     
                     // Bind Color (if exists)
                     auto cObs = el->getObservable("color");
                     cObs->subscribe([m, el](const PropertyValue& val) {
                          std::string cStr = el->getString("color");
                          glm::vec3 cv(1.0f);
                          if (cStr == "red") cv = glm::vec3(1.0f, 0.0f, 0.0f);
                          else if (cStr == "green") cv = glm::vec3(0.0f, 1.0f, 0.0f);
                          else if (cStr == "blue") cv = glm::vec3(0.0f, 0.0f, 1.0f);
                          else if (cStr == "gray") cv = glm::vec3(0.5f);
                          else if (cStr == "yellow") cv = glm::vec3(1.0f, 1.0f, 0.0f);
                          else if (cStr == "white") cv = glm::vec3(1.0f);
                          m->SetColor(cv.r, cv.g, cv.b);
                     });
                 };
                 
                 bindTransform(element, mesh, parentTransform);
            }
        }
        
        // =====================================================================
        // VISUALIZACIONES DE DEBUG
        // =====================================================================
        
        // Obtener dimensiones efectivas para visualizaciones
        float width = element->getEffectiveWidth();
        float depth = element->getEffectiveDepth();
        float height = element->getEffectiveHeight();
        
        float rotX = element->getFloatResolved("rotX", 0.0f, root);
        float rotY = element->getFloatResolved("rotY", 0.0f, root);
        float rotZ = element->getFloatResolved("rotZ", 0.0f, root);
        
        // Bounding Box Wireframe
        bool showBoundingBox = element->getBool("showBoundingBox", false);
        if (showBoundingBox && (rotX != 0.0f || rotY != 0.0f || rotZ != 0.0f)) {
            std::cout << "  Generating bounding box wireframe for " << element->type;
            if (!element->id.empty()) {
                std::cout << " (id: " << element->id << ")";
            }
            std::cout << std::endl;
            
            if (element->hasSupportPoint) {
                float x = element->worldSupportPoint.x;
                float y = element->worldSupportPoint.y;
                float baseZ = element->worldSupportPoint.z;
                
                createBoundingBoxWireframe(x, y, baseZ, width, depth, height, rotX, rotY, rotZ);
            }
        }
        
        // Visualizar punto de apoyo
        bool showSupportPoint = element->getBool("showSupportPoint", false);
        if (showSupportPoint && element->hasSupportPoint) {
            std::cout << "  Visualizing support point for " << element->type;
            if (!element->id.empty()) {
                std::cout << " (id: " << element->id << ")";
            }
            std::cout << " at (" << element->worldSupportPoint.x << ", " 
                      << element->worldSupportPoint.y << ", " 
                      << element->worldSupportPoint.z << ")" << std::endl;
            
            createAnchorPointIndicator(
                element->worldSupportPoint.x,
                element->worldSupportPoint.y,
                element->worldSupportPoint.z,
                element->supportPointSize,
                element->supportPointColor
            );
        }
        
        // Visualizar eje (showAxis)
        bool showAxis = element->getBool("showAxis", false);
        if (showAxis) {
            std::cout << "  Visualizing axis for " << element->type;
            if (!element->id.empty()) {
                std::cout << " (id: " << element->id << ")";
            }
            std::cout << std::endl;
            
            std::string orientation = element->getString("orientation", "horizontal");
            
            // Usar posición y dimensiones guardadas durante build()
            if (element->hasWorldPosition) {
                // DEBUG LOG
                std::cout << "DEBUG: Calling createAxisIndicator for " << element->id 
                          << " at WorldPos(" << element->worldPosition.x << ", " 
                          << element->worldPosition.y << ", " << element->worldPosition.z << ")" << std::endl;

                createAxisIndicator(
                    element->worldPosition.x,
                    element->worldPosition.y,
                    element->worldPosition.z,
                    element->finalWidth,
                    element->finalDepth,
                    element->finalHeight,
                    orientation,
                    element->axisColor
                );
            } else {
                std::cerr << "  ERROR: Cannot visualize axis - world position not calculated" << std::endl;
            }
        }
                  
    } catch (const std::exception& e) {
        std::cerr << "ERROR creating " << element->type << ": " << e.what() << std::endl;
    }
}

void StructureBuilder::processRafter(QMLElement* rafter, const LocalTransform& parentTransform) {
    float x = rafter->getFloat("x", 0.0f);
    float startY = rafter->getFloat("startY", 0.0f);
    float startZ = rafter->getFloat("startZ", 0.0f);
    float endY = rafter->getFloat("endY", 0.0f);
    float endZ = rafter->getFloat("endZ", 0.0f);
    float width = rafter->getFloat("width", 0.1f);
    float depth = rafter->getFloat("depth", 0.2f);
    
    // TODO: Aplicar transformación del padre a las coordenadas del rafter
    // Por ahora usamos las coordenadas directamente
    glm::vec3 startGlobal = parentTransform.toGlobal(glm::vec3(x, startY, startZ));
    glm::vec3 endGlobal = parentTransform.toGlobal(glm::vec3(x, endY, endZ));
    
    meshes.push_back(std::unique_ptr<Mesh>(
        createRafterMesh(startGlobal.x, startGlobal.y, startGlobal.z, 
                        endGlobal.y, endGlobal.z, width, depth)
    ));
}

Mesh* StructureBuilder::createCubeMesh(float x, float y, float z, float width, float height, float depth) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    // Generar geometría de "Unit Cube" (1x1x1) centrado en (0,0,0) con normales correctas por cara
    // 24 vertices (4 per face * 6 faces)
    
    // Dimensions for Unit Cube
    float hw = 0.5f;
    float hh = 0.5f;
    float hd = 0.5f;
    
    // Face normals
    glm::vec3 normals[6] = {
        glm::vec3(0, 1, 0),  // Front (+Y)
        glm::vec3(0, -1, 0), // Back (-Y)
        glm::vec3(1, 0, 0),  // Right (+X)
        glm::vec3(-1, 0, 0), // Left (-X)
        glm::vec3(0, 0, 1),  // Top (+Z)
        glm::vec3(0, 0, -1)  // Bottom (-Z)
    };
    
    // Vertices relative to center (0,0,0)
    // Right(X), Forward(Y), Up(Z) basis
    glm::vec3 p[8] = {
        glm::vec3(-hw,  hd, -hh), // 0: Top-Front-Left
        glm::vec3( hw,  hd, -hh), // 1: Top-Front-Right
        glm::vec3( hw,  hd,  hh), // 2: Top-Front-Right-Up ?? Wait, coordinate system confusion?
        // Let's stick to simple:
        // Y is Depth in Maze logic? 
        // Based on previous code: 
        // Front (+Y): (-hw, hd, -hh), (hw, hd, -hh), (hw, hd, hh), (-hw, hd, hh)
        // This implies Y is forward, Z is Up.
    };
    
    // Explicit face definitions for clarity and correctness
    struct FaceDef { glm::vec3 p[4]; glm::vec3 normal; };
    
    // Y+ (Front)
    FaceDef front = {{
        {-hw, hd, -hh}, {hw, hd, -hh}, {hw, hd, hh}, {-hw, hd, hh}
    }, {0, 1, 0}};
    
    // Y- (Back)
    FaceDef back = {{
        {hw, -hd, -hh}, {-hw, -hd, -hh}, {-hw, -hd, hh}, {hw, -hd, hh}
    }, {0, -1, 0}};
    
    // X+ (Right)
    FaceDef right = {{
        {hw, hd, -hh}, {hw, -hd, -hh}, {hw, -hd, hh}, {hw, hd, hh}
    }, {1, 0, 0}};

    // X- (Left)
    FaceDef left = {{
        {-hw, -hd, -hh}, {-hw, hd, -hh}, {-hw, hd, hh}, {-hw, -hd, hh}
    }, {-1, 0, 0}};
    
    // Z+ (Top) - Fixed Vertex Order
    FaceDef top = {{
        {-hw, hd, hh}, {hw, hd, hh}, {hw, -hd, hh}, {-hw, -hd, hh}
    }, {0, 0, 1}};

    // Z- (Bottom)
    FaceDef bottom = {{
        {-hw, -hd, -hh}, {hw, -hd, -hh}, {hw, hd, -hh}, {-hw, hd, -hh}
    }, {0, 0, -1}};
    
    std::vector<FaceDef> faces = {front, back, right, left, top, bottom};
    
    // Texture coordinates (0..1)
    glm::vec2 texCoords[4] = {{0,0}, {1,0}, {1,1}, {0,1}};
    
    int idxOffset = 0;
    for (const auto& face : faces) {
        for (int j = 0; j < 4; ++j) {
            vertices.push_back({face.p[j], face.normal, texCoords[j]});
        }
        
        indices.push_back(idxOffset + 0);
        indices.push_back(idxOffset + 1);
        indices.push_back(idxOffset + 2);
        
        indices.push_back(idxOffset + 2);
        indices.push_back(idxOffset + 3);
        indices.push_back(idxOffset + 0);
        
        idxOffset += 4;
    }

    
    Mesh* mesh = new Mesh(vertices, indices);
    
    // Aplicar transformaciones al mesh para que coincida con lo solicitado
    mesh->SetScale(width, width, height); // Wait, createCubeMesh uses Width(X), Height(Z), Depth(Y)?
    // Signature: x, y, z, width, height, depth
    // In code: hw=width/2, hh=height/2, hd=depth/2
    // So X=width, Y=depth, Z=height
    mesh->SetScale(width, depth, height);
    
    mesh->SetPosition(x, y, z);
    
    // Nota: La textura scale se manejará aparte
    // Si no es instanceado, tenemos un problema porque las UVs son 0..1
    // Pero Mesh::ApplyTextureTransform() ajusta las UVs en buffer.
    // Así que si no usamos instancing, ApplyTextureTransform arreglará las UVs.
    
    return mesh;
}

Mesh* StructureBuilder::createRafterMesh(float x, float startY, float startZ, float endY, float endZ,
                                         float width, float depth) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    
    glm::vec3 start(x, startY, startZ);
    glm::vec3 end(x, endY, endZ);
    glm::vec3 center = (start + end) * 0.5f;
    glm::vec3 direction = glm::normalize(end - start);
    float length = glm::length(end - start);
    
    float hw = width * 0.5f;
    float hh = depth * 0.5f;
    float hl = length * 0.5f;
    
    glm::vec3 right(1, 0, 0);
    glm::vec3 up = glm::normalize(glm::cross(direction, right));
    
    glm::vec3 corners[8] = {
        center + right * (-hw) + up * (-hh) + direction * (-hl),
        center + right * (hw) + up * (-hh) + direction * (-hl),
        center + right * (hw) + up * (-hh) + direction * (hl),
        center + right * (-hw) + up * (-hh) + direction * (hl),
        center + right * (-hw) + up * (hh) + direction * (-hl),
        center + right * (hw) + up * (hh) + direction * (-hl),
        center + right * (hw) + up * (hh) + direction * (hl),
        center + right * (-hw) + up * (hh) + direction * (hl)
    };
    
    for (auto& v : corners) {
        vertices.push_back({{v.x, v.y, v.z}, {0, 1, 0}, {0, 0}});
    }
    
    int faceIndices[] = {
        0,1,2, 0,2,3,
        4,5,6, 4,6,7,
        0,1,5, 0,5,4,
        2,3,7, 2,7,6,
        0,3,7, 0,7,4,
        1,2,6, 1,6,5
    };
    
    for (int idx : faceIndices) {
        indices.push_back(idx);
    }
    
    return new Mesh(vertices, indices);
}

void StructureBuilder::processTextureForElement(QMLElement* element, Mesh* mesh) {
    if (!element || !mesh) return;
    
    std::string source = "";
    float scaleU = 1.0f;
    float scaleV = 1.0f;
    float rotation = 0.0f;
    
    // 1. Check simple "texture" property
    if (element->properties.count("texture") > 0) {
        source = element->getString("texture", "");
    }
    
    // 2. Check child "Texture" element (can override or provide scaling)
    for (auto& child : element->children) {
        if (child->type == "Texture") {
            std::string childSource = child->getString("source", "");
            if (!childSource.empty()) {
                source = childSource;
            }
            scaleU = child->getFloat("scaleU", 1.0f);
            scaleV = child->getFloat("scaleV", 1.0f);
            rotation = child->getFloat("rotation", 0.0f);
            
            break; // Only process the first Texture child
        }
    }
    
    if (!source.empty()) {
         std::cout << "  Setting texture: " << source 
                   << " (scaleU=" << scaleU << ", scaleV=" << scaleV 
                   << ", rotation=" << rotation << "°)" << std::endl;
        
        mesh->SetTexture(source, scaleU, scaleV, rotation);
        mesh->LoadTexture();
        mesh->ApplyTextureTransform();  // Apply transforms to UVs
    } else {
        // Warn if likely missing texture (e.g. for Column/Box)
        if (element->type == "Column" || element->type == "Box" || element->type == "Wall") {
             // std::cout << "  [WARNING] Element " << element->id << " has no texture source." << std::endl;
        }
    }
}

// ========== Método para calcular transformación local ==========

LocalTransform StructureBuilder::calculateLocalTransform(QMLElement* element, const LocalTransform& parentTransform) {
    LocalTransform transform = parentTransform;
    
    // Aplicar defaults para tipos legacy
    float defaultX = (element->type == "Floor") ? StructureDefaults::FLOOR_CENTER_X : 0.0f;
    float defaultY = (element->type == "Floor") ? StructureDefaults::FLOOR_CENTER_Y : 0.0f;
    float defaultWidth = (element->type == "Floor") ? StructureDefaults::FLOOR_WIDTH : 1.0f;
    float defaultDepth = (element->type == "Floor") ? StructureDefaults::FLOOR_DEPTH : 1.0f;
    float defaultHeight = 1.0f;
    
    // Leer valores desde QML
    float x = element->getFloat("x", defaultX);
    float y = element->getFloat("y", defaultY);
    float z = element->getFloat("z", 0.0f);
    float width = element->getFloat("width", defaultWidth);
    float depth = element->getFloat("depth", defaultDepth);
    float height = element->getFloat("height", defaultHeight);
    
    // Fix: If orientation is vertical, use 'length' as 'height' if present
    std::string orientation = element->getString("orientation", "");
    if (orientation == "vertical" && element->properties.count("length") > 0) {
        height = element->getFloat("length", 5.0f);
    }

    // Floor: soportar "thickness" como alias de "height"
    if (element->type == "Floor" && element->properties.count("thickness") > 0) {
        height = element->getFloat("thickness", StructureDefaults::FLOOR_THICKNESS);
    }
    
    // Si tiene baseZ, calcular z como baseZ + height/2
    if (element->properties.count("baseZ") > 0) {
        float baseZ = element->getFloat("baseZ", 0.0f);
        z = baseZ + height * 0.5f;
    }
    
    // Transformar posición local a global
    glm::vec3 localPos(x, y, z);
    transform.position = parentTransform.toGlobal(localPos);
    
    // CRITICAL: Update Element World Position for debug viz and dependent logic
    element->worldPosition = transform.position;
    element->hasWorldPosition = true;

    // DEBUG LOG
    std::cout << "CalcLocalTransform [" << element->type << "] (" << element->id << "): "
              << "Local(" << x << "," << y << "," << z << ") "
              << "+ Parent(" << parentTransform.position.x << "," << parentTransform.position.y << ") "
              << "-> Global(" << transform.position.x << "," << transform.position.y << "," << transform.position.z << ")" << std::endl;
    
    // Obtener rotaciones locales
    float rotX = element->getFloat("rotX", 0.0f);
    float rotY = element->getFloat("rotY", 0.0f);
    float rotZ = element->getFloat("rotZ", 0.0f);
    
    // NEW: Handle Mirroring Rotation Conjugation for Child Propagation
    // If parent is mirrored, we must conjugate the local rotation before adding to parent rotation.
    glm::vec3 pScale = parentTransform.scale;
    float signX = (pScale.x < 0) ? -1.0f : 1.0f;
    float signY = (pScale.y < 0) ? -1.0f : 1.0f;
    float signZ = (pScale.z < 0) ? -1.0f : 1.0f;
    
    if (signX < 0) { rotY = -rotY; rotZ = -rotZ; }
    if (signY < 0) { rotX = -rotX; rotZ = -rotZ; }
    if (signZ < 0) { rotX = -rotX; rotY = -rotY; }

    glm::vec3 localRot(rotX, rotY, rotZ);
    transform.rotation = parentTransform.toGlobalRotation(localRot);
    
    // Obtener escalas (NEW: Support for Mirroring/Scaling)
    // Obtener escalas (NEW: Support for Mirroring/Scaling)
    float uniformScale = element->getFloat("scale", 1.0f);
    float scaleX = element->getFloat("scaleX", 1.0f);
    float scaleY = element->getFloat("scaleY", 1.0f);
    float scaleZ = element->getFloat("scaleZ", 1.0f);
    
    // Support for "mirrorX", "mirrorY", "mirrorZ" (boolean/string)
    // If true, multiplies scale by -1.
    bool mirrorX = element->getString("mirrorX", "false") == "true" || element->getFloat("mirrorX", 0.0f) != 0.0f;
    bool mirrorY = element->getString("mirrorY", "false") == "true" || element->getFloat("mirrorY", 0.0f) != 0.0f;
    bool mirrorZ = element->getString("mirrorZ", "false") == "true" || element->getFloat("mirrorZ", 0.0f) != 0.0f;
    
    if (mirrorX) scaleX *= -1.0f;
    if (mirrorY) scaleY *= -1.0f;
    if (mirrorZ) scaleZ *= -1.0f;
    
    // Combinar escala uniforme con escalas por eje
    glm::vec3 localScale(scaleX * uniformScale, scaleY * uniformScale, scaleZ * uniformScale);
    
    // La escala se multiplica (componer escalas padre * hijo)
    // Nota: LocalTransform aplica escala del padre en toGlobal, 
    // pero aquí estamos definiendo la transformación que ESTE elemento pasará a sus hijos?
    // No, LocalTransform::toGlobal usa la escala del padre.
    // Necesitamos pasar la escala acumulada a los hijos.
    transform.scale = parentTransform.scale * localScale;
    
    // Establecer dimensiones del elemento (para que los hijos puedan usarlas)
    transform.size = glm::vec3(width, depth, height);
    
    return transform;
}

// ========== Helper para crear gizmos de ejes ==========

void StructureBuilder::createBoundingBoxWireframe(float x, float y, float baseZ,
                                                   float width, float depth, float height,
                                                   float rotX, float rotY, float rotZ) {
    // Obtener los 8 vértices del AABB (Axis-Aligned Bounding Box)
    // Las aristas estarán alineadas con los ejes del mundo (X, Y, Z)
    BoundingBoxVertices bbox = calculateBoundingBoxVertices(x, y, baseZ, width, depth, height, rotX, rotY, rotZ);
    
    const float lineThickness = 0.05f;   // Líneas más gruesas para mejor visibilidad
    const float alpha = 1.0f;            // Completamente opaco
    
    // Los 8 vértices del AABB están en este orden:
    // 0: (minX, minY, minZ) - izquierda-atrás-abajo
    // 1: (maxX, minY, minZ) - derecha-atrás-abajo
    // 2: (maxX, maxY, minZ) - derecha-adelante-abajo
    // 3: (minX, maxY, minZ) - izquierda-adelante-abajo
    // 4: (minX, minY, maxZ) - izquierda-atrás-arriba
    // 5: (maxX, minY, maxZ) - derecha-atrás-arriba
    // 6: (maxX, maxY, maxZ) - derecha-adelante-arriba
    // 7: (minX, maxY, maxZ) - izquierda-adelante-arriba
    
    // 12 aristas del cubo AABB alineadas con los ejes del mundo
    
    // === 4 aristas base (plano inferior Z-) ===
    createEdge(bbox.vertices[0], bbox.vertices[1], lineThickness, alpha); // atrás (paralela a X)
    createEdge(bbox.vertices[1], bbox.vertices[2], lineThickness, alpha); // derecha (paralela a Y)
    createEdge(bbox.vertices[2], bbox.vertices[3], lineThickness, alpha); // adelante (paralela a X)
    createEdge(bbox.vertices[3], bbox.vertices[0], lineThickness, alpha); // izquierda (paralela a Y)
    
    // === 4 aristas techo (plano superior Z+) ===
    createEdge(bbox.vertices[4], bbox.vertices[5], lineThickness, alpha); // atrás (paralela a X)
    createEdge(bbox.vertices[5], bbox.vertices[6], lineThickness, alpha); // derecha (paralela a Y)
    createEdge(bbox.vertices[6], bbox.vertices[7], lineThickness, alpha); // adelante (paralela a X)
    createEdge(bbox.vertices[7], bbox.vertices[4], lineThickness, alpha); // izquierda (paralela a Y)
    
    // === 4 aristas verticales (columnas paralelas a Z) ===
    createEdge(bbox.vertices[0], bbox.vertices[4], lineThickness, alpha); // izquierda-atrás
    createEdge(bbox.vertices[1], bbox.vertices[5], lineThickness, alpha); // derecha-atrás
    createEdge(bbox.vertices[2], bbox.vertices[6], lineThickness, alpha); // derecha-adelante
    createEdge(bbox.vertices[3], bbox.vertices[7], lineThickness, alpha); // izquierda-adelante
    
    std::cout << "  Created AABB wireframe (axis-aligned) with 12 edges" << std::endl;
}

// ========== Helper para crear indicador del punto de anclaje ==========

void StructureBuilder::createAnchorPointIndicator(float x, float y, float z, float size, const std::string& color) {
    // Crear una pequeña esfera o cruz en el punto de anclaje
    // Por simplicidad, usaremos una pequeña cruz 3D (3 líneas perpendiculares)
    
    const float halfSize = size * 0.5f;
    const float lineThickness = 0.02f;
    const float alpha = 1.0f;
    
    // Línea en X (roja)
    glm::vec3 xStart(x - halfSize, y, z);
    glm::vec3 xEnd(x + halfSize, y, z);
    createEdge(xStart, xEnd, lineThickness, alpha);
    
    // Línea en Y (verde)
    glm::vec3 yStart(x, y - halfSize, z);
    glm::vec3 yEnd(x, y + halfSize, z);
    createEdge(yStart, yEnd, lineThickness, alpha);
    
    // Línea en Z (azul)
    glm::vec3 zStart(x, y, z - halfSize);
    glm::vec3 zEnd(x, y, z + halfSize);
    createEdge(zStart, zEnd, lineThickness, alpha);
    
    // Opcional: agregar una pequeña esfera en el centro
    // Por ahora, solo las líneas son suficientes para visualización
    
    std::cout << "  Created anchor point indicator at (" << x << ", " << y << ", " << z << ")" << std::endl;
}

// ========== Helper para visualizar el eje de un elemento ==========

void StructureBuilder::createAxisIndicator(float x, float y, float z,
                                           float width, float depth, float height,
                                           const std::string& orientation,
                                           const std::string& color) {
    // El eje pasa por el centro del perfil a lo largo de la longitud
    const float lineThickness = 0.03f;
    const float alpha = 1.0f;
    
    glm::vec3 axisStart, axisEnd;
    
    if (orientation == "vertical") {
        // Columna: eje en Z (de abajo hacia arriba)
        axisStart = glm::vec3(x, y, z - height/2.0f);
        axisEnd = glm::vec3(x, y, z + height/2.0f);
        
        std::cout << "  Created VERTICAL axis indicator from Z=" << axisStart.z 
                  << " to Z=" << axisEnd.z << " (length: " << height << "m)" << std::endl;
    } else {
        // Viga: eje en Y (de atrás hacia adelante)
        axisStart = glm::vec3(x, y - depth/2.0f, z);
        axisEnd = glm::vec3(x, y + depth/2.0f, z);
        
        std::cout << "  Created HORIZONTAL axis indicator from Y=" << axisStart.y 
                  << " to Y=" << axisEnd.y << " (length: " << depth << "m)" << std::endl;
    }
    
    // Crear línea del eje
    createEdge(axisStart, axisEnd, lineThickness, alpha);
    
    // Opcional: crear marcador en el punto de inicio (extremo trasero/inferior)
    // Pequeña esfera o cruz para indicar el origen del eje
    const float markerSize = 0.1f;
    glm::vec3 markerStart(axisStart.x, axisStart.y, axisStart.z);
    
    // Marcador en forma de cruz pequeña
    createEdge(markerStart + glm::vec3(-markerSize, 0, 0),
               markerStart + glm::vec3(markerSize, 0, 0),
               lineThickness * 1.5f, alpha);
    createEdge(markerStart + glm::vec3(0, -markerSize, 0),
               markerStart + glm::vec3(0, markerSize, 0),
               lineThickness * 1.5f, alpha);
    createEdge(markerStart + glm::vec3(0, 0, -markerSize),
               markerStart + glm::vec3(0, 0, markerSize),
               lineThickness * 1.5f, alpha);
}

// ========== Helper para crear una arista entre dos vértices ==========

void StructureBuilder::createEdge(const glm::vec3& start, const glm::vec3& end, 
                                   float thickness, float alpha, const glm::vec3& color) {
    // Calcular centro y diferencias
    glm::vec3 center = (start + end) * 0.5f;
    glm::vec3 delta = end - start;
    
    // Determinar qué eje es el dominante (la arista va a lo largo de ese eje)
    float absX = std::abs(delta.x);
    float absY = std::abs(delta.y);
    float absZ = std::abs(delta.z);
    
    Mesh* edge = nullptr;
    
    // createCubeMesh(x, y, z, width, height, depth)
    // width=X, height=Z, depth=Y
    
    if (absX > absY && absX > absZ) {
        // Arista paralela al eje X
        float length = absX;
        if (length < 0.001f) return;
        edge = createCubeMesh(0, 0, 0, length, thickness, thickness);
        // width=length(X), height=thickness(Z), depth=thickness(Y)
    } 
    else if (absY > absX && absY > absZ) {
        // Arista paralela al eje Y
        float length = absY;
        if (length < 0.001f) return;
        edge = createCubeMesh(0, 0, 0, thickness, thickness, length);
        // width=thickness(X), height=thickness(Z), depth=length(Y)
    } 
    else {
        // Arista paralela al eje Z (vertical)
        float length = absZ;
        if (length < 0.001f) return;
        edge = createCubeMesh(0, 0, 0, thickness, length, thickness);
        // width=thickness(X), height=length(Z), depth=thickness(Y)
    }
    
    if (edge) {
        edge->SetPosition(center.x, center.y, center.z);
        // NO aplicar rotaciones - las aristas AABB están naturalmente alineadas
        edge->SetAlpha(alpha);
        edge->SetColor(color.r, color.g, color.b);
        edge->SetTexture("", 1.0f, 1.0f, 0.0f);
        meshes.push_back(std::unique_ptr<Mesh>(edge));
    }
}

void StructureBuilder::createAxisGizmo(const glm::vec3& position, const glm::vec3& rotation) {
    // Eje X (Rojo) - va hacia +X local
    Mesh* axisX = createCubeMesh(0, 0, 0, StructureDefaults::GIZMO_LENGTH, 
                                 StructureDefaults::GIZMO_THICKNESS, 
                                 StructureDefaults::GIZMO_THICKNESS);
    axisX->SetPosition(position.x, position.y, position.z);
    axisX->SetRotation(rotation.x, rotation.y, rotation.z);
    axisX->SetColor(1.0f, 0.0f, 0.0f); // RED
    meshes.push_back(std::unique_ptr<Mesh>(axisX));
    
    // Eje Y (Verde) - va hacia +Y local
    Mesh* axisY = createCubeMesh(0, 0, 0, StructureDefaults::GIZMO_THICKNESS, 
                                 StructureDefaults::GIZMO_LENGTH, 
                                 StructureDefaults::GIZMO_THICKNESS);
    axisY->SetPosition(position.x, position.y, position.z);
    axisY->SetRotation(rotation.x, rotation.y, rotation.z);
    axisY->SetColor(0.0f, 1.0f, 0.0f); // GREEN
    meshes.push_back(std::unique_ptr<Mesh>(axisY));
    
    // Eje Z (Azul) - va hacia +Z local
    Mesh* axisZ = createCubeMesh(0, 0, 0, StructureDefaults::GIZMO_THICKNESS, 
                                 StructureDefaults::GIZMO_THICKNESS, 
                                 StructureDefaults::GIZMO_LENGTH);
    axisZ->SetPosition(position.x, position.y, position.z);
    axisZ->SetRotation(rotation.x, rotation.y, rotation.z);
    axisZ->SetColor(0.0f, 0.0f, 1.0f); // BLUE
    meshes.push_back(std::unique_ptr<Mesh>(axisZ));
}

// ========== Helper para validar dimensiones ==========

bool StructureBuilder::validateDimension(float value, const std::string& name, 
                                        float minVal, float maxVal, 
                                        float defaultVal, float& outValue) {
    if (value < minVal || value > maxVal) {
        std::cerr << "WARNING: " << name << " value " << value 
                  << " is out of range [" << minVal << ", " << maxVal 
                  << "]. Using default: " << defaultVal << std::endl;
        outValue = defaultVal;
        return false;
    }
    outValue = value;
    return true;
}

// ========== Procesar elemento Sun ==========

void StructureBuilder::processSun(QMLElement* sun) {
    std::cout << "Processing Sun element" << std::endl;
    
    // Leer parámetros de fecha y ubicación
    sunConfig.year = sun->getInt("year", 2025);
    sunConfig.month = sun->getInt("month", 6);
    sunConfig.day = sun->getInt("day", 21);
    sunConfig.hour = sun->getFloat("hour", 12.0f);
    sunConfig.latitude = sun->getFloat("latitude", 0.0f);
    sunConfig.longitude = sun->getFloat("longitude", 0.0f);
    sunConfig.intensity = sun->getFloat("intensity", 1.0f);
    sunConfig.distance = sun->getFloat("distance", 100.0f);
    sunConfig.enabled = sun->getBool("enabled", true);
    
    // Calcular posición del sol
    sunConfig = SunCalculator::calculate(sunConfig);
    hasSun = true;
    
    std::cout << "  Date: " << sunConfig.year << "-" 
              << (sunConfig.month < 10 ? "0" : "") << sunConfig.month << "-"
              << (sunConfig.day < 10 ? "0" : "") << sunConfig.day 
              << " " << sunConfig.hour << ":00" << std::endl;
    std::cout << "  Location: Lat=" << sunConfig.latitude 
              << "°, Lon=" << sunConfig.longitude << "°" << std::endl;
    std::cout << "  Sun elevation: " << sunConfig.elevation << "°" << std::endl;
    std::cout << "  Sun azimuth: " << sunConfig.azimuth << "° (from North)" << std::endl;
    std::cout << "  Sun position: (" << sunConfig.position.x << ", " 
              << sunConfig.position.y << ", " << sunConfig.position.z << ")" << std::endl;
}

// ========== Procesar elemento Environment ==========

void StructureBuilder::processEnvironment(QMLElement* environment) {
    std::cout << "Processing Environment element" << std::endl;
    
    // Leer intensidades de luz ambiental
    envConfig.ambientBaseStrength = environment->getFloat("ambientBaseStrength", 0.2f);
    envConfig.ambientSunBoost = environment->getFloat("ambientSunBoost", 0.1f);
    
    // Leer intensidades de luz del cielo
    envConfig.skyLightBase = environment->getFloat("skyLightBase", 0.15f);
    envConfig.skyLightSunBoost = environment->getFloat("skyLightSunBoost", 0.25f);
    
    // Leer intensidad de luz de rebote
    envConfig.groundLightStrength = environment->getFloat("groundLightStrength", 0.15f);
    
    // Leer oclusión ambiental
    envConfig.aoMin = environment->getFloat("aoMin", 0.7f);
    envConfig.aoMax = environment->getFloat("aoMax", 1.0f);
    
    // Leer control de sombras
    envConfig.shadowStrength = environment->getFloat("shadowStrength", 0.7f);
    envConfig.shadowAmbientBoost = environment->getFloat("shadowAmbientBoost", 0.15f);
    
    // Leer colores personalizados (si están definidos)
    envConfig.useCustomColors = environment->getBool("useCustomColors", false);
    
    // TODO: Leer colores RGB personalizados si se implementa soporte para vec3 en QML
    
    hasEnvironment = true;
    
    std::cout << "  Environment configuration:" << std::endl;
    std::cout << "    Ambient base: " << envConfig.ambientBaseStrength << std::endl;
    std::cout << "    Sky light base: " << envConfig.skyLightBase << std::endl;
    std::cout << "    Ground light: " << envConfig.groundLightStrength << std::endl;
    std::cout << "    AO range: " << envConfig.aoMin << " - " << envConfig.aoMax << std::endl;
    std::cout << "    Shadow strength: " << envConfig.shadowStrength << std::endl;
}
