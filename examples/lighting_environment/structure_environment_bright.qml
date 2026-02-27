// Ejemplo: Escena brillante / día soleado
// Demuestra una escena muy iluminada y vibrante

Structure {
    id: "environment_bright"
    
    Sun {
        year: 2025
        month: 6
        day: 21
        hour: 12.0  // Mediodía
        latitude: 0
        longitude: -78.5
    }
    
    // Configuración para ambiente muy iluminado
    Environment {
        // Luz ambiental alta
        ambientBaseStrength: 0.35      // Muy brillante (default: 0.2)
        ambientSunBoost: 0.15          // Boost fuerte (default: 0.1)
        
        // Luz del cielo intensa
        skyLightBase: 0.25             // Cielo brillante (default: 0.15)
        skyLightSunBoost: 0.35         // Boost alto (default: 0.25)
        
        // Mucha luz de rebote
        groundLightStrength: 0.25      // Rebote alto (default: 0.15)
        
        // AO suave (poco contraste)
        aoMin: 0.85                    // Sombras suaves (default: 0.7)
        aoMax: 1.0
        
        // Sombras suaves
        shadowStrength: 0.4            // Sombras ligeras (default: 0.7)
        shadowAmbientBoost: 0.25       // Mucha luz en sombras (default: 0.15)
    }
    
    // Piso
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
    
    // Estructura para probar iluminación brillante
    Box {
        x: 10
        y: 10
        baseZ: 0.1
        width: 3
        depth: 3
        height: 3
        texture: "wall.jpg"
    }
    
    Box {
        x: 6
        y: 8
        baseZ: 0.1
        width: 2
        depth: 2
        height: 4
        texture: "wall.jpg"
    }
    
    Box {
        x: 14
        y: 12
        baseZ: 0.1
        width: 2
        depth: 2
        height: 4
        texture: "wall.jpg"
    }
    
    // Objeto rotado para ver el efecto en superficies anguladas
    Box {
        x: 10
        y: 6
        baseZ: 0.1
        width: 2
        depth: 2
        height: 2
        rotY: 45
        texture: "wall.jpg"
        showBoundingBox: true
    }
}
