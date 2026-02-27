Structure {
    id: "orientation_demo"
    
    // Floor (horizontal por defecto)
    Floor {
        id: "floor1"
        x: 10
        y: 10
        baseZ: 0
        width: 20       // 20m en X
        length: 20      // 20m en Y
        thickness: 0.1  // 0.1m en Z (perfil)
    }
    
    // ============================================
    // COLUMNAS VERTICALES (orientation: vertical)
    // ============================================
    
    // Columna trasera-izquierda
    Column {
        id: "col1"
        orientation: vertical
        x: 2
        y: 2
        baseZ: 0
        width: 0.3     // 0.3m en X (perfil)
        height: 0.3    // 0.3m en Y (perfil)
        length: 3.0    // 3.0m en Z (longitud vertical)
    }
    
    // Columna trasera-derecha
    Column {
        id: "col2"
        orientation: vertical
        x: 18
        y: 2
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 3.0
    }
    
    // Columna delantera-izquierda
    Column {
        id: "col3"
        orientation: vertical
        x: 2
        y: 18
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 3.0
    }
    
    // Columna delantera-derecha
    Column {
        id: "col4"
        orientation: vertical
        x: 18
        y: 18
        baseZ: 0
        width: 0.3
        height: 0.3
        length: 3.0
    }
    
    // ============================================
    // VIGAS HORIZONTALES (orientation: horizontal)
    // ============================================
    
    // Viga trasera (dirección Y)
    Beam {
        id: "beam1"
        orientation: horizontal
        x: 10
        y: 2
        z: 3.5
        width: 0.2     // 0.2m en X (perfil)
        height: 0.3    // 0.3m en Z (perfil)
        length: 16.0   // 16m en Y (longitud)
    }
    
    // Viga delantera (dirección Y)
    Beam {
        id: "beam2"
        orientation: horizontal
        x: 10
        y: 18
        z: 3.5
        width: 0.2
        height: 0.3
        length: 16.0
    }
    
    // Viga lateral izquierda (dirección Y, pero rotada 90° para ir en X)
    Beam {
        id: "beam3"
        orientation: horizontal
        x: 2
        y: 10
        z: 3.5
        width: 0.2
        height: 0.3
        length: 16.0
        rotZ: 90    // Rotación para ir en dirección X
    }
    
    // Viga lateral derecha (dirección Y, rotada para ir en X)
    Beam {
        id: "beam4"
        orientation: horizontal
        x: 18
        y: 10
        z: 3.5
        width: 0.2
        height: 0.3
        length: 16.0
        rotZ: 90
    }
    
    // ============================================
    // VIGA INCLINADA (cercha diagonal)
    // ============================================
    
    // Diagonal de cercha (viga inclinada)
    Beam {
        id: "truss1"
        orientation: horizontal
        x: 10
        y: 10
        z: 3.0
        width: 0.15
        height: 0.15
        length: 12.0
        rotX: 30    // Inclinación 30°
        rotZ: 45    // Diagonal en planta
        showAxis: true
        showSupportPoint: true
    }
    
    // ============================================
    // ELEMENTOS DE DEMOSTRACIÓN
    // ============================================
    
    // Cubo de referencia (sin orientación específica)
    Box {
        id: "ref_cube"
        x: 10
        y: 10
        baseZ: 0.1
        width: 0.5
        height: 0.5
        depth: 0.5
        showBoundingBox: true
    }
}
