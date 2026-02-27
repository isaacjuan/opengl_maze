#pragma once

#include <vector>
#include <functional>
#include <memory>
#include <algorithm>
#include <iostream>

// Forward declaration
template<typename T>
class Observable;

// Base interface for anything that can be subscribed to
template<typename T>
class IReadonlyObservable {
public:
    using Callback = std::function<void(const T&)>;
    virtual ~IReadonlyObservable() = default;
    virtual void subscribe(Callback callback) = 0;
    virtual T get() const = 0;
};

// Standard Observable Property (Read/Write)
template<typename T>
class Observable : public IReadonlyObservable<T> {
protected:
    T value;
    std::vector<typename IReadonlyObservable<T>::Callback> observers;

public:
    Observable(T initialValue) : value(initialValue) {}
    
    // Explicitly allow default constructor if T allows it
    Observable() : value(T()) {}

    void set(const T& newValue) {
        if (value != newValue) {
            value = newValue;
            notify();
        }
    }

    // Force notification even if value hasn't changed (useful for triggers)
    void notify() {
        for (const auto& callback : observers) {
            callback(value);
        }
    }

    T get() const override {
        return value;
    }

    void subscribe(typename IReadonlyObservable<T>::Callback callback) override {
        observers.push_back(callback);
        // Optional: Notify immediately on subscribe? 
        // Typically reactive systems notify initial state, but let's stick to explicit updates for now.
        // callback(value); 
    }
};

// Computed Property (Read-only, derived from other observables)
// e.g. Computed<float> top([&](){ return z.get() + height.get(); }, {&z, &height});
template<typename T>
class Computed : public Observable<T> {
private:
    std::function<T()> computeFunc;

public:
    // Constructor takes a lambda for calculation and a list of dependencies
    template<typename... Deps>
    Computed(std::function<T()> func, std::initializer_list<IReadonlyObservable<T>*> dependencies) // Simplified for same type
        : Observable<T>(T()) // Initialize with default
    {
        computeFunc = func;
        
        // Subscribe to all dependencies
        for (auto* dep : dependencies) {
            dep->subscribe([this](const T&) {
                this->recompute();
            });
        }
        
        // Initial computation
        recompute();
    }
    
    // Detailed constructor for mixed types would require type erasure or variadic templates.
    // For this MVP, we will assume manual wiring or a simplified "Binder" class.
    
    Computed(std::function<T()> func) : Observable<T>(T()), computeFunc(func) {
        recompute();
    }

    void addDependency(std::shared_ptr<void> dep, std::function<void(std::function<void()>)> subscriber) {
         subscriber([this]() { this->recompute(); });
    }

    void recompute() {
        T newValue = computeFunc();
        this->set(newValue); // Will notify own observers if changed
    }
};
