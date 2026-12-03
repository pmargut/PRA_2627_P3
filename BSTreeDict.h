#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include <string>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template <typename V>
class BSTreeDict : public Dict<V> {

    private:
        BSTree<TableEntry<V>>* tree;    // ABB de pares clave->valor

    public:
        // Constructor: crea un ABB vacio
        BSTreeDict() {
            tree = new BSTree<TableEntry<V>>();
        }

        // Destructor: libera el ABB
        ~BSTreeDict() {
            delete tree;
        }

        // Imprime el diccionario (ABB en inorden)
        friend std::ostream& operator<<(std::ostream &out, const BSTreeDict<V> &bsd) {
            out << *bsd.tree;
            return out;
        }

        // Devuelve el valor de key; lanza excepcion si no existe
        V operator[](std::string key) {
            return search(key);
        }

        // ---- Metodos heredados de Dict<V> ----

        void insert(std::string key, V value) override {
            try {
                tree->insert(TableEntry<V>(key, value));
            } catch (std::runtime_error &) {
                throw std::runtime_error("Key '" + key + "' already exists!");
            }
        }

        V search(std::string key) override {
            try {
                return tree->search(TableEntry<V>(key)).value;
            } catch (std::runtime_error &) {
                throw std::runtime_error("Key '" + key + "' not found!");
            }
        }

        V remove(std::string key) override {
            V valor = search(key);      // lanza excepcion si no existe
            tree->remove(TableEntry<V>(key));
            return valor;
        }

        int entries() override {
            return tree->size();
        }
};

#endif
