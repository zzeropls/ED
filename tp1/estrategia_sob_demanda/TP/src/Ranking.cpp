#include "Ranking.hpp"

Ranking::Ranking(int metrica) {
    this->metrica = metrica;
}

Ranking::~Ranking() {}

// Percorrendo a arvore por uma logica "pos ordem" (do maior p/ o menor) recursiva e obtendo posição dos nós
void Ranking::atualizar_pontuacoes_rec(No<AcaoPontuacao> *no, int &pontuacao, Acao acoes[]) const {
    if(!no) return;

    this->atualizar_pontuacoes_rec(no->dir, pontuacao, acoes);
    // Pontuação da ação na métrica será o total de ações avaliadas (num_itens) menos a posição da ação no ranking da métrica
    acoes[no->item.get_id_acao()].set_pontuacao(this->metrica, pontuacao);
    pontuacao--;

    this->atualizar_pontuacoes_rec(no->esq, pontuacao, acoes);
}

// Atualizando pontuação das ações com base na posicao dos pares AcaoPontucao na arvore
void Ranking::atualizar_pontuacoes(Acao acoes[]) const {
    int pontuacao = this->num_itens;
    this->atualizar_pontuacoes_rec(this->raiz, pontuacao, acoes);
}

// Imprimindo itens da árvore por uma lógica "in ordem", até um limite de "janela" exibições
void Ranking::imprimir_piores(const int &id_consulta, const int &janela, int &posicao, No<AcaoPontuacao>* no) const {
    // Retornamos caso o nó seja nulo ou caso "janela" itens já tenham sido exibidos
    if(!no || posicao == janela) return;

    this->imprimir_piores(id_consulta, janela, posicao, no->esq); // Imprime primeiro os nós à esquerda

    if(posicao < janela) {
        printf("R %d P %d %d %.2f\n", id_consulta, posicao, no->item.get_id_acao(), no->item.get_pontuacao());
        posicao++; // Incrementando posição (quantidade de itens exibidos)
    }

    this->imprimir_piores(id_consulta, janela, posicao, no->dir); // Termina de exibir nós à direita
}

// Imprimindo itens da árvore por uma lógica "pos ordem", até um limite de "janela" exibições
void Ranking::imprimir_melhores(const int &id_consulta, const int &janela, int &posicao, No<AcaoPontuacao>* no) const {
    // Retornamos caso o nó seja nulo ou caso "janela" itens já tenham sido exibidos
    if(!no || posicao == janela) return;

    this->imprimir_melhores(id_consulta, janela, posicao, no->dir); // Imprime primeiro os nós à direta

    if(posicao < janela) {
        printf("R %d M %d %d %.2f\n", id_consulta, posicao, no->item.get_id_acao(), no->item.get_pontuacao());
        posicao++; // Incrementando posição (quantidade de itens exibidos)
    }

    this->imprimir_melhores(id_consulta, janela, posicao, no->esq); // Termina de exibir nós à direita
}

void Ranking::imprimir_resultados(int id_consulta, int janela_exibicao) const {
    int posicao = 0;
    // Janela de exibição será limitada pelo tamanho do ranking
    int janela = (janela_exibicao < this->num_itens) ? janela_exibicao : this->num_itens;
    this->imprimir_melhores(id_consulta, janela, posicao, this->raiz);
    posicao = 0; 
    this->imprimir_piores(id_consulta, janela, posicao, this->raiz);
}