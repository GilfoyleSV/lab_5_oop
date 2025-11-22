#include <iostream>
#include <string>
#include "fixed_block_resource.h"
#include "dynamic_array.h"

struct ComplexData {
    int id;
    double value;
    char name[10];

    friend std::ostream& operator<<(std::ostream& os, const ComplexData& d) {
        return os << "{id:" << d.id << ", val:" << d.value << ", name:" << d.name << "}";
    }
};

int main() {
    std::cout << "=== Start Demo ===\n";

    CustomMemoryResource my_res(1024);
    
    std::pmr::polymorphic_allocator<int> int_alloc(&my_res);
    std::pmr::polymorphic_allocator<ComplexData> complex_alloc(&my_res);
    
    {
        std::cout << "\n--- Integer Container ---\n";
        DynamicArray<int> int_vec(int_alloc);
        
        int_vec.push_back(10);
        int_vec.push_back(20);
        int_vec.push_back(30);

        std::cout << "Int elements: ";
        for (auto it = int_vec.begin(); it != int_vec.end(); ++it) {
            std::cout << *it << " ";
        }
        std::cout << "\n";
        
    }

    {
        std::cout << "\n--- Complex Structure Container ---\n";
        DynamicArray<ComplexData> complex_vec(complex_alloc);

        complex_vec.push_back({1, 3.14, "Alpha"});
        complex_vec.push_back({2, 6.28, "Beta"});

        std::cout << "Complex elements:\n";
        for (auto it = complex_vec.begin(); it != complex_vec.end(); ++it) {
            std::cout << *it << "\n";
        }
    }

    std::cout << "\n=== End Demo (Resource destructor follows) ===\n";
    return 0;
}