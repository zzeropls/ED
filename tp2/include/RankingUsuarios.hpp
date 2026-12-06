// Arquivo: RankingUsuarios.hpp
// Conteudo: Definicao do TAD RankingUsuarios e PontuacaoUsuario

#ifndef RANKING_H
#define RANKING_H

#include "Dicionario.hpp"
#include "Usuario.hpp"

#define NAO_INICIALIZADO -666

// Descrição: estrutura auxiliar para ordenacao dos itens por pontuação e id
class PontuacaoUsuario {
    private:
        int id = NAO_INICIALIZADO;
        double pontuacao = NAO_INICIALIZADO;
    public:
        bool operator< (const PontuacaoUsuario& p);
    
    friend class RankingUsuarios;
};

// Descrição: classe para ordenação dos usuários utilizando o quicksort, com desempate via id
class RankingUsuarios {
    private:
        int num_itens = 0;
        int capacidade;
        PontuacaoUsuario *pontuacoes = nullptr;

        // Descrição: gera uma partição do subvetor com base no pivô (mediana)
        void particionar(int esq, int dir, int &i, int &j);

        // Descrição: ordena subvetor com base no quicksort
        void ordenar(int esq, int dir);

        // Descrição: ordena subvetor para os k maiores elementos 
        void ordenar_maiores(int esq, int dir, int k);
    public:
        RankingUsuarios(int capacidade);
        ~RankingUsuarios();

        // Descrição: adiciona novo para PontuacaoUsuario no vetor
        void inserir(int id, double pontuacao);

        // Descrição: imprime os k usuários com melhor posição no vetor ordenado
        void imprimir_melhores(int k, const Dicionario *dicionario);
};

#endif