Structure {
    // Ejemplo: Base plana con dos cubos rotados 45° en eje X, apilados
    // Los cubos se posicionan usando bindings que consideran el bounding box
    
    // Base plana 20x20
    Box {
        id: base
        x: 10
        y: 10
        baseZ: 0
        width: 20
        depth: 20
        height: 0.2
        texture: "textures/wood.jpg"
    }
    
    // Primer cubo rotado 45 grados en eje X
    Box {
        id: cube1
        x: 10
        y: 10
        baseZ: base.top
        width: 2
        depth: 2
        height: 2
        rotX: 45
        rotZ:90
        texture: "textures/brick.jpg"
        showBoundingBox: false
    }
    
    // Segundo cubo rotado 45 grados en eje X, apilado sobre el primero
    Box {
        id: cube2
        x: 10
        y: 10
        baseZ: cube1.top
        width: 2
        depth: 2
        height: 2
        rotX: 45
        texture: "textures/metal.jpg"
        showBoundingBox: false
    }
    
    // Cubo de referencia sin rotación (para comparar)
    Box {
        id: columna1
        x: 14
        y: 10
        baseZ: base.top
        width: 0.2
        depth: 0.2
        height: 2
        texture: "textures/brick.jpg"
        //alpha: 0.5
    }
    Box {
        id: viga1
        x: 14
        y: 11
        baseZ: columna1.top
        width: 0.2
        depth: 3
        height: 0.22
        rotX: 25
        texture: "textures/brick.jpg"
        //alpha: 0.5
    }
    Box {
        id: vigah
        x: 14
        y: viga1.left   
        baseZ: columna1.top
        width: 0.2
        depth: 6
        height: 0.22
        texture: "textures/brick.jpg"
        //alpha: 0.5
    }
    
    // Iluminación para ver mejor las rotaciones
    Sun {
        elevation: 50
        azimuth: 135
    }
    
    Environment {
        ambientBaseStrength: 0.3
        skyLightBase: 0.2
        shadowStrength: 0.6
    }
}
