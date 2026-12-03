#include <iostream>
#include "BSTree.h"
#include "BSTreeDict.h"

int main() {
    // --- Test de BSTree<int> ---
    BSTree<int> t;
    int v[] = {50, 30, 70, 20, 40, 60, 80};
    for (int x : v) t.insert(x);
    std::cout << "Arbol: " << t << " (size = " << t.size() << ")" << std::endl;
    std::cout << "search(40) = " << t.search(40) << std::endl;
    t.remove(50);   // nodo con dos hijos
    t.remove(20);   // hoja
    std::cout << "Tras remove(50), remove(20): " << t << " (size = " << t.size() << ")" << std::endl;
    try { t.insert(30); }  catch (std::runtime_error &e) { std::cout << e.what() << std::endl; }
    try { t.remove(999); } catch (std::runtime_error &e) { std::cout << e.what() << std::endl; }

    // --- Test de BSTreeDict<int> ---
    BSTreeDict<int> d;
    d.insert("One", 1);
    d.insert("Two", 2);
    d.insert("Five", 5);
    d.insert("Six", 6);
    std::cout << std::endl << d << std::endl;

    std::cout << "search(Two) = " << d.search("Two") << std::endl;
    std::cout << "d[Six]      = " << d["Six"] << std::endl;
    std::cout << "remove(Five)= " << d.remove("Five") << std::endl;
    std::cout << "entries     = " << d.entries() << std::endl;
    std::cout << d << std::endl;

    try { d.insert("One", 11); } catch (std::runtime_error &e) { std::cout << e.what() << std::endl; }
    try { d.search("Zzz"); }     catch (std::runtime_error &e) { std::cout << e.what() << std::endl; }
    try { d.remove("Zzz"); }     catch (std::runtime_error &e) { std::cout << e.what() << std::endl; }
    return 0;
}
