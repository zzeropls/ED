// Arquivo: ListaArranjo.hpp
// Conteudo: Definicao do TAD ListaArranjo

#ifndef LISTA_ARRANJO_H
#define LISTA_ARRANJO_H

#include "Lista.hpp"

// Descrição: lista encadeada ordenada genérica de itens DISTINTOS
template <typename Item>
class ListaArranjo : public Lista<Item> {
    private:
    public:
        ListaArranjo(int capacidade);
        virtual ~ListaArranjo();
        // Inserção no final da lista
        void inserir(Item item);
       static Lista<Item>* uniao_multipla(const Lista<const Lista<Item>*> *listas);
};

#endif