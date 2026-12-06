// Arquivo: Carteira.hpp
// Conteudo: Definicao do TAD Carteira

#ifndef CARTEIRA_H
#define CARTEIRA_H

#include "ArvoreAVL.hpp"
#include "Acao.hpp"
#include "Ranking.hpp"
#include <iostream>

// Constante simbólica para representar o tipo de ordenação local induzido por uma consulta
#define LOCAL 4

// Classe de especialização de uma Árvore AVL para armazenar o conjunto de ações de um cliente e operar sobre elas 
class Carteira : public ArvoreAVL<Acao*> {
    private:
        // Descrição: insere recursivamente no ranking local as pontuações calculadas para cada ação da carteira
        void adiciona_pontuacao_rec
        (No<Acao*> *no, Ranking *ranking_local, const int &num_metricas, int metricas[], double pesos[]) const;
    public:
        Carteira();
        ~Carteira();

        // Descrição: imprime a ordenação local esperada das ações na carteira, com base nas métricas e pesos recebidos
        // Parâmetros: - id da consulta
        //             - janela de exibição para as melhores e piores ações
        //             - número de métricas consideradas
        //             - chave das métricas
        //             - pesos das métricas
        void consulta
        (int id_consulta, int janela_exibicao, int num_metricas, int metricas[], double pesos[]) const;
};

#endif