// Test de sintaxis compacta con punto y coma
Structure {
    id: "compact_syntax_test"
    
    Sun {
        year: 2025; month: 6; day: 21; hour: 15.0
        latitude: 40.4; longitude: -3.7
    }
    
    // Suelo
    Box { width: 30; depth: 30; height: 0.1; texture: "wall.jpg" }
    
    // Torre central
    Box { x: 11; y: 11; baseZ: 0; width: 1.0; depth: 1.0; height: 5.0; texture: "wall.jpg" }
    
    // Columnas en círculo
    Box { x: 11; y: 6;  baseZ: 0; width: 0.5; depth: 0.5; height: 3.0; texture: "wall.jpg" }
    Box { x: 15; y: 8;  baseZ: 0; width: 0.5; depth: 0.5; height: 3.0; texture: "wall.jpg" }
    Box { x: 17; y: 11; baseZ: 0; width: 0.5; depth: 0.5; height: 3.0; texture: "wall.jpg" }
    Box { x: 15; y: 14; baseZ: 0; width: 0.5; depth: 0.5; height: 3.0; texture: "wall.jpg" }
    Box { x: 11; y: 16; baseZ: 0; width: 0.5; depth: 0.5; height: 3.0; texture: "wall.jpg" }
    Box { x: 7;  y: 14; baseZ: 0; width: 0.5; depth: 0.5; height: 3.0; texture: "wall.jpg" }
    Box { x: 5;  y: 11; baseZ: 0; width: 0.5; depth: 0.5; height: 3.0; texture: "wall.jpg" }
    Box { x: 7;  y: 8;  baseZ: 0; width: 0.5; depth: 0.5; height: 3.0; texture: "wall.jpg" }
    
    // Plataformas
    Box { x: 5; y: 5; z: 1.5; width: 2.0; depth: 2.0; height: 0.2; texture: "wall.jpg" }
    Box { x: 17; y: 17; z: 2.5; width: 2.0; depth: 2.0; height: 0.2; texture: "wall.jpg" }
}
