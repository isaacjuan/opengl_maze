// Ejemplo: Escena nocturna / ambiente oscuro
// Demuestra cómo crear una atmósfera oscura y dramática

Structure {
    id: "environment_dark"
    
    Sun {
        year: 2025
        month: 12
        day: 21
        hour: 18.0  // Atardecer
        latitude: 0
        longitude: -78.5
    }
    
    // Configuración para ambiente oscuro
    Environment {
        // Luz ambiental muy baja
        ambientBaseStrength: 0.08      // Muy baja (default: 0.2)
        ambientSunBoost: 0.05          // Poco boost (default: 0.1)
        
        // Luz del cielo reducida
        skyLightBase: 0.08             // Cielo oscuro (default: 0.15)
        skyLightSunBoost: 0.1          // Poco boost (default: 0.25)
        
        // Menos luz de rebote
        groundLightStrength: 0.08      // Rebote bajo (default: 0.15)
        
        // AO más pronunciado (más contraste)
        aoMin: 0.5                     // Sombras más oscuras (default: 0.7)
        aoMax: 1.0
        
        // Sombras más intensas
        shadowStrength: 0.9            // Sombras muy oscuras (default: 0.7)
        shadowAmbientBoost: 0.08       // Poca luz en sombras (default: 0.15)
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
    
    // Estructura para probar iluminación oscura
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
        x: 7
        y: 7
        baseZ: 0.1
        width: 1
        depth: 1
        height: 5
        texture: "wall.jpg"
    }
    
    Box {
        x: 13
        y: 13
        baseZ: 0.1
        width: 1
        depth: 1
        height: 5
        texture: "wall.jpg"
    }
}
