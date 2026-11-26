#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <string>
#include "Dict.h"
#include "TableEntry.h"

#include "/Users/paulamartinezgutierrez/Desktop/UPV/3_semestre/PRA/practPRA/PRA_2627_P1/ListLinked.h"  // ¡¡¡¡MODIFICAR con la ruta a tu ListLinked.h!!!!

template <typename V>
class HashTable : public Dict<V> {

    private:
        int n;                          // elementos almacenados
        int max;                        // numero total de cubetas
        ListLinked<TableEntry<V>>* table;  // array de listas enlazadas

        // Funcion hash: suma de los valores ASCII de la clave módulo max
        int h(std::string key) {
            int suma = 0;
            for (int i = 0; i < (int)key.size(); i++) {
                suma += static_cast<int>(key.at(i));
            }
            return suma % max;
        }

    public:
        // Constructor: reserva memoria para 'size' cubetas
        HashTable(int size) {
            table = new ListLinked<TableEntry<V>>[size];
            n = 0;
            max = size;
        }

        // Destructor: libera la memoria dinamica
        ~HashTable() {
            delete[] table;
        }

        // Numero total de cubetas
        int capacity() {
            return max;
        }

        // Imprime el contenido de la tabla hash
        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th) {
            out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]" << std::endl;
            out << "==============" << std::endl << std::endl;
            for (int i = 0; i < th.max; i++) {
                out << "== Cubeta " << i << " ==" << std::endl << std::endl;
                out << th.table[i] << std::endl << std::endl;
            }
            out << "==============" << std::endl;
            return out;
        }

        // Devuelve el valor de key; lanza excepcion si no existe
        V operator[](std::string key) {
            return search(key);
        }

        // ---- Metodos heredados de Dict<V> ----

        void insert(std::string key, V value) override {
            int cubeta = h(key);
            if (table[cubeta].search(TableEntry<V>(key)) != -1)
                throw std::runtime_error("Key '" + key + "' already exists!");
            table[cubeta].prepend(TableEntry<V>(key, value));
            n++;
        }

        V search(std::string key) override {
            int cubeta = h(key);
            int pos = table[cubeta].search(TableEntry<V>(key));
            if (pos == -1)
                throw std::runtime_error("Key '" + key + "' not found!");
            return table[cubeta].get(pos).value;
        }

        V remove(std::string key) override {
            int cubeta = h(key);
            int pos = table[cubeta].search(TableEntry<V>(key));
            if (pos == -1)
                throw std::runtime_error("Key '" + key + "' not found!");
            n--;
            return table[cubeta].remove(pos).value;
        }

        int entries() override {
            return n;
        }
};

#endif
