#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T>
class BSTree {

    private:
        int nelem;              // numero de elementos almacenados
        BSNode<T>* root;        // nodo raiz

        // Busca e en el subarbol de n. Lanza excepcion si no existe.
        BSNode<T>* search(BSNode<T>* n, T e) const {
            if (n == nullptr)
                throw std::runtime_error("Element not found!");
            if (n->elem < e)
                return search(n->right, e);
            else if (n->elem > e)
                return search(n->left, e);
            else
                return n;
        }

        // Inserta e en el subarbol de n. Lanza excepcion si ya existe.
        BSNode<T>* insert(BSNode<T>* n, T e) {
            if (n == nullptr) {
                nelem++;
                return new BSNode<T>(e);
            }
            if (n->elem == e)
                throw std::runtime_error("Element already exists!");
            else if (n->elem < e)
                n->right = insert(n->right, e);
            else
                n->left = insert(n->left, e);
            return n;
        }

        // Recorrido inorden (menor a mayor)
        void print_inorder(std::ostream &out, BSNode<T>* n) const {
            if (n != nullptr) {
                print_inorder(out, n->left);
                out << n->elem << " ";
                print_inorder(out, n->right);
            }
        }

        // Elimina e del subarbol de n. Lanza excepcion si no existe.
        BSNode<T>* remove(BSNode<T>* n, T e) {
            if (n == nullptr)
                throw std::runtime_error("Element not found!");
            if (n->elem < e) {
                n->right = remove(n->right, e);
            } else if (n->elem > e) {
                n->left = remove(n->left, e);
            } else {
                if (n->left != nullptr && n->right != nullptr) {
                    // Dos sucesores: sustituir por el maximo del subarbol izquierdo
                    n->elem = max(n->left);
                    n->left = remove_max(n->left);
                } else {
                    // Cero o un sucesor
                    BSNode<T>* aux = n;
                    n = (n->left != nullptr) ? n->left : n->right;
                    delete aux;
                    nelem--;
                }
            }
            return n;
        }

        // Devuelve el elemento maximo del subarbol de n
        T max(BSNode<T>* n) const {
            if (n == nullptr)
                throw std::runtime_error("Empty tree!");
            if (n->right != nullptr)
                return max(n->right);
            return n->elem;
        }

        // Elimina el nodo con el elemento maximo del subarbol de n
        BSNode<T>* remove_max(BSNode<T>* n) {
            if (n->right == nullptr) {
                BSNode<T>* izq = n->left;
                delete n;
                nelem--;
                return izq;
            }
            n->right = remove_max(n->right);
            return n;
        }

        // Libera en cascada todos los nodos del subarbol de n
        void delete_cascade(BSNode<T>* n) {
            if (n != nullptr) {
                delete_cascade(n->left);
                delete_cascade(n->right);
                delete n;
            }
        }

    public:
        // Constructor: arbol vacio
        BSTree() : nelem(0), root(nullptr) {}

        // Destructor: libera la memoria de todos los nodos
        ~BSTree() {
            delete_cascade(root);
        }

        // Numero de elementos del arbol
        int size() const {
            return nelem;
        }

        // Devuelve el elemento almacenado igual a e. Lanza excepcion si no existe.
        T search(T e) const {
            return search(root, e)->elem;
        }

        // Sobrecarga de []: equivale a search
        T operator[](T e) const {
            return search(e);
        }

        // Inserta e. Lanza excepcion si ya existe.
        void insert(T e) {
            root = insert(root, e);
        }

        // Elimina e. Lanza excepcion si no existe.
        void remove(T e) {
            root = remove(root, e);
        }

        // Imprime el arbol en inorden
        friend std::ostream& operator<<(std::ostream &out, const BSTree<T> &bst) {
            bst.print_inorder(out, bst.root);
            return out;
        }
};

#endif
