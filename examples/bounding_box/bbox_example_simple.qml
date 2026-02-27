// Ejemplo simple de bounding box visible
// Este archivo demuestra cómo usar showBoundingBox: true

Structure {
    id: "simple_bbox_example"
    
    Sun {
        year: 2025
        month: 6
        day: 21
        hour: 14.0
    }
    
    // Piso
    Box {
        x: 5
        y: 5
        baseZ: 0
        width: 10
        depth: 10
        height: 0.1
        texture: "wall.jpg"
    }
    
    // Cubo rotado con bounding box visible
    Box {
        id: "my_cube"
        x: 5
        y: 5
        baseZ: 0.1
        width: 2
        depth: 2
        height: 2
        rotY: 45           // Rotación de 45 grados
        texture: "wall.jpg"
        showBoundingBox: true  // ← Muestra el bounding box
    }
}
