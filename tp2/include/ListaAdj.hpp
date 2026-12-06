// Arquivo: ListaAdj.hpp
// Conteudo: Definicao do TAD ListaAdj

#ifndef LISTA_ADJ_H
#define LISTA_ADJ_H

#include "Arestas.hpp"
#include "Lista.hpp"

class MatrizAdj;

// Descrição: conjunto de arestas armazenadas como lista de adjacência
class ListaAdj : public Arestas {
    private:
        Lista<int> **L;
    public:
        ListaAdj(int capacidade_inicial);

        // Descrição: converte a matriz de adjacência em lista sem perda semântica
        ListaAdj(const MatrizAdj *matriz);

        ~ListaAdj();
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

    friend class MatrizAdj;
};

#endif