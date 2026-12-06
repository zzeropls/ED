// Arquivo: Lista.hpp
// Conteudo: Definicao do TAD Lista

#ifndef LISTA_H
#define LISTA_H

#include "Vetor.hpp"
#include <iostream>

//template <typename Item> class Lista;

// Descrição: lista encadeada ordenada genérica de itens DISTINTOS
template <typename Item>
class Lista {
    protected:
        int num_itens = 0;
        Vetor<Item> v;
    public:
        Lista(int capacidade);
        virtual ~Lista();
        int get_num_itens() const;
        void limpar();
        //virtual void inserir(Item item);
        //void remover(Item item) = 0;
        bool vazia() const;
        Item get_item(int posicao) const;
        const Item* get() const;
        virtual void imprimir(std::string tipo_item) const;
        // Interseção via intercalação, presumindo que L1 e L2 estão ordenadas
        static void intersecao(const Lista<Item> *L1, const Lista<Item> *L2, Lista<Item> *resultado);
        static Lista<Item>* intersecao_multipla(const Lista<const Lista<Item>*> *listas);

};

#endif