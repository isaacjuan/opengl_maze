// ============================================
// DEMOSTRACIÓN: VOLADIZOS CON DIFERENTES OFFSETS
// Ejemplo 4 - Voladizos en Cantilever
// ============================================

Structure {
    id: "cantilever_demo"
    
    // Base del suelo
    Floor {
        id: "floor"
        x: 10
        y: 10
        baseZ: 0
        width: 20
        length: 20
        thickness: 0.1
    }
    
    // ============================================
    // COLUMNA PRINCIPAL
    // ============================================
    
    Column {
        id: "main_column"
        orientation: vertical
        baseZ: 0
        width: 0.4
        height: 0.4
        length: 5.0
        x: 10
        y: 10
        showAxis: true
    }
    
    // ============================================
    // VOLADIZOS CON DIFERENTES PROPORCIONES
    // ============================================
    
    // Voladizo 1: Offset mínimo (0.5m) - voladizo largo frontal
    Beam {
        id: "cantilever1"
        orientation: horizontal
        supportOn: "main_column"
        support: 4.5
        supportOffset: 0.5        // Apoyo cerca del extremo trasero
        length: 4.0               // 0.5m atrás, 3.5m adelante
        width: 0.2
        height: 0.3
        rotZ: 0
        showAxis: true
        showSupportPoint: true
    }
    
    // Voladizo 2: Offset 1/3 - equilibrado hacia adelante
    Beam {
        id: "cantilever2"
        orientation: horizontal
        supportOn: "main_column"
        support: 3.8
        supportOffset: 1.33       // 1.33m atrás, 2.67m adelante
        length: 4.0
        width: 0.2
        height: 0.3
        rotZ: 45
        showAxis: true
        showSupportPoint: true
    }
    
    // Voladizo 3: Offset central (2.0m) - doble voladizo simétrico
    Beam {
        id: "cantilever3"
        orientation: horizontal
        supportOn: "main_column"
        support: 3.1
        supportOffset: 2.0        // 2m atrás, 2m adelante
        length: 4.0
        width: 0.2
        height: 0.3
        rotZ: 90
        showAxis: true
        showSupportPoint: true
    }
    
    // Voladizo 4: Offset 2/3 - equilibrado hacia atrás
    Beam {
        id: "cantilever4"
        orientation: horizontal
        supportOn: "main_column"
        support: 2.4
        supportOffset: 2.67       // 2.67m atrás, 1.33m adelante
        length: 4.0
        width: 0.2
        height: 0.3
        rotZ: 135
        showAxis: true
        showSupportPoint: true
    }
    
    // Voladizo 5: Offset máximo (3.5m) - voladizo largo trasero
    Beam {
        id: "cantilever5"
        orientation: horizontal
        supportOn: "main_column"
        support: 1.7
        supportOffset: 3.5        // 3.5m atrás, 0.5m adelante
        length: 4.0
        width: 0.2
        height: 0.3
        rotZ: 180
        showAxis: true
        showSupportPoint: true
    }
    
    // Voladizo 6: Offset en extremo (4.0m) - todo el voladizo hacia atrás
    Beam {
        id: "cantilever6"
        orientation: horizontal
        supportOn: "main_column"
        support: 1.0
        supportOffset: 4.0        // 4m atrás, 0m adelante
        length: 4.0
        width: 0.2
        height: 0.3
        rotZ: 225
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // ELEMENTOS DE REFERENCIA
    // ============================================
    
    // Marcador de origen
    Box {
        id: "origin"
        x: 0
        y: 0
        baseZ: 0
        width: 0.2
        height: 0.2
        depth: 0.2
        showBoundingBox: true
    }
    
    // ============================================
    // ILUMINACIÓN
    // ============================================
    
    Sun {
        elevation: 60
        azimuth: 120
    }
    
    Environment {
        ambientBaseStrength: 0.4
        skyLightBase: 0.3
        shadowStrength: 0.6
    }
}
