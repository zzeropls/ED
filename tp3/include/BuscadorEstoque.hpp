// Arquivo: BuscadorEstoque.hpp
// Conteudo: Definicao do TAD BuscadorEstoque

#ifndef BUSCADOR_ESTOQUE_H
#define BUSCADOR_ESTOQUE_H

#include "ListaArranjo.hpp"

class ParIdQtd {
    public:
        int id_produto, qtd;
        bool operator< (const ParIdQtd &p) const;
        ParIdQtd();
        ParIdQtd(int id, int qtd);
};

// Classe para representar os nós que armazenam itens do tipo recebido e compõe a Árvore AVL
// OBS: ordenação dos elementos maiores à direita 
class NoEstoque {
    public:
        ParIdQtd par;
        NoEstoque *esq = nullptr; 
        NoEstoque *dir = nullptr;
        NoEstoque *pai = nullptr;
        int altura = 1; 
        NoEstoque(int id_produto, int qtd);
};

// Classe para representar o estoque do sistema, ordenando os produtos dinâmicamente por quantidde
class BuscadorEstoque {
    protected:
        int num_itens = 0;
        NoEstoque *raiz = nullptr;

        // Descrição: Busca recursivamente o nó com o item recebido. Remove e ajusta árvore ao encontrar.
        // Parâmetros: Nó atual e item desejado
        // Retorno: Nó atual
        NoEstoque* remover_rec(NoEstoque *no,  const ParIdQtd &par);

        // Descrição: Busca recursivamente a posição ideal para a inserção. Cria novo nó armazenando item recebido ao encontrar. 
        // Parâmetros: Nó atual e item a ser inserido
        // Retorno: Nó atual
        NoEstoque* inserir_rec(NoEstoque *filho, NoEstoque *pai, const ParIdQtd &par);

        // Descrição: Limpa recursivamente as subárvores filhas. Deleta raiz ao final.
        // Parâmetros: raiz da subárvore atual
        void limpar_rec(NoEstoque *raiz);
        
        // Descrição: recalcula altura do nó recebido
        void atualizar_altura(NoEstoque *no);

        // Descrição: calcula fator de balanceamento do nó recebido
        // Retorno: fator de balanceamento
        int balanceamento(NoEstoque *no) const;

        // Descrição: realiza rotação única à esquerda do nó (pivô) recebido
        // Retorno: nó ajustado
        NoEstoque* rotacionar_esq(NoEstoque* no);
        
        // Descrição: realiza rotação única à direita do nó (pivô) recebido
        // Retorno: nó ajustado
        NoEstoque* rotacionar_dir(NoEstoque* no);

        // Descrição: realiza rebalanceamento da árvore sabendo que se encontra no caso "esquerda-esquerda"
        // Parâmetro: nó com apenas um filho e um neto, os dois à esquerda de seus pais
        // Retorno: nó ajustado
        NoEstoque* caso_EE(NoEstoque* no);
        
        // Descrição: realiza rebalanceamento da árvore sabendo que se encontra no caso "direita-esquerda"
        // Parâmetro: nó com apenas um filho, à direita, e um neto, à esquerda
        // Retorno: nó ajustado
        NoEstoque* caso_DE(NoEstoque* no);

        // Descrição: realiza rebalanceamento da árvore sabendo que se encontra no caso "esquerda-direita"
        // Parâmetro: nó com apenas um filho, à esquerda, e um neto, à direita
        // Retorno: nó ajustado
        NoEstoque* caso_ED(NoEstoque* no);

        // Descrição: realiza rebalanceamento da árvore sabendo que se encontra no caso "direita-direita"
        // Parâmetro: nó com apenas um filho e um neto, os dois à direita de seus pais
        // Retorno: nó ajustado
        NoEstoque* caso_DD(NoEstoque* no);
        // Descrição: remove da àrvore o nó com o item recebido e ajusta a disposição dos nós caso necessário
        // OBS: preserva o balanceamento da árvore
        void remover(int id_produto, int);
       // void imprimir_rec(NoEstoque *no, int &i) const;
        void buscar_rec(NoEstoque *no, const int &qtd_min, const int &qtd_max, ListaArranjo<int>* lista_ids) const;
    public:
        BuscadorEstoque();
        ~BuscadorEstoque();

        int get_num_itens() const;

        // Descrição: insere na àrvore um novo nó com o item recebido e ajusta a disposição dos nós caso necessário
        // OBS: preserva o balanceamento da árvore
        void inserir(int id_produto, int qtd);
        void repor(int id_produto, int qtd_atual, int qtd_reposicao);
        void vender(int id_produto, int qtd_atual, int qtd_venda);
        void buscar(int qtd_min, int qtd_max, ListaArranjo<int>* lista_ids) const;
//        void imprimir() const;
};

#endif