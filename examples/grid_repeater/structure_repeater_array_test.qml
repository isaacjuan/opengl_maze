// Test simple para verificar el Repeater con arrays
Structure {
    id: "repeater_array_test"
    
    Floor {
        id: "floor"
        x: 10
        y: 10
        baseZ: 0
        width: 20
        length: 20
        thickness: 0.1
    }
    
    // Columna principal
    Column {
        id: "main_column"
        orientation: vertical
        x: 10
        y: 10
        baseZ: 0
        width: 0.5
        height: 0.5