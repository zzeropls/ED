// Arquivo: MatrizAdj.hpp
// Conteudo: Definicao do TAD MatrizAdj

#ifndef MATRIZ_ADJ_H
#define MATRIZ_ADJ_H

#include "Arestas.hpp"

class ListaAdj;

// Descrição: conjunto de arestas armazenadas como matriz de adjacência
class MatrizAdj : public Arestas {
    private:
        bool **M;

        // Descrição: retorna a posição do próximo nó vizinho do nó em 'posicao_no', partindo da posição inicial informada
        int encontrar_proximo_vizinho(int posicao_no, int posicao_inicial) const;
    public:
        MatrizAdj(int capacidade_incial);

        // Descrição: converte a lista de adjacência em matriz sem perda semântica
        MatrizAdj(const ListaAdj *lista);
        
        ~MatrizAdj();
        int get_tipo() override;
        void aumentar_capacidade(int nova_capacidade) override;
        void inicializar_novo_no() override;
        int get_grau_entrada(int posicao_no) const override;
        void adicionar(int origem, int destino) override;
        void remover(int origem, int destino) override;
        bool existe_aresta(int origem, int destino) const override;
        void imprimir_entradas(int posicao_no, ItemSistema nos[]) const override;
        void imprimir_saidas(int posicao_no, ItemSistema nos[]) const override;
        void imprimir_mutuos(int posicao_no, ItemSistema nos[]) const override;

        int* get_distancias(int origem) const override;
        double afinidade(int origem, int destino) const override;

    friend class ListaAdj;
};

#endif