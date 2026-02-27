#include "ReactiveProperty.h"
#include <iostream>
#include <cassert>
#include <string>

int main() {
    std::cout << "Testing Reactive System..." << std::endl;

    // 1. Test Basic Observable
    Observable<float> width(10.0f);
    Observable<float> height(20.0f);
    
    float area = 0.0f;
    
    // 2. Manual Computed Logic (MVP style)
    auto updateArea = [&](float) {
        area = width.get() * height.get();
        std::cout << "  Area updated to: " << area << std::endl;
    };
    
    width.subscribe(updateArea);
    height.subscribe(updateArea);
    
    // Initial calculation
    updateArea(0); 
    assert(area == 200.0f);

    // Change Width
    std::cout << "Changing width to 15..." << std::endl;
    width.set(15.0f);
    assert(area == 300.0f); // 15 * 20

    // Change Height
    std::cout << "Changing height to 2..." << std::endl;
    height.set(2.0f);
    assert(area == 30.0f); // 15 * 2

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
