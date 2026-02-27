// Demostración de parámetros configurables de iluminación ambiental
// Este archivo muestra cómo personalizar la iluminación y sombras ambientales

Structure {
    id: "environment_demo"
    
    // Configuración del sol
    Sun {
        year: 2025
        month: 6
        day: 21
        hour: 14.0
        latitude: 0
        longitude: -78.5
    }
    
    // ========== CONFIGURACIÓN DE AMBIENTE ==========
    // Todos los parámetros son opcionales. Si no se especifican, se usan valores por defecto.
    Environment {
        // === LUZ AMBIENTAL ===
        // Controla la luz base que reciben todas las superficies
        ambientBaseStrength: 0.25      // Base: 0.2 (más luz = escena más brillante)
        ambientSunBoost: 0.12          // Boost con sol alto: 0.1
        
        // === LUZ DEL CIELO ===
        // Simula la luz que viene del cielo (hemisférica)
        skyLightBase: 0.18             // Base: 0.15 (luz del cielo)
        skyLightSunBoost: 0.3          // Boost: 0.25 (más intensa al mediodía)
        
        // === LUZ DE REBOTE ===
        // Simula la luz reflejada desde el suelo
        groundLightStrength: 0.18      // Default: 0.15
        
        // === OCLUSIÓN AMBIENTAL (AO) ===
        // Controla el oscurecimiento en rincones y cavidades
        aoMin: 0.75                    // Mínimo: 0.7 (zonas oscuras)
        aoMax: 1.0                     // Máximo: 1.0 (zonas claras)
        
        // === SOMBRAS ===
        // Controla la intensidad y comportamiento de las sombras
        shadowStrength: 0.6            // Intensidad: 0.7 (0.0=sin sombras, 1.0=opacas)
        shadowAmbientBoost: 0.2        // Luz en sombras: 0.15 (luz adicional en áreas sombreadas)
        
        // useCustomColors: false      // Para usar colores personalizados (futuro)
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
    
    // === ESCENA DE PRUEBA ===
    // Varios objetos para ver el efecto de la iluminación
    
    // Cubo grande central
    Box {
        x: 10
        y: 10
        baseZ: 0.1
        width: 3
        depth: 3
        height: 3
        texture: "wall.jpg"
    }
    
    // Torres en las esquinas
    Box {
        x: 5
        y: 5
        baseZ: 0.1
        width: 1.5
        depth: 1.5
        height: 4
        texture: "wall.jpg"
    }
    
    Box {
        x: 15
        y: 5
        baseZ: 0.1
        width: 1.5
        depth: 1.5
        height: 4
        texture: "wall.jpg"
    }
    
    Box {
        x: 5
        y: 15
        baseZ: 0.1
        width: 1.5
        depth: 1.5
        height: 4
        texture: "wall.jpg"
    }
    
    Box {
        x: 15
        y: 15
        baseZ: 0.1
        width: 1.5
        depth: 1.5
        height: 4
        texture: "wall.jpg"
    }
    
    // Muros para proyectar sombras
    Box {
        x: 10
        y: 6
        baseZ: 0.1
        width: 6
        depth: 0.3
        height: 2.5
        texture: "wall.jpg"
    }
    
    Box {
        x: 10
        y: 14
        baseZ: 0.1
        width: 6
        depth: 0.3
        height: 2.5
        texture: "wall.jpg"
    }
}
