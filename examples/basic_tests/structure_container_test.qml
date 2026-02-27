// Ejemplo de uso de Container como elemento abstracto
// Container no renderiza geometría, solo agrupa y transforma elementos hijos

Structure {
    id: "container_demo"
    
    // Piso base
    Floor {
        z: 0
        thickness: 0.1
    }
    
    // Container básico sin transformación - solo agrupa elementos
    Container {
        id: "basic_group"
        x: 5
        y: 5
        z: 0
        
        Column {
            x: 0
            y: 0
            baseZ: 0
            width: 0.3
            depth: 0.3
            height: 3
        }
        
        Column {
            x: 2
            y: 0
            baseZ: 0
            width: 0.3
            depth: 0.3
            height: 3
        }
        
        Beam {
            x: 1
            y: 0
            z: 3
            width: 2.6
            height: 0.3
            depth: 0.3
        }
    }
    
    // Container con rotación - todos los hijos heredan la rotación
    Container {
        id: "rotated_group"
        x: 10
        y: 10
        z: 0
        rotZ: 45
        
        Column {
            x: 0
            y: 0
            baseZ: 0
            width: 0.3
            depth: 0.3
            height: 4
        }
        
        Column {
            x: 3
            y: 0
            baseZ: 0
            width: 0.3
            depth: 0.3
            height: 4
        }
        
        // Este beam está en el sistema de coordenadas rotado del Container
        Beam {
            x: 1.5
            y: 0
            z: 4
            width: 3.6
            height: 0.4
            depth: 0.4
        }
    }
    
    // Container anidado - Container dentro de otro Container
    Container {
        id: "parent_container"
        x: 15
        y: 5
        z: 0
        rotZ: 30
        
        Column {
            x: 0
            y: 0
            baseZ: 0
            width: 0.4
            depth: 0.4
            height: 5
        }
        
        // Container hijo con su propia rotación
        Container {
            id: "child_container"
            x: 0
            y: 0
            z: 5
            rotX: 45
            
            Beam {
                x: 0
                y: 0
                z: 0
                width: 3
                height: 0.3
                depth: 0.3
            }
            
            Beam {
                x: 0
                y: 0
                z: 1
                width: 2
                height: 0.3
                depth: 0.3
                rotZ: 90
            }
        }
    }
    
    // Container con múltiples niveles de anidamiento
    Container {
        id: "complex_structure"
        x: 5
        y: 15
        z: 0
        
        // Nivel 1: Columnas base
        Column {
            x: 0
            y: 0
            baseZ: 0
            width: 0.5
            depth: 0.5
            height: 6
        }
        
        // Nivel 2: Container para estructura superior
        Container {
            id: "upper_section"
            x: 0
            y: 0
            z: 6
            rotZ: 15
            
            Beam {
                x: 0
                y: 0
                z: 0
                width: 4
                height: 0.4
                depth: 0.4
            }
            
            // Nivel 3: Container para detalles
            Container {
                id: "details"
                x: 2
                y: 0
                z: 0.5
                rotY: 30
                
                Column {
                    x: 0
                    y: 0
                    baseZ: -0.5
                    width: 0.2
                    depth: 0.2
                    height: 2
                }
            }
        }
    }
    
    // Ejemplo con Grid dentro de Container
    Container {
        id: "grid_container"
        x: 12
        y: 15
        z: 0
        rotZ: 20
        
        Grid {
            rows: 2
            columns: 2
            spacing: 3
            x: 0
            y: 0
            
            Column {
                baseZ: 0
                width: 0.3
                depth: 0.3
                height: 3.5
            }
        }
        
        // Vigas conectoras en el sistema rotado
        Beam {
            x: 1.5
            y: 0
            z: 3.5
            width: 3.6
            height: 0.3
            depth: 0.3
        }
        
        Beam {
            x: 0
            y: 1.5
            z: 3.5
            width: 3.6
            height: 0.3
            depth: 0.3
            rotZ: 90
        }
    }
}
