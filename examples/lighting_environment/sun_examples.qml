// Ejemplos de diferentes configuraciones solares
// Puedes copiar estos ejemplos a tu archivo QML

// ========================================
// EJEMPLO 1: Amanecer en Madrid (verano)
// ========================================
Sun {
    year: 2025
    month: 6        // Junio
    day: 21         // Solsticio de verano
    hour: 7.0       // 7:00 AM - Amanecer
    latitude: 40.4  // Madrid
    longitude: -3.7
    intensity: 0.8  // Luz más suave del amanecer
}

// ========================================
// EJEMPLO 2: Mediodía en Buenos Aires
// ========================================
Sun {
    year: 2025
    month: 12       // Diciembre
    day: 21         // Solsticio de verano (hemisferio sur)
    hour: 12.0      // Mediodía
    latitude: -34.6 // Buenos Aires (negativo = sur)
    longitude: -58.4
    intensity: 1.0
}

// ========================================
// EJEMPLO 3: Atardecer en Nueva York
// ========================================
Sun {
    year: 2025
    month: 9        // Septiembre
    day: 22         // Equinoccio de otoño
    hour: 18.5      // 6:30 PM - Atardecer
    latitude: 40.7  // Nueva York
    longitude: -74.0
    intensity: 0.9
}

// ========================================
// EJEMPLO 4: Mediodía en Ecuador (equinoccio)
// ========================================
Sun {
    year: 2025
    month: 3        // Marzo
    day: 20         // Equinoccio de primavera
    hour: 12.0      // Mediodía
    latitude: 0.0   // Ecuador (latitud 0)
    longitude: -78.5 // Quito
    intensity: 1.0  // Sol muy intenso
}

// ========================================
// EJEMPLO 5: Invierno en Londres (día corto)
// ========================================
Sun {
    year: 2025
    month: 12       // Diciembre
    day: 21         // Solsticio de invierno
    hour: 12.0      // Mediodía
    latitude: 51.5  // Londres
    longitude: -0.1
    intensity: 0.6  // Sol bajo, menos intenso
}

// ========================================
// EJEMPLO 6: Medianoche en Noruega (sol de medianoche)
// ========================================
Sun {
    year: 2025
    month: 6        // Junio
    day: 21         // Solsticio de verano
    hour: 0.0       // Medianoche
    latitude: 69.6  // Tromsø, Noruega (círculo polar ártico)
    longitude: 18.9
    intensity: 0.5  // Sol visible pero bajo en el horizonte
}

// ========================================
// NOTAS SOBRE PARÁMETROS:
// ========================================
// - latitude: -90 a 90 (negativo = hemisferio sur)
// - longitude: -180 a 180 (negativo = oeste de Greenwich)
// - hour: 0.0 a 24.0 (decimales = minutos: 12.5 = 12:30)
// - month: 1 a 12 (1=enero, 12=diciembre)
// - day: 1 a 31
// - intensity: 0.0 a 1.0 (brillo de la luz)
// - distance: distancia del sol desde el centro (default 100.0)
