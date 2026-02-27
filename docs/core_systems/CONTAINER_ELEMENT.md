# Container - Elemento Contenedor Abstracto

## Descripción

`Container` es un elemento abstracto que **no renderiza geometría visual**, pero sirve para **agrupar y transformar** otros elementos estructurales.

## Propósito

- **Agrupación lógica**: Organizar elementos relacionados
- **Transformaciones compartidas**: Aplicar posición, rotación y escala a un grupo de elementos
- **Sistemas de coordenadas locales**: Crear jerarquías de transformación
- **Anidamiento**: Containers pueden contener otros Containers

## Propiedades Soportadas

```qml
Container {
    id: "nombre_identificador"   // Opcional: identificador
    
    // Posición (coordenadas locales relativas al padre)
    x: 0.0          // Posición en eje X
    y: 0.0          // Posición en eje Y  
    z: 0.0          // Posición en eje Z
    
    // Rotación (en grados)
    rotX: 0.0       // Rotación alrededor del eje X
    rotY: 0.0       // Rotación alrededor del eje Y
    rotZ: 0.0       // Rotación alrededor del eje Z
    
    // Escala (actualmente no implementada, pero preparada)
    // width: 1.0   // Ancho del espacio del contenedor
    // depth: 1.0   // Profundidad del espacio del contenedor
    // height: 1.0  // Altura del espacio del contenedor
    
    // Elementos hijos
    Column { ... }
    Beam { ... }
    Container { ... }
    // etc.
}
```

## Características

### 1. No Renderiza Geometría

A diferencia de `Beam`, `Column`, o `Floor`, el `Container` **no crea ningún mesh visible**. Es puramente organizacional.

### 2. Transformación Jerárquica

Todos los elementos hijos heredan las transformaciones del Container:

```qml
Container {
    x: 10
    y: 5
    rotZ: 45    // Rotación de 45° en Z
    
    Column {
        x: 2    // Esta posición es RELATIVA al Container
        y: 0    // Se transforma: posición + rotación del padre
    }
}
```

### 3. Anidamiento Infinito

Puedes anidar Containers dentro de otros Containers:

```qml
Container {
    x: 5
    rotZ: 30
    
    Container {
        x: 3
        rotZ: 45    // Rotación total: 30° + 45° = 75°
        
        Column {
            x: 1    // Posición transformada dos veces
        }
    }
}
```

### 4. Compatible con Grid y Repeater

Puedes usar `Grid` y `Repeater` dentro de un Container:

```qml
Container {
    rotZ: 20
    
    Grid {
        rows: 3
        columns: 3
        spacing: 2
        
        Column { ... }
    }
}
```

## Casos de Uso

### 1. Estructura Repetida con Orientación Diferente

```qml
Structure {
    // Torre norte
    Container {
        id: "north_tower"
        x: 0
        y: 0
        
        Column { x: 0; y: 0; height: 5 }
        Column { x: 2; y: 0; height: 5 }
        Beam { x: 1; z: 5; width: 2.6 }
    }
    
    // Torre este (rotada 90°)
    Container {
        id: "east_tower"
        x: 10
        y: 10
        rotZ: 90
        
        // Misma estructura, pero rotada
        Column { x: 0; y: 0; height: 5 }
        Column { x: 2; y: 0; height: 5 }
        Beam { x: 1; z: 5; width: 2.6 }
    }
}
```

### 2. Estructura Modular Compleja

```qml
Container {
    id: "warehouse_section"
    
    // Columnas
    Grid {
        rows: 4
        columns: 4
        spacing: 5
        Column { height: 6 }
    }
    
    // Vigas horizontales en un subgrupo
    Container {
        z: 6
        
        Beam { x: 2.5; width: 20 }
        Beam { x: 2.5; y: 5; width: 20 }
        // ... más vigas
    }
}
```

### 3. Piezas con Articulaciones/Ángulos

```qml
Container {
    id: "angled_beam_support"
    x: 10
    y: 10
    
    Column {
        height: 5
    }
    
    // Viga inclinada partiendo desde arriba de la columna
    Container {
        z: 5
        rotY: -30
        
        Beam {
            width: 6
        }
    }
}
```

## Diferencias con Structure/Row

- **Structure**: Contenedor raíz, no tiene transformación
- **Row**: Contenedor simple sin transformación (legado)
- **Container**: Contenedor con transformación completa (posición + rotación)

## Implementación Interna

```cpp
// En StructureBuilder::processElement():

bool isPrism = (element->type == "Floor" || 
                element->type == "Column" || 
                element->type == "Beam" || 
                element->type == "Rafter" || 
                element->type == "Container");  // ← Incluido

if (isPrism) {
    currentTransform = calculateLocalTransform(element, parentTransform);
}

// Container entra en la lista de contenedores:
if (element->type == "Container" || element->type == "Structure" || ...) {
    // Solo procesar hijos, sin crear geometría
    std::cout << "Processing container: " << element->type << std::endl;
}
```

## Resumen

✅ **Container** = Agrupación + Transformación  
✅ No renderiza geometría  
✅ Soporta: posición (x,y,z), rotación (rotX, rotY, rotZ)  
✅ Anidamiento ilimitado  
✅ Compatible con Grid, Repeater, y todos los elementos  
✅ Perfecto para estructuras modulares y sistemas de coordenadas locales  

## Archivo de Prueba

Ver `structure_container_test.qml` para ejemplos completos.
