#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <string>
#include <ostream>

template <typename V>
class TableEntry {
    public:
        std::string key;   // clave del par
        V value;           // valor del par

        // Constructor con el par clave->valor
        TableEntry(std::string key, V value) : key(key), value(value) {}

        // Entrada solo con clave (sin valor)
        TableEntry(std::string key) : key(key) {}

        // Entrada con clave "" y sin valor
        TableEntry() : key("") {}

        // Dos entradas son iguales solo si comparten clave
        friend bool operator==(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key == te2.key;
        }

        // Dos entradas son diferentes solo si sus claves son distintas
        friend bool operator!=(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key != te2.key;
        }

        // Ordenacion por clave (necesaria para el ABB)
        friend bool operator<(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key < te2.key;
        }

        friend bool operator>(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key > te2.key;
        }

        // Imprime el par clave->valor
        friend std::ostream& operator<<(std::ostream &out, const TableEntry<V> &te) {
            out << "('" << te.key << "' => " << te.value << ")";
            return out;
        }
};

#endif
