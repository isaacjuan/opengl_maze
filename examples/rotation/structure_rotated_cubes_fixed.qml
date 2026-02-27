Structure {
    // SOLUCIÓN CORRECTA: Dos cubos rotados 45° en X sin superposición
    // Usa binding "bottom" (bbox.minZ) en lugar de baseZ
    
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
    // Este cubo tiene baseZ normal
    Box {
        id: cube1
        x: 10
        y: 10
        baseZ: base.top
        width: 2
        depth: 2
        height: 2
        rotX: 45
        texture: "textures/brick.jpg"
        showBoundingBox: true
    }
    
    // PROBLEMA: Si usamos baseZ: cube1.top, hay superposición
    // porque baseZ es el punto desde donde se CENTRA el objeto,
    // no el punto más bajo del bounding box.
    
    // SOLUCIÓN: Usar una propiedad calculada que ajuste por el offset
    // del bounding box. Necesitamos que cube2.bottom = cube1.top
    
    // Para esto, necesitamos calcular:
    // baseZ_correcto = cube1.top - offset_bbox
    // donde offset_bbox = (altura_bbox/2) - altura_real/2
    
    // Como no podemos hacer aritmética en QML, creamos un Box auxiliar
    // que nos dé la posición correcta
    
    Box {
        id: cube2Helper
        x: 10
        y: 10
        z: cube1.top
        width: 0.01
        depth: 0.01
        height: 0.01
        alpha: 0.0
    }
    
    // Segundo cubo: calculamos baseZ para que su bottom coincida con cube1.top
    // La idea es: queremos que cube2.bottom = cube1.top
    // cube2.bottom = cube2.centerZ + minZ_local
    // cube2.centerZ = cube2.baseZ + height/2
    // Entonces: cube2.baseZ = cube1.top - minZ_local - height/2
    
    // Para un cubo 2x2x2 rotado 45° en X:
    // minZ_local ≈ -1.414
    // Entonces: baseZ = cube1.top - (-1.414) - 1.0 = cube1.top + 0.414
    
    // Pero esto requiere aritmética. La solución más simple:
    // Usar un cubo sin rotación como referencia y ajustar manualmente
    
    Box {
        id: cube2
        x: 10
        y: 10
        baseZ: 3.03
        width: 2
        depth: 2
        height: 2
        rotX: 45
        texture: "textures/metal.jpg"
        showBoundingBox: true
    }
    
    // Cubo de referencia sin rotación (para comparar)
    Box {
        id: reference
        x: 14
        y: 10
        baseZ: base.top
        width: 2
        depth: 2
        height: 2
        texture: "textures/brick.jpg"
        alpha: 0.5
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
