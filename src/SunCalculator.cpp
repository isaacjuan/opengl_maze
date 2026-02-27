#include "SunCalculator.h"
#include <cmath>
#include <iostream>

// Calcular día juliano - usado para cálculos astronómicos
// hour se interpreta como HORA SOLAR LOCAL
double SunCalculator::julianDay(int year, int month, int day, float hour) {
    // Ajustar mes y año para el algoritmo
    int a = (14 - month) / 12;
    int y = year + 4800 - a;
    int m = month + 12 * a - 3;
    
    // Día juliano para mediodía UT (Universal Time, en Greenwich)
    double jd = day + (153 * m + 2) / 5 + 365 * y + y / 4 - y / 100 + y / 400 - 32045;
    
    // Ajustar por hora del día
    // Nota: 'hour' se interpreta como hora solar local
    // Para simplificar, asumimos que hour=12 es mediodía solar
    jd += (hour - 12.0) / 24.0;
    
    return jd;
}

// Calcular posición del sol (elevación y azimut)
void SunCalculator::calculateSunPosition(double jd, float latitude, float longitude,
                                         float& elevation, float& azimuth) {
    // Días desde J2000.0
    double n = jd - 2451545.0;
    
    // Longitud solar media
    double L = fmod(280.460 + 0.9856474 * n, 360.0);
    
    // Anomalía media
    double g = fmod(357.528 + 0.9856003 * n, 360.0);
    double g_rad = g * DEG_TO_RAD;
    
    // Longitud eclíptica del sol
    double lambda = L + 1.915 * sin(g_rad) + 0.020 * sin(2 * g_rad);
    double lambda_rad = lambda * DEG_TO_RAD;
    
    // Oblicuidad de la eclíptica
    double epsilon = 23.439 - 0.0000004 * n;
    double epsilon_rad = epsilon * DEG_TO_RAD;
    
    // Ascensión recta
    double alpha = atan2(cos(epsilon_rad) * sin(lambda_rad), cos(lambda_rad));
    
    // Declinación
    double delta = asin(sin(epsilon_rad) * sin(lambda_rad));
    
    // Calcular ángulo horario desde la fracción del día
    // Interpretamos 'hour' como hora solar local:
    // - H = 0° a mediodía solar (hour=12)
    // - H = -15° por cada hora antes del mediodía
    // - H = +15° por cada hora después del mediodía
    double jd_midnight = floor(jd - 0.5) + 0.5;  // JD a medianoche UT del día actual
    double dayFraction = jd - jd_midnight;  // Fracción del día desde medianoche (0 a 1)
    double H = 15.0 * (dayFraction * 24.0 - 12.0);  // Ángulo horario en grados
    
    // Normalizar H al rango -180 a +180 (mediodía solar = 0)
    while (H > 180.0) H -= 360.0;
    while (H < -180.0) H += 360.0;
    
    double H_rad = H * DEG_TO_RAD;
    double lat_rad = latitude * DEG_TO_RAD;
    
    // Elevación (altura sobre el horizonte)
    double sin_alt = sin(lat_rad) * sin(delta) + cos(lat_rad) * cos(delta) * cos(H_rad);
    elevation = asin(sin_alt) * RAD_TO_DEG;
    
    // Azimut (desde norte, sentido horario)
    double cos_A = (sin(delta) - sin(lat_rad) * sin_alt) / (cos(lat_rad) * cos(asin(sin_alt)));
    double A = acos(std::max(-1.0, std::min(1.0, cos_A))) * RAD_TO_DEG;
    
    // Ajustar azimut según el ángulo horario
    if (sin(H_rad) > 0) {
        azimuth = 360.0 - A;
    } else {
        azimuth = A;
    }
}

// Calcular configuración completa del sol
SunConfig SunCalculator::calculate(const SunConfig& config) {
    SunConfig result = config;
    
    if (!config.enabled) {
        return result;
    }
    
    // Calcular día juliano
    double jd = julianDay(config.year, config.month, config.day, config.hour);
    
    // Calcular elevación y azimut
    calculateSunPosition(jd, config.latitude, config.longitude, 
                        result.elevation, result.azimuth);
    
    // Convertir elevación y azimut a coordenadas cartesianas
    // Azimut: 0° = norte, 90° = este, 180° = sur, 270° = oeste
    // Elevación: 0° = horizonte, 90° = cenit
    
    float elevation_rad = result.elevation * DEG_TO_RAD;
    float azimuth_rad = result.azimuth * DEG_TO_RAD;
    
    // Convertir a coordenadas cartesianas (Y apunta al norte, X al este, Z arriba)
    float x = config.distance * cos(elevation_rad) * sin(azimuth_rad);
    float y = config.distance * cos(elevation_rad) * cos(azimuth_rad);
    float z = config.distance * sin(elevation_rad);
    
    result.position = glm::vec3(x, y, z);
    
    // Dirección de la luz (normalizada, apunta desde el sol hacia el origen)
    result.direction = -glm::normalize(result.position);
    
    return result;
}

// Obtener posición del sol en coordenadas del mundo
glm::vec3 SunCalculator::getSunPosition(const SunConfig& config, const glm::vec3& sceneCenter) {
    SunConfig calculated = calculate(config);
    return sceneCenter + calculated.position;
}

// Obtener dirección de la luz
glm::vec3 SunCalculator::getLightDirection(const SunConfig& config) {
    SunConfig calculated = calculate(config);
    return calculated.direction;
}
