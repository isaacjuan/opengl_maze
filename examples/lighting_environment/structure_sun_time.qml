// Comparación de diferentes momentos del día en Madrid
// Cambia el valor de "hour" para ver cómo cambia la iluminación

Structure {
    id: "sun_time_comparison"
    
    // ====================================
    // PRUEBA DIFERENTES HORAS:
    // ====================================
    // hour: 7.0   -> Amanecer (sol bajo, sombras largas)
    // hour: 12.0  -> Mediodía (sol alto, sombras cortas)
    // hour: 18.0  -> Atardecer (sol bajo, sombras largas)
    // hour: 0.0   -> Medianoche (sin luz solar)
    
    Sun {
        year: 2025
        month: 12        // Verano
        day: 15
        hour: 9.15      // 3:00 PM - Tarde
        latitude: 0.2  // Madrid
        longitude: 75.7
        intensity: 1.0
    }
    
    // Suelo grande
    Box {
        width: 40
        depth: 40
        height: 0.1
        texture: "wall.jpg"
    }
    
    // Torre central para ver sombra
    Box {
        x: 11
        y: 11
        baseZ: 0
        width: 1.0
        depth: 1.0
        height: 8.0
        texture: "wall.jpg"
    }
    
    // Anillo de columnas para ver dirección de sombras
    Box {
        x: 11
        y: 5
        baseZ: 0
        width: 0.5
        depth: 0.5
        height: 3.0
        texture: "wall.jpg"
    }
    
    Box {
        x: 17
        y: 11
        baseZ: 0
        width: 0.5
        depth: 0.5
        height: 3.0
        texture: "wall.jpg"
    }
    
    Box {
        x: 11
        y: 17
        baseZ: 0
        width: 0.5
        depth: 0.5
        height: 3.0
        texture: "wall.jpg"
    }
    
    Box {
        x: 5
        y: 11
        baseZ: 0
        width: 0.5
        depth: 0.5
        height: 3.0
        texture: "wall.jpg"
    }
    
    // Muros en X para más detalle
    Box {
        x: 7
        y: 7
        baseZ: 0
        width: 0.4
        depth: 0.4
        height: 2.5
        texture: "wall.jpg"
    }
    
    Box {
        x: 15
        y: 7
        baseZ: 0
        width: 0.4
        depth: 0.4
        height: 2.5
        texture: "wall.jpg"
    }
    
    Box {
        x: 7
        y: 15
        baseZ: 0
        width: 0.4
        depth: 0.4
        height: 2.5
        texture: "wall.jpg"
    }
    
    Box {
        x: 15
        y: 15
        baseZ: 0
        width: 0.4
        depth: 0.4
        height: 2.5
        texture: "wall.jpg"
    }
}
