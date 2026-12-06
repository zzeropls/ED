#ifndef COMPRA_H
#define COMPRA_H

#include "ListaOrdenada.hpp"
#include "Registro.hpp"
#include "ValoresNulos.hpp"
#include <iostream>

class Compra {
    private:
        static int prox_id;
        int id = ID_INVALIDO;
        int id_usuario;
        int timestamp;
        int num_produtos;
        int *produtos = nullptr;
        int *quantidades = nullptr;
    public:
        Compra();
        ~Compra();
        static int total_compras();
        // int get_id() const;
        // int get_id_usuario() const;
        int get_timestamp() const;
        int registrar(int id_usuario, int timestamp, const ListaOrdenada<Registro<int, int>> *produtos);
        void imprimir() const;
        void liberar();
};

//std::ostream& operator<<(std::ostream &os, const Compra &c);

#endif