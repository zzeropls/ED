// Arquivo: Reposicao.hpp
// Conteudo: Definicao do TAD Reposicao

#ifndef REPOSICAO_H
#define REPOSICAO_H

#include "ListaOrdenada.hpp"
#include "Registro.hpp"
#include "ValoresNulos.hpp"
#include <iostream>

class Reposicao {
    private:
        static int prox_id;
        int id = ID_INVALIDO;
        int timestamp;
        int num_produtos;
        int *produtos = nullptr;
        int *quantidades = nullptr;
    public:
        Reposicao();
        ~Reposicao();
        static int total_reposicoes();
        // int get_id() const;
        int get_timestamp() const;
        int registrar(int timestamp, const ListaOrdenada<Registro<int, int>> *lista_produtos);
        void imprimir() const;
        void liberar();
};


#endif