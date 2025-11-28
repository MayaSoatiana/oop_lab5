#include "list.h"
#include "memory_resource.h"
#include <iostream>
#include <vector>
#include <string>

//example of complex struct
struct Person {
    std::string name;
    int age;
    
    Person(const std::string& n = "", int a = 0) : name(n), age(a) {}
};

std::ostream& operator<<(std::ostream& os, const Person& p) {
    return os << p.name << "(" << p.age << ")";
}

void testWithDefaultResource() {
    std::cout << "=== Test DEFAULT MEMORY RESOURCE ===" << std::endl;
    
    LinkedList<int> list;
    std::cout << "List created with default memory resource" << std::endl;
    
    std::cout << "push_back(1)...";
    list.push_back(1);
    std::cout << " OK" << std::endl;
    
    std::cout << "push_back(2)...";
    list.push_back(2);
    std::cout << " OK" << std::endl;
    
    std::cout << "push_front(0)...";
    list.push_front(0);
    std::cout << " OK" << std::endl;
    
    // std::cout << " ";
    for (auto it = list.begin(); it != list.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
    size_t count = 0;
    for (auto it = list.begin(); it != list.end(); ++it) count++;
    std::cout << "List size: " << count << std::endl;
}

void testWithCustomMemoryResource() {
    std::cout << "\n===Test with CUSTOM MEMORY RESOURCE ===" << std::endl;
    
    // Create custom memory resource with 1KB pool
    MemoryResource custom_resource(1024);
    std::cout << "Custom memory resource created (pool size: 1024 bytes)" << std::endl;
    
    LinkedList<int> custom_list(&custom_resource);
    std::cout << "List created custom memory resource" << std::endl;
    
    // Test with multiple elements
    std::cout << "Add element 10, 20, 30, 40, 50..." << std::endl;
    for (int i = 1; i <= 5; ++i) {
        custom_list.push_back(i * 10);
    }
    
    std::cout << "custom list: ";
    for (auto it = custom_list.begin(); it != custom_list.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
    
    std::cout << "Add 0 in the begining...";
    custom_list.push_front(0);
    std::cout << " OK" << std::endl;
    
    std::cout << "after push_front(0): ";
    for (auto it = custom_list.begin(); it != custom_list.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
    
    std::cout << "Delete first element...";
    custom_list.pop_front();
    std::cout << " OK" << std::endl;
    
    std::cout << "Delete last element...";
    custom_list.pop_back();
    std::cout << " OK" << std::endl;
    
    std::cout << "Finally ";
    for (auto it = custom_list.begin(); it != custom_list.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
}

void testComplexTypeWithPMR() {
    std::cout << "\n=== Test with COMPLEX TYPE and PMR ===" << std::endl;
    
    LinkedList<Person> person_list;
    std::cout << "List Person ceated" << std::endl;
    
    std::cout << "Add people..." << std::endl;
    person_list.emplace_back("Alice", 25);
    person_list.emplace_back("Bob", 30);
    person_list.emplace_front("Charlie", 35);
    
    std::cout << "List people: ";
    for (auto it = person_list.begin(); it != person_list.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
    
    MemoryResource person_resource(2048);
    LinkedList<Person> custom_person_list(&person_resource);
    std::cout << "\nCustom Person list created" << std::endl;
    
    custom_person_list.emplace_back("David", 40);
    custom_person_list.emplace_back("Eve", 28);
    
    std::cout << "Custom Person List: ";
    for (auto it = custom_person_list.begin(); it != custom_person_list.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
}

void testMoveOperations() {
    std::cout << "\n=== Test MOVE OPERATIONS ===" << std::endl;
    
    LinkedList<int> original_list;
    for (int i = 1; i <= 3; ++i) {
        original_list.push_back(i * 100);
    }
    
    std::cout << "Original list: ";
    for (auto it = original_list.begin(); it != original_list.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
    
    LinkedList<int> moved_list = std::move(original_list);
    std::cout << "after move constructor:" << std::endl;
    std::cout << "Moved list: ";
    for (auto it = moved_list.begin(); it != moved_list.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
    
    std::cout << "Original list empty: " << (original_list.empty() ? "yes" : "no") << std::endl;
    
}

void testEdgeCases() {
    std::cout << "\n===Test edge cases===" << std::endl;
    
    MemoryResource edge_resource(512);
    LinkedList<int> edge_list(&edge_resource);
    
    std::cout << "Test empty list:" << std::endl;
    std::cout << "List empty: " << (edge_list.empty() ? "yes" : "no") << std::endl;
    
    std::cout << "Add one element...";
    edge_list.push_back(42);
    std::cout << " OK" << std::endl;
    std::cout << "List empty: " << (edge_list.empty() ? "yes" : "no") << std::endl;
    std::cout << "Only element: " << *edge_list.begin() << std::endl;
    
    std::cout << "Delete element...";
    edge_list.pop_back();
    std::cout << " OK" << std::endl;
    std::cout << "List empty: " << (edge_list.empty() ? "yes" : "no") << std::endl;
    
    std::cout << "Test clear()...";
    edge_list.push_back(1);
    edge_list.push_back(2);
    edge_list.clear();
    std::cout << " OK" << std::endl;
    std::cout << "After clear List empty: " << (edge_list.empty() ? "yes" : "no") << std::endl;
}

int main() {
    try {
        testWithDefaultResource();
        testWithCustomMemoryResource();
        testComplexTypeWithPMR();
        testMoveOperations();
        testEdgeCases();
        
        std::cout << "\n=== All test successful ===" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "\n!!! Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}