// Arquivo: Ranking.hpp
// Conteudo: Definicao do TAD Ranking

#ifndef RANKING_H
#define RANKING_H

#include "ArvoreAVL.hpp"
#include "AcaoPontuacao.hpp"
#include "Acao.hpp"
#include <iostream>
#include <iomanip>

// Classe de especialização de uma Árvore AVL para ordenar os pares AcaoPontuacao
class Ranking : public ArvoreAVL<AcaoPontuacao> {
    private:
        int metrica; // Chave da métrica na qual o ranking é baseado
        
        // Descrição: imprime recursivamente "in-ordem" o resultado obtido da ordenação das ações no ranking
        // Parâmetros: - id da consula
        //             - janela de exibição
        //             - posição da ação no ranking
        //             - nó com a ação a ser exibida
        void imprimir_piores(const int &id_consulta, const int &janela, int &posicao, No<AcaoPontuacao>* no) const;
        
        // Descrição: imprime recursivamente "pos-ordem" o resultado obtido da ordenação das ações no ranking
        // Parâmetros: - id da consula
        //             - janela de exibição
        //             - posição da ação no ranking
        //             - nó com a ação a ser exibida
        void imprimir_melhores(const int &id_consulta, const int &janela, int &posicao, No<AcaoPontuacao>* no) const;
        
        // Descrição: percorre o ranking recursivamente e armazena a posição da ação de id encontrado diretamente na ação
        // Parâmetros: - nó atual
        //             - posição atual no ranking
        //             - vetor com as ações (acessadas via id como índice)
        void atualizar_pontuacoes_rec(No<AcaoPontuacao> *no, int &posicao, Acao acoes[]) const;
    public:
        Ranking(int metrica);
        ~Ranking();

        int get_metrica() const;
        
        // Descrição: atualiza as pontuações de todas as ações no vetor recebido
        // Parâmetros: vetor de ações
        void atualizar_pontuacoes(Acao acoes[]) const; 
        
        // Descrição: imprime as piores e melhores ações seguindo a formatação especificada
        // Parâmetros: - id da consula
        //             - janela de exibição (quantas ações serão exibidas dentre as piores e melhores)
        void imprimir_resultados(int id_consulta, int janela_exibicao) const;
};

#endif