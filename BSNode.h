#ifndef BSNODE_H
#define BSNODE_H

#include <ostream>

template <typename T>
class BSNode {
    public:
        T elem;                 // elemento almacenado en el nodo
        BSNode<T>* left;        // nodo sucesor izquierdo
        BSNode<T>* right;       // nodo sucesor derecho

        // Constructor: por defecto los sucesores son nullptr
        BSNode(T elem, BSNode<T>* left = nullptr, BSNode<T>* right = nullptr)
            : elem(elem), left(left), right(right) {}

        // Imprime el elemento del nodo
        friend std::ostream& operator<<(std::ostream &out, const BSNode<T> &bsn) {
            out << bsn.elem;
            return out;
        }
};

#endif
