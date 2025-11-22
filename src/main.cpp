#include <iostream>
#include <string>
#include "fixed_block_resource.h"
#include "dynamic_array.h"
#include "iterator.h"


int main() {
    CustomMemoryResource my_res(1024);
    
    std::pmr::polymorphic_allocator<int> int_alloc(&my_res);
    
    DynamicArray<int> int_vec(int_alloc);
    
    int_vec.push_back(10);
    int_vec.push_back(20);
    int_vec.push_back(30);

    std::cout << "Int elements: ";
    for (auto it = int_vec.begin(); it != int_vec.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n";

    return 0;
}