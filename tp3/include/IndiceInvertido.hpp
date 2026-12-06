// Arquivo: IndiceInvertido.hpp
// Conteudo: Definicao do TAD IndiceInvertido

#ifndef INVERTIDO_INDICE_H
#define INVERTIDO_INDICE_H

#include "ListaArranjo.hpp"
#include <iostream>

// Classe para representar um conjunto de nós dispostos em uma árvore binária balanceada
template <typename Chave>
class IndiceInvertido {
    protected:
        int capacidade_listas_ids;
        int num_chaves = 0;
    public:
        IndiceInvertido();
        virtual ~IndiceInvertido();
        int get_num_chaves() const;
        bool vazio() const;
        virtual void inserir(Chave chave, int id) = 0;
        virtual ListaArranjo<int>* buscar(Chave chave) const = 0;
        virtual void buscar(Chave min, Chave max, ListaArranjo<const Lista<int>*>* listas) const  = 0;
};

#endif