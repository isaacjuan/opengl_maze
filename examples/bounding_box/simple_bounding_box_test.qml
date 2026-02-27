// Test de bounding box con rotaciones
// Demuestra las propiedades automáticas para elementos rotados:
// - lowestPoint / lowestZ: punto más bajo considerando rotación
// - highestPoint / highestZ: punto más alto considerando rotación
// - vertexOffset: distancia desde baseZ al vértice más bajo
// - boundWidth / maxWidth: ancho del bounding box
// - boundDepth / maxDepth: profundidad del bounding box
// - boundHeight / maxHeight: altura del bounding box
// - boundLeft, boundRight, boundFront, boundBack: bordes del bounding box

Structure {
    id: "test_bounding_box"
    
    Sun {
        year: 2025
        month: 6
        day: 20
        hour: 12.0
        latitude: 0
        longitude: -78.5
    }
    
    // Piso de referencia
    Box {
        id: "floor"
        x: 10
        y: 10
        baseZ: 0
        width: 20
        depth: 20
        height: 0.1
        texture: "wall.jpg"
    }
    
    // === Ejemplo 1: Cubo rotado 45° en Y posándose en un vértice ===
    
   
    // Cubo rotado 45° que se posa sobre la plataforma en un vértice
    // SIN necesidad de cálculos manuales!
    Box {
        id: "diamond_cube"
        x: floor.centerX
        y: floor.centerY
        baseZ: floor.top
        width: 2
        depth: 2
        height: 2
        texture: "wall.jpg"
        rotY: 45
    }
    
    
}
