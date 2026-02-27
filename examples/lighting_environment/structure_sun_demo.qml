// Ejemplo de iluminación solar realista
// Usando el objeto Sun para simular diferentes momentos del día y ubicaciones

Structure {
    id: "sun_demo"
    
    // Configuración del sol
    // Ejemplo: Solsticio de verano en Madrid (21 junio, mediodía)
    Sun {
        // Fecha
        year: 2025
        month: 6        // Junio
        day: 21         // Solsticio de verano
        hour: 12.0      // Mediodía (puede usar decimales: 12.5 = 12:30)
        
        // Ubicación geográfica
        latitude: 40.4   // Madrid, España (positivo = norte, negativo = sur)
        longitude: -3.7  // Madrid, España (positivo = este, negativo = oeste)
        
        // Parámetros opcionales
        intensity: 1.0   // Intensidad de la luz (0.0 - 1.0)
        distance: 100.0  // Distancia del sol desde el centro de la escena
        enabled: true    // Activar/desactivar
    }
    
    // Suelo grande para ver bien las sombras
    Box {
        x: 11
        y: 11
        z: 0
        width: 30
        depth: 30
        height: 0.1
        texture: "wall.jpg"
    }
    
    // Columnas en diferentes posiciones para ver dirección de sombras
    Box {
        x: 5
        y: 5
        baseZ: 0
        width: 0.5
        depth: 0.5
        height: 4.0
        texture: "wall.jpg"
    }
    
    Box {
        x: 17
        y: 5
        baseZ: 0
        width: 0.5
        depth: 0.5
        height: 4.0
        texture: "wall.jpg"
    }
    
    Box {
        x: 5
        y: 17
        baseZ: 0
        width: 0.5
        depth: 0.5
        height: 4.0
        texture: "wall.jpg"
    }
    
    Box {
        x: 17
        y: 17
        baseZ: 0
        width: 0.5
        depth: 0.5
        height: 4.0
        texture: "wall.jpg"
    }
    
    // Muro horizontal para proyectar sombra
    Box {
        x: 11
        y: 11
        z: 2.0
        width: 8
        depth: 0.3
        height: 2.0
        texture: "wall.jpg"
    }
}
