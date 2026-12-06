// Arquivo: ArvoreBusca.hpp
// Conteudo: Definicao do TAD ArvoreBusca

#ifndef ARVORE_BUSCA_H
#define ARVORE_BUSCA_H

#include "IndiceInvertido.hpp"
#include "ListaArranjo.hpp"
#include <iostream>
// INSERIR INCLUDES DAS CLASSES PARAMETRO!

// Classe para representar os nós que armazenam itens do tipo recebido e compõe a Árvore Busca
// OBS: ordenação dos elementos maiores à direita 
template <typename Chave>
class No {
    public:
        Chave chave; // Chave genérica
        ListaArranjo<int>* ids = nullptr; // Índices
        No<Chave> *esq = nullptr; 
        No<Chave> *dir = nullptr;
        No<Chave> *pai = nullptr;
        int altura = 1; 

        No();
        ~No();
};

// Classe para busca binária em ArvoreBusca
template <typename Chave>
class ArvoreBusca : public IndiceInvertido<Chave> {
    private:
        No<Chave> *raiz = nullptr; 
        // Descrição: Busca recursivamente a chave recebida e retorna seu ListaArranjo<int>* correspondente ao encontrar. 
        // Parâmetros: Nó atual e chave
        // Retorno: Nó atual
        No<Chave>* buscar_rec(No<Chave> *no, const Chave &chave) const;
        void buscar_rec(No<Chave> *no, const Chave &min, const Chave &max, ListaArranjo<const Lista<int>*>* listas) const;
        void imprimir_rec(No<Chave> *no, const std::string &tipo_chave, int &i) const;
        // Descrição: Busca recursivamente a posição ideal para a inserção. Cria novo nó armazenando chave recebido ao encontrar. 
        // Parâmetros: Nó atual e chave a ser inserido
        // Retorno: Nó atual
        No<Chave>* inserir_rec(No<Chave> *no, No<Chave> *pai, const Chave &chave, const int &id);

        // Descrição: Limpa recursivamente as subárvores filhas. Deleta raiz ao final.
        // Parâmetros: raiz da subárvore atual
        void limpar_rec(No<Chave> *raiz);
        
        // Descrição: recalcula altura do nó recebido
        void atualizar_altura(No<Chave> *no);

        // Descrição: calcula fator de balanceamento do nó recebido
        // Retorno: fator de balanceamento
        int balanceamento(No<Chave> *no) const;

        // Descrição: realiza rotação única à esquerda do nó (pivô) recebido
        // Retorno: nó ajustado
        No<Chave>* rotacionar_esq(No<Chave>* no);
        
        // Descrição: realiza rotação única à direita do nó (pivô) recebido
        // Retorno: nó ajustado
        No<Chave>* rotacionar_dir(No<Chave>* no);

        // Descrição: realiza rebalanceamento da árvore sabendo que se encontra no caso "esquerda-esquerda"
        // Parâmetro: nó com apenasno e um neto, os dois à esquerda de seus pais
        // Retorno: nó ajustado
        No<Chave>* caso_EE(No<Chave>* no);
        
        // Descrição: realiza rebalanceamento da árvore sabendo que se encontra no caso "direita-esquerda"
        // Parâmetro: nó com apenasno, à direita, e um neto, à esquerda
        // Retorno: nó ajustado
        No<Chave>* caso_DE(No<Chave>* no);

        // Descrição: realiza rebalanceamento da árvore sabendo que se encontra no caso "esquerda-direita"
        // Parâmetro: nó com apenasno, à esquerda, e um neto, à direita
        // Retorno: nó ajustado
        No<Chave>* caso_ED(No<Chave>* no);

        // Descrição: realiza rebalanceamento da árvore sabendo que se encontra no caso "direita-direita"
        // Parâmetro: nó com apenasno e um neto, os dois à direita de seus pais
        // Retorno: nó ajustado
        No<Chave>* caso_DD(No<Chave>* no);
    public:
        ArvoreBusca(int capacidade_listas_ids);
        ~ArvoreBusca();
        //oid inserir_indice(Chave chave, int indice) override;
        void inserir(Chave chave, int id) override;
        //ListaArranjo<int>* & buscar_ref(Chave chave) override;
        void buscar(Chave min, Chave max, ListaArranjo<const Lista<int>*>* listas) const override;
        ListaArranjo<int>* buscar(Chave chave) const override;
        //bool existe_chave(Chave chave) const override;
};


#endif