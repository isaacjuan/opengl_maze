// Demostración de iluminación dinámica según hora del día
// INSTRUCCIONES: Cambia el valor de "hour" y recarga (tecla R) para ver los cambios

Structure {
    id: "lighting_demo"
    
    // ================================================
    // PRUEBA ESTOS VALORES DE HORA:
    // ================================================
    // hour: 6.0   -> Amanecer temprano (tonos naranjas/dorados)
    // hour: 8.0   -> Mañana (transición cálido -> neutro)
    // hour: 12.0  -> Mediodía (tonos grises neutros, sombras cortas)
    // hour: 16.0  -> Tarde (transición neutro -> cálido)
    // hour: 18.0  -> Atardecer (tonos naranjas/rojos)
    // hour: 20.0  -> Crepúsculo (muy bajo, tonos rojizos)
    
    Sun {
        year: 2025
        month: 6        // Verano (días largos)
        day: 21         // Solsticio
        hour: 7.0       // <-- CAMBIA ESTE VALOR
        latitude: 40.4  // Madrid
        longitude: -3.7
        intensity: 1.0
    }
    
    // Suelo amplio para ver la luz ambiental
    Box {
        x: 11
        y: 11
        z: 0
        width: 35
        depth: 35
        height: 0.1
        texture: "wall.jpg"
    }
    
    // Torre central alta
    Box {
        x: 11
        y: 11
        baseZ: 0
        width: 1.5
        depth: 1.5
        height: 6.0
        texture: "wall.jpg"
    }
    
    // Muros para proyectar sombras
    Box {
        x: 6
        y: 11
        baseZ: 0
        width: 0.4
        depth: 3.0
        height: 4.0
        texture: "wall.jpg"
    }
    
    Box {
        x: 16
        y: 11
        baseZ: 0
        width: 0.4
        depth: 3.0
        height: 4.0
        texture: "wall.jpg"
    }
    
    // Columnas en círculo para ver dirección de luz
    Box {
        x: 11
        y: 6
        baseZ: 0
        width: 0.5
        depth: 0.5
        height: 3.0
        texture: "wall.jpg"
    }
    
    Box {
        x: 14
        y: 8
        baseZ: 0
        width: 0.5
        depth: 0.5
        height: 3.0
        texture: "wall.jpg"
    }
    
    Box {
        x: 16
        y: 11
        baseZ: 0
        width: 0.5
        depth: 0.5
        height: 3.0
        texture: "wall.jpg"
    }
    
    Box {
        x: 14
        y: 14
        baseZ: 0
        width: 0.5
        depth: 0.5
        height: 3.0
        texture: "wall.jpg"
    }
    
    Box {
        x: 11
        y: 16
        baseZ: 0
        width: 0.5
        depth: 0.5
        height: 3.0
        texture: "wall.jpg"
    }
    
    Box {
        x: 8
        y: 14
        baseZ: 0
        width: 0.5
        depth: 0.5
        height: 3.0
        texture: "wall.jpg"
    }
    
    Box {
        x: 6
        y: 11
        baseZ: 0
        width: 0.5
        depth: 0.5
        height: 3.0
        texture: "wall.jpg"
    }
    
    Box {
        x: 8
        y: 8
        baseZ: 0
        width: 0.5
        depth: 0.5
        height: 3.0
        texture: "wall.jpg"
    }
    
    // Plataformas a diferentes alturas
    Box {
        x: 5
        y: 5
        z: 1.5
        width: 2.0
        depth: 2.0
        height: 0.2
        texture: "wall.jpg"
    }
    
    Box {
        x: 17
        y: 17
        z: 2.5
        width: 2.0
        depth: 2.0
        height: 0.2
        texture: "wall.jpg"
    }
}
