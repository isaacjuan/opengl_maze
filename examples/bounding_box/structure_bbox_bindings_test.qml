Structure {
    // Test de bindings con bounding boxes
    // Ahora left, right, front, back, top, bottom usan automáticamente el bounding box
    
    // Piso base
    Box {
        id: floor
        x: 10
        y: 10
        baseZ: 0
        width: 20
        depth: 20
        height: 0.1
        texture: "textures/wood.jpg"
    }
    
    // Caja base rotada 45 grados en Z
    Box {
        id: base
        x: 10
        y: 10
        baseZ: floor.top
        width: 2
        depth: 2
        height: 1
        rotZ: 45
        texture: "textures/brick.jpg"
        showBoundingBox: true  // Mostrar bounding box para ver los límites reales
    }
    
    // PRUEBA 1: Box colocada en "left" (debería estar en el borde izquierdo del bbox)
    Box {
        id: leftBox
        x: base.left  // Binding usa bbox.minX automáticamente
        y: 10
        baseZ: floor.top
        width: 1
        depth: 1
        height: 1
        texture: "textures/metal.jpg"
    }
    
    // PRUEBA 2: Box colocada en "right" (debería estar en el borde derecho del bbox)
    Box {
        id: rightBox
        x: base.right  // Binding usa bbox.maxX automáticamente
        y: 10
        baseZ: floor.top
        width: 1
        depth: 1
        height: 1
        texture: "textures/metal.jpg"
    }
    
    // PRUEBA 3: Box colocada en "front" (debería estar en el borde frontal del bbox)
    Box {
        id: frontBox
        x: 10
        y: base.front  // Binding usa bbox.minY automáticamente
        baseZ: floor.top
        width: 1
        depth: 1
        height: 1
        texture: "textures/metal.jpg"
    }
    
    // PRUEBA 4: Box colocada en "back" (debería estar en el borde trasero del bbox)
    Box {
        id: backBox
        x: 10
        y: base.back  // Binding usa bbox.maxY automáticamente
        baseZ: floor.top
        width: 1
        depth: 1
        height: 1
        texture: "textures/metal.jpg"
    }
    
    // PRUEBA 5: Box colocada en "top" (debería estar sobre el punto más alto del bbox)
    Box {
        id: topBox
        x: 10
        y: 10
        baseZ: base.top  // Binding usa bbox.maxZ automáticamente
        width: 1.5
        depth: 1.5
        height: 0.5
        texture: "textures/brick.jpg"
    }
    
    // Ejemplo más complejo: Caja rotada en múltiples ejes
    Box {
        id: complex
        x: 15
        y: 15
        baseZ: floor.top
        width: 2
        depth: 1
        height: 1.5
        rotX: 30
        rotY: 20
        rotZ: 45
        texture: "textures/wood.jpg"
        showBoundingBox: true
    }
    
    // Box sobre la caja compleja (sin interferencia)
    Box {
        id: onComplex
        x: 15
        y: 15
        baseZ: complex.top  // Usa el punto más alto del bbox rotado
        width: 1
        depth: 1
        height: 0.8
        texture: "textures/metal.jpg"
    }
    
    // Iluminación
    Sun {
        elevation: 45
        azimuth: 135
    }
    
    Environment {
        ambientBaseStrength: 0.3
        skyLightBase: 0.2
        shadowStrength: 0.6
    }
}
