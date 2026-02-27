#include <iostream>
#include <vector>
#include <functional>
#include <string>

// Clase Genérica para cualquier propiedad de tu lenguaje 3D
template <typename T>
class ObservableProperty {
private:
    T value;
    std::vector<std::function<void(const T&)>> observers;

public:
    ObservableProperty(T initialValue) : value(initialValue) {}

    // Suscribir un callback (ej: el renderizador o el actualizador de física)
    void subscribe(std::function<void(const T&)> callback) {
        observers.push_back(callback);
    }

    // El corazón del Binding: Cambia el valor y dispara las actualizaciones
    void set(const T& newValue) {
        if (value != newValue) { // Solo notifica si el valor realmente cambió
            value = newValue;
            for (const auto& callback : observers) {
                callback(value);
            }
        }
    }

    const T& get() const { return value; }
};

// Ejemplo de una estructura simple para representar coordenadas
struct Vector3 {
    float x, y, z;
    bool operator!=(const Vector3& other) const {
        return x != other.x || y != other.y || z != other.z;
    }
};
