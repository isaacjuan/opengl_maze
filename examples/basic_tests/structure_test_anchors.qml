// Test de anchors (no soportado aún)
Structure {
    id: "test_anchors"
    
    Floor {
        y: 0
        thickness: 0.05
    }
    
    // Esta columna tiene anchors - debería mostrar warning
    Column {
        anchors.bottom: mainFloor
        x: 5
        z: 5
        width: 0.3
        depth: 0.3
        height: 2.0
    }
    
    // Esta columna no tiene anchors - debería funcionar
    Column {
        x: 15
        z: 5
        width: 0.3
        depth: 0.3
        height: 2.0
        baseY: 0
    }
}
