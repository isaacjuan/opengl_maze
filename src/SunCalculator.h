#ifndef SUN_CALCULATOR_H
#define SUN_CALCULATOR_H

#include <glm/glm.hpp>
#include <cmath>
#include <ctime>

// Configuración del ambiente e iluminación
struct EnvironmentConfig {
    // Intensidades de luz ambiental (0.0 - 1.0)
    float ambientBaseStrength = 0.2f;     // Luz ambiental base mínima
    float ambientSunBoost = 0.1f;         // Boost adicional con sol alto
    
    // Intensidades de luz del cielo (0.0 - 1.0)
    float skyLightBase = 0.15f;           // Luz del cielo base
    float skyLightSunBoost = 0.25f;       // Boost con sol alto
    
    // Intensidad de luz de rebote (0.0 - 1.0)
    float groundLightStrength = 0.15f;    // Luz reflejada del suelo
    
    // Oclusión ambiental (0.0 - 1.0)
    float aoMin = 0.7f;                   // Mínimo factor AO (zonas oscuras)
    float aoMax = 1.0f;                   // Máximo factor AO (zonas claras)
    
    // Control de sombras
    float shadowStrength = 0.7f;          // Intensidad de las sombras (0.0 = sin sombras, 1.0 = sombras opacas)
    float shadowAmbientBoost = 0.15f;     // Luz adicional en zonas de sombra
    
    // Colores de ambiente
    bool useCustomColors = false;
    glm::vec3 sunriseColor = glm::vec3(1.0f, 0.6f, 0.4f);   // Color amanecer/atardecer
    glm::vec3 middayColor = glm::vec3(0.8f, 0.8f, 0.85f);   // Color mediodía
    glm::vec3 skyColor = glm::vec3(0.53f, 0.81f, 0.92f);    // Color del cielo
};

// Configuración del sol basada en fecha, hora y ubicación
struct SunConfig {
    // Parámetros de entrada
    int year = 2025;
    int month = 6;        // 1-12
    int day = 21;         // 1-31
    float hour = 12.0f;   // 0-24 (con decimales para minutos)
    float latitude = 0.0f;   // -90 a 90 (negativo = sur)
    float longitude = 0.0f;  // -180 a 180 (negativo = oeste)
    
    // Parámetros opcionales
    float intensity = 1.0f;     // Intensidad de la luz (0-1)
    float distance = 100.0f;    // Distancia del sol desde el origen
    bool enabled = true;
    
    // Resultado calculado
    glm::vec3 position = glm::vec3(0.0f, 0.0f, 50.0f);
    glm::vec3 direction = glm::vec3(0.0f, 0.0f, -1.0f);
    float elevation = 0.0f;  // Ángulo sobre horizonte en grados
    float azimuth = 0.0f;    // Ángulo desde norte (0-360)
};

class SunCalculator {
public:
    // Calcular posición del sol basándose en fecha, hora y ubicación
    static SunConfig calculate(const SunConfig& config);
    
    // Obtener posición del sol en coordenadas cartesianas desde el centro de la escena
    static glm::vec3 getSunPosition(const SunConfig& config, const glm::vec3& sceneCenter = glm::vec3(11.0f, 11.0f, 0.0f));
    
    // Obtener dirección de la luz (desde el sol hacia la escena)
    static glm::vec3 getLightDirection(const SunConfig& config);
    
private:
    // Calcular día juliano
    static double julianDay(int year, int month, int day, float hour);
    
    // Calcular ángulo solar (elevación y azimut)
    static void calculateSunPosition(double jd, float latitude, float longitude, 
                                     float& elevation, float& azimuth);
    
    // Constantes astronómicas
    static constexpr double PI = 3.14159265358979323846;
    static constexpr double DEG_TO_RAD = PI / 180.0;
    static constexpr double RAD_TO_DEG = 180.0 / PI;
};

#endif // SUN_CALCULATOR_H
