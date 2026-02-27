/**
 * @file examples_publisher_observer_patterns.cpp
 * @brief Ejemplos prácticos de patrones Publisher-Observer
 * 
 * Compilar:
 *   g++ -std=c++17 -pthread examples_publisher_observer_patterns.cpp -o examples
 * 
 * Ejecutar:
 *   ./examples
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <functional>
#include <queue>
#include <chrono>
#include <memory>
#include <optional>
#include <map>

// ═══════════════════════════════════════════════════════════════════════════
// EJEMPLO 1: Patrón Base - Observable Simple
// ═══════════════════════════════════════════════════════════════════════════

namespace ejemplo1_base {
    template<typename T>
    class Observable {
    protected:
        std::vector<std::function<void(const T&)>> observers;
        mutable std::mutex mutex;
        
    public:
        virtual ~Observable() = default;
        
        void subscribe(std::function<void(const T&)> callback) {
            std::lock_guard lock(mutex);
            observers.push_back(callback);
        }
        
    protected:
        void notify_all(const T& value) {
            std::lock_guard lock(mutex);
            for (auto& obs : observers) {
                obs(value);
            }
        }
    };
    
    // Subject = Observable que se puede modificar
    template<typename T>
    class Subject : public Observable<T> {
    private:
        T current_value;
        
    public:
        explicit Subject(const T& initial) : current_value(initial) {}
        
        void set(const T& new_value) {
            {
                std::lock_guard lock(this->mutex);
                current_value = new_value;
            }
            this->notify_all(new_value);
        }
        
        T get() const {
            std::lock_guard lock(this->mutex);
            return current_value;
        }
    };
    
    void demo() {
        std::cout << "\n═══════════════════════════════════════════════════════" << std::endl;
        std::cout << "EJEMPLO 1: Observable Base" << std::endl;
        std::cout << "═══════════════════════════════════════════════════════\n" << std::endl;
        
        Subject<int> counter{0};
        
        // Observer 1: Print
        counter.subscribe([](int val) {
            std::cout << "  📊 Observer1: Counter = " << val << std::endl;
        });
        
        // Observer 2: Analytics
        counter.subscribe([](int val) {
            std::cout << "  📈 Observer2: Log to analytics - " << val << std::endl;
        });
        
        // Observer 3: Condition
        counter.subscribe([](int val) {
            if (val > 5) {
                std::cout << "  ⚠️  Observer3: Counter exceeded limit! " << val << std::endl;
            }
        });
        
        for (int i = 1; i <= 8; ++i) {
            counter.set(i);
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
        }
    }
}

// ═══════════════════════════════════════════════════════════════════════════
// EJEMPLO 2: Múltiples Observables - Sistema de Monitoreo
// ═══════════════════════════════════════════════════════════════════════════

namespace ejemplo2_monitoring {
    using ejemplo1_base::Subject;
    
    struct SystemMetrics {
        double cpu_usage;
        double memory_usage;
        int active_connections;
        
        void print() const {
            std::cout << "    CPU: " << cpu_usage << "% | Memory: " 
                      << memory_usage << "% | Connections: " << active_connections << std::endl;
        }
    };
    
    class MonitoringSystem {
    public:
        Subject<double> cpu_usage{0.0};
        Subject<double> memory_usage{0.0};
        Subject<int> active_connections{0};
        
        void setup_observers() {
            std::cout << "\n  Setting up observers..." << std::endl;
            
            // Observer para Dashboard
            cpu_usage.subscribe([this](double val) {
                std::cout << "  🖥️  Dashboard: CPU = " << val << "%" << std::endl;
            });
            
            // Observer para Alertas (solo > 80%)
            cpu_usage.subscribe([](double val) {
                if (val > 80.0) {
                    std::cout << "  🚨 ALERT: CPU crítico! " << val << "%" << std::endl;
                }
            });
            
            // Observer para Memory
            memory_usage.subscribe([](double val) {
                std::cout << "  💾 Memory: " << val << "%" << std::endl;
            });
            
            // Observer correlacionado: Si CPU alta Y Memory alta
            cpu_usage.subscribe([this, count=0](double cpu) mutable {
                if (cpu > 75.0 && memory_usage.get() > 75.0) {
                    std::cout << "  ⚠️  CORRELATED: High CPU and Memory!" << std::endl;
                }
            });
        }
        
        void simulate() {
            std::cout << "\n  Simulating metrics changes..." << std::endl;
            
            const double cpu_values[] = {30.0, 50.0, 85.0, 45.0, 90.0};
            for (double cpu : cpu_values) {
                cpu_usage.set(cpu);
                memory_usage.set(cpu * 0.8);  // Memory correlacionada
                active_connections.set(static_cast<int>(cpu * 2));
                std::this_thread::sleep_for(std::chrono::milliseconds(400));
            }
        }
    };
    
    void demo() {
        std::cout << "\n═══════════════════════════════════════════════════════" << std::endl;
        std::cout << "EJEMPLO 2: Sistema de Monitoreo Multi-Observable" << std::endl;
        std::cout << "═══════════════════════════════════════════════════════\n" << std::endl;
        
        MonitoringSystem system;
        system.setup_observers();
        system.simulate();
    }
}

// ═══════════════════════════════════════════════════════════════════════════
// EJEMPLO 3: Pipeline de Transformación
// ═══════════════════════════════════════════════════════════════════════════

namespace ejemplo3_pipeline {
    using ejemplo1_base::Subject;
    
    struct RawData {
        int value;
        bool valid;
    };
    
    struct ProcessedData {
        double normalized;
        std::string status;
    };
    
    class DataPipeline {
    public:
        Subject<RawData> raw_data{{0, false}};
        Subject<ProcessedData> processed_data{{0.0, "waiting"}};
        
        void setup_pipeline() {
            std::cout << "\n  Setting up pipeline..." << std::endl;
            
            // Stage 1: Validación
            raw_data.subscribe([this](const RawData& raw) {
                std::cout << "  📥 Stage 1: Received raw data (value=" << raw.value 
                          << ", valid=" << (raw.valid ? "yes" : "no") << ")" << std::endl;
                
                if (!raw.valid) {
                    std::cout << "  ❌ Stage 1: Rejecting invalid data" << std::endl;
                    return;
                }
                
                // Stage 2: Procesamiento
                ProcessedData p{raw.value / 100.0, "processed"};
                processed_data.set(p);
            });
            
            // Stage 3: Logging
            processed_data.subscribe([](const ProcessedData& p) {
                std::cout << "  📤 Stage 3: Logging result (normalized=" << p.normalized 
                          << ", status=" << p.status << ")" << std::endl;
            });
            
            // Stage 4: Persistencia
            processed_data.subscribe([](const ProcessedData& p) {
                std::cout << "  💾 Stage 4: Saving to database..." << std::endl;
            });
        }
        
        void process_samples() {
            std::cout << "\n  Processing samples..." << std::endl;
            const RawData samples[] = {
                {150, false},  // Invalid
                {200, true},   // Valid
                {-50, true},   // Valid (negative)
                {500, true},   // Valid (large)
            };
            
            for (const auto& sample : samples) {
                raw_data.set(sample);
                std::this_thread::sleep_for(std::chrono::milliseconds(300));
            }
        }
    };
    
    void demo() {
        std::cout << "\n═══════════════════════════════════════════════════════" << std::endl;
        std::cout << "EJEMPLO 3: Pipeline de Transformación" << std::endl;
        std::cout << "═══════════════════════════════════════════════════════\n" << std::endl;
        
        DataPipeline pipeline;
        pipeline.setup_pipeline();
        pipeline.process_samples();
    }
}

// ═══════════════════════════════════════════════════════════════════════════
// EJEMPLO 4: Filtro y Transformación de Observables
// ═══════════════════════════════════════════════════════════════════════════

namespace ejemplo4_filters {
    using ejemplo1_base::Subject;
    
    template<typename T>
    class FilteredObservable : public Subject<T> {
    private:
        std::function<bool(const T&)> filter;
        
    public:
        explicit FilteredObservable(const T& initial) : Subject<T>(initial) {}
        
        void set_filter(std::function<bool(const T&)> f) {
            filter = f;
        }
        
        void set_with_filter(const T& new_value) {
            if (!filter || filter(new_value)) {
                this->set(new_value);
            } else {
                std::cout << "  🚫 Filtered out value" << std::endl;
            }
        }
    };
    
    void demo() {
        std::cout << "\n═══════════════════════════════════════════════════════" << std::endl;
        std::cout << "EJEMPLO 4: Observable con Filtros" << std::endl;
        std::cout << "═══════════════════════════════════════════════════════\n" << std::endl;
        
        FilteredObservable<int> temperature{20};
        
        // Solo acepta temperaturas entre 15 y 35
        temperature.set_filter([](int val) {
            return val >= 15 && val <= 35;
        });
        
        temperature.subscribe([](int val) {
            std::cout << "  🌡️  Temperature: " << val << "°C" << std::endl;
        });
        
        std::cout << "\n  Intentando setear valores..." << std::endl;
        temperature.set_with_filter(25);  // ✅ Aceptado
        temperature.set_with_filter(-5);  // ❌ Rechazado
        temperature.set_with_filter(30);  // ✅ Aceptado
        temperature.set_with_filter(50);  // ❌ Rechazado
    }
}

// ═══════════════════════════════════════════════════════════════════════════
// EJEMPLO 5: Event Bus - Múltiples Publicadores
// ═══════════════════════════════════════════════════════════════════════════

namespace ejemplo5_eventbus {
    struct Event {
        std::string type;
        std::string data;
        std::chrono::system_clock::time_point timestamp;
    };
    
    class EventBus {
    private:
        std::map<std::string, std::vector<std::function<void(const Event&)>>> handlers;
        mutable std::mutex mutex;
        
    public:
        void publish(const Event& event) {
            std::cout << "  📢 Publishing: " << event.type << " = " << event.data << std::endl;
            
            std::lock_guard lock(mutex);
            if (handlers.count(event.type)) {
                for (auto& handler : handlers[event.type]) {
                    handler(event);
                }
            }
        }
        
        void subscribe(const std::string& event_type, 
                      std::function<void(const Event&)> handler) {
            std::lock_guard lock(mutex);
            handlers[event_type].push_back(handler);
            std::cout << "  ✅ Subscribed to: " << event_type << std::endl;
        }
    };
    
    void demo() {
        std::cout << "\n═══════════════════════════════════════════════════════" << std::endl;
        std::cout << "EJEMPLO 5: Event Bus con Múltiples Publicadores" << std::endl;
        std::cout << "═══════════════════════════════════════════════════════\n" << std::endl;
        
        EventBus bus;
        
        // Suscriptores
        std::cout << "\n  Setting up subscribers..." << std::endl;
        bus.subscribe("user.login", [](const Event& e) {
            std::cout << "    🔐 Auth System: User logged in - " << e.data << std::endl;
        });
        
        bus.subscribe("user.login", [](const Event& e) {
            std::cout << "    📧 Email: Sending welcome email to " << e.data << std::endl;
        });
        
        bus.subscribe("user.logout", [](const Event& e) {
            std::cout << "    🚪 Session: Clearing session for " << e.data << std::endl;
        });
        
        // Publicadores (simulados)
        std::cout << "\n  Simulating events..." << std::endl;
        bus.publish({"user.login", "juan@example.com", {}});
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        
        bus.publish({"user.login", "maria@example.com", {}});
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        
        bus.publish({"user.logout", "juan@example.com", {}});
    }
}

// ═══════════════════════════════════════════════════════════════════════════
// EJEMPLO 6: Comportamiento Hot vs Cold Observable
// ═══════════════════════════════════════════════════════════════════════════

namespace ejemplo6_hot_cold {
    // Hot Observable: Siempre emitiendo
    class HotObservable {
    private:
        std::vector<std::function<void(int)>> observers;
        mutable std::mutex mutex;
        bool running = true;
        std::thread worker;
        
    public:
        HotObservable() {
            std::cout << "  🔥 Hot Observable: Iniciando producción..." << std::endl;
            worker = std::thread([this]() {
                for (int i = 0; i < 5 && running; ++i) {
                    {
                        std::lock_guard lock(mutex);
                        for (auto& obs : observers) {
                            obs(i);
                        }
                    }
                    std::this_thread::sleep_for(std::chrono::milliseconds(300));
                }
            });
        }
        
        ~HotObservable() {
            running = false;
            if (worker.joinable()) worker.join();
        }
        
        void subscribe(std::function<void(int)> callback) {
            std::lock_guard lock(mutex);
            observers.push_back(callback);
        }
    };
    
    // Cold Observable: Solo empieza cuando se subscribe
    class ColdObservable {
    public:
        void subscribe(std::function<void(int)> callback) {
            std::cout << "  ❄️  Cold Observable: Iniciando para este subscriber..." << std::endl;
            std::thread worker([callback]() {
                for (int i = 0; i < 5; ++i) {
                    callback(i);
                    std::this_thread::sleep_for(std::chrono::milliseconds(300));
                }
            });
            worker.detach();
        }
    };
    
    void demo() {
        std::cout << "\n═══════════════════════════════════════════════════════" << std::endl;
        std::cout << "EJEMPLO 6: Hot vs Cold Observables" << std::endl;
        std::cout << "═══════════════════════════════════════════════════════\n" << std::endl;
        
        std::cout << "\n  --- HOT OBSERVABLE ---" << std::endl;
        HotObservable hot;
        std::cout << "  Waiting 500ms before subscribing..." << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        std::cout << "  Subscriber 1 connecting..." << std::endl;
        hot.subscribe([](int val) {
            std::cout << "    Subscriber1 recibe: " << val << std::endl;
        });
        std::this_thread::sleep_for(std::chrono::seconds(2));
        
        std::cout << "\n  --- COLD OBSERVABLE ---" << std::endl;
        ColdObservable cold;
        
        std::cout << "  Subscriber 1 subscribing..." << std::endl;
        cold.subscribe([](int val) {
            std::cout << "    Subscriber1 recibe: " << val << std::endl;
        });
        
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        std::cout << "  Subscriber 2 subscribing (empieza su propia secuencia)..." << std::endl;
        cold.subscribe([](int val) {
            std::cout << "    Subscriber2 recibe: " << val << std::endl;
        });
        
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
}

// ═══════════════════════════════════════════════════════════════════════════
// MAIN
// ═══════════════════════════════════════════════════════════════════════════

int main() {
    std::cout << "\n╔════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║  EJEMPLOS: PATRÓN PUBLISHER-OBSERVER EN C++17         ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════════════════╝" << std::endl;
    
    ejemplo1_base::demo();
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    
    ejemplo2_monitoring::demo();
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    
    ejemplo3_pipeline::demo();
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    
    ejemplo4_filters::demo();
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    
    ejemplo5_eventbus::demo();
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    
    ejemplo6_hot_cold::demo();
    
    std::cout << "\n╔════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║  FIN DE EJEMPLOS                                       ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════════════════╝\n" << std::endl;
    
    return 0;
}
