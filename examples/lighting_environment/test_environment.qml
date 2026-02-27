// Test de sistema de ambiente parametrizado
// Demuestra cómo configurar la iluminación ambiental desde QML

Structure {
    id: "test_environment"
    
    Sun {
        year: 2025
        month: 6
        day: 21
        hour: 14.0
        latitude: 0
        longitude: -78.5
    }
    
    // Configuración de ambiente personalizada
    /*Environment {
        // Luz ambiental base
        ambientBaseStrength: 0.3
        ambientSunBoost: 0.15
        
        // Luz del cielo
        skyLightBase: 0.2
        skyLightSunBoost: 0.3
        
        // Luz de rebote del suelo
        groundLightStrength: 0.2
        
        // Oclusión ambiental
        aoMin: 0.6
        aoMax: 1.0
        
        // Sombras
        shadowStrength: 0.5
        shadowAmbientBoost: 0.2
    }*/
    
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
    
    // Cubos de prueba
    Box {
        x: 8
        y: 8
        baseZ: 0.1
        width: 2
        depth: 2
        height: 2
        texture: "wall.jpg"
    }
    
    Box {
        x: 12
        y: 8
        baseZ: 0.1
        width: 2
        depth: 2
        height: 2
        texture: "wall.jpg"
    }
    
    Box {
        x: 10
        y: 12
        baseZ: 0.1
        width: 2
        depth: 2
        height: 3
        texture: "wall.jpg"
    }
}
