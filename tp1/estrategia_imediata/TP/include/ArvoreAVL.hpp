// Arquivo: ArvoreAVL.hpp
// Conteudo: Definicao do TAD ArvoreAVL

#ifndef ARVOREAVL_H
#define ARVOREAVL_H

#include "AcaoPontuacao.hpp"
#include "Acao.hpp"

template <typename Item> class ArvoreAVL;

// Classe para representar os nós que armazenam itens do tipo recebido e compõe a Árvore AVL
// OBS: ordenação dos elementos maiores à direita 
template <typename Item>
class No {
    private:
        Item item; // Item genérico
        No<Item> *esq = nullptr; 
        No<Item> *dir = nullptr;
        No<Item> *pai = nullptr;
        int altura = 1; 
    public:
        No(Item item);

        friend class ArvoreAVL<Item>;
        friend class Ranking;
        friend class Carteira;
};

// Classe para representar um conjunto de nós dispostos em uma árvore binária balanceada
template <typename Item>
class ArvoreAVL {
    protected:
        int num_itens = 0;
        No<Item> *raiz = nullptr;

        // Descrição: Busca recursivamente o nó com o item recebido. Remove e ajusta árvore ao encontrar.
        // Parâmetros: Nó atual e item desejado
        // Retorno: Nó atual
        No<Item>* remover_rec(No<Item> *no,  const Item &item);

        // Descrição: Busca recursivamente a posição ideal para a inserção. Cria novo nó armazenando item recebido ao encontrar. 
        // Parâmetros: Nó atual e item a ser inserido
        // Retorno: Nó atual
        No<Item>* inserir_rec(No<Item> *filho, No<Item> *pai, const Item &item);

        // Descrição: Limpa recursivamente as subárvores filhas. Deleta raiz ao final.
        // Parâmetros: raiz da subárvore atual
        void limpar_rec(No<Item> *raiz);
        
        // Descrição: recalcula altura do nó recebido
        void atualizar_altura(No<Item> *no);

        // Descrição: calcula fator de balanceamento do nó recebido
        // Retorno: fator de balanceamento
        int balanceamento(No<Item> *no) const;

        // Descrição: realiza rotação única à esquerda do nó (pivô) recebido
        // Retorno: nó ajustado
        No<Item>* rotacionar_esq(No<Item>* no);
        
        // Descrição: realiza rotação única à direita do nó (pivô) recebido
        // Retorno: nó ajustado
        No<Item>* rotacionar_dir(No<Item>* no);

        // Descrição: realiza rebalanceamento da árvore sabendo que se encontra no caso "esquerda-esquerda"
        // Parâmetro: nó com apenas um filho e um neto, os dois à esquerda de seus pais
        // Retorno: nó ajustado
        No<Item>* caso_EE(No<Item>* no);
        
        // Descrição: realiza rebalanceamento da árvore sabendo que se encontra no caso "direita-esquerda"
        // Parâmetro: nó com apenas um filho, à direita, e um neto, à esquerda
        // Retorno: nó ajustado
        No<Item>* caso_DE(No<Item>* no);

        // Descrição: realiza rebalanceamento da árvore sabendo que se encontra no caso "esquerda-direita"
        // Parâmetro: nó com apenas um filho, à esquerda, e um neto, à direita
        // Retorno: nó ajustado
        No<Item>* caso_ED(No<Item>* no);

        // Descrição: realiza rebalanceamento da árvore sabendo que se encontra no caso "direita-direita"
        // Parâmetro: nó com apenas um filho e um neto, os dois à direita de seus pais
        // Retorno: nó ajustado
        No<Item>* caso_DD(No<Item>* no);
    public:
        ArvoreAVL();
        virtual ~ArvoreAVL();

        int get_num_itens() const;

        // Descrição: remove da àrvore o nó com o item recebido e ajusta a disposição dos nós caso necessário
        // OBS: preserva o balanceamento da árvore
        void remover(Item item);
        // Descrição: insere na àrvore um novo nó com o item recebido e ajusta a disposição dos nós caso necessário
        // OBS: preserva o balanceamento da árvore
        void inserir(Item item);
};

template class No <AcaoPontuacao>;
template class ArvoreAVL <AcaoPontuacao>;
template class No <Acao*>;
template class ArvoreAVL <Acao*>;

#endif