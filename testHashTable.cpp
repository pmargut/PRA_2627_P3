#include <iostream>
#include "HashTable.h"

int main() {
    // Test HashTable
    HashTable<int> ht(5);
    ht.insert("One", 1);
    ht.insert("Two", 2);
    ht.insert("Five", 5);
    ht.insert("Six", 6);
    std::cout << ht << std::endl;

    std::cout << "search(Two) = " << ht.search("Two") << std::endl;
    std::cout << "ht[Six]     = " << ht["Six"] << std::endl;
    std::cout << "remove(Five)= " << ht.remove("Five") << std::endl;
    std::cout << "entries     = " << ht.entries() << std::endl;

    try { ht.insert("One", 11); } catch (std::runtime_error &e) { std::cout << e.what() << std::endl; }
    try { ht.search("Zzz"); }     catch (std::runtime_error &e) { std::cout << e.what() << std::endl; }
    return 0;
}
