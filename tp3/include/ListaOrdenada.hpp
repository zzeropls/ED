// Arquivo: ListaOrdenada.hpp
// Conteudo: Definicao do TAD ListaOrdenada

#ifndef LISTA_ORDENADA_H
#define LISTA_ORDENADA_H

#include "Lista.hpp"
#include "Registro.hpp"
#include "ValoresNulos.hpp"

// Descrição: 
template <typename Item>
class ListaOrdenada : public Lista<Item> {
    protected:
        // Localização via busca binária em vetor
        int localizar_item(const Item &item) const;
    public:
        ListaOrdenada(int capacidade);
        virtual ~ListaOrdenada();

        // Descrição: insere item mantendo ordenação crescente da lista (para itens distintos)
        void inserir(Item item);
        //void remover(Item item);
        bool existe_item(Item item) const;
        void inserir_ou_incrementar(int id, int qtd);
        
        //void static uniao(const Lista<Item> *L1, const Lista<Item> *L2, ListaOrdenada<Item> *resultado);
};

#endif