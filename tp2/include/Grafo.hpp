// Arquivo: .hpp
// Conteudo: Definicao do TAD 

#ifndef GRAFO_H
#define GRAFO_H

#include "Arestas.hpp"

// Descrição: grafo direcionado de nós do tipo ItemSistema, com dois modos de armazenamento de arestas
class Grafo {
    private:
        Arestas *arestas;
        ItemSistema *nos;
        char armazenamento;
        int num_nos = 0;
        int capacidade;
        double proporcao_aumento;
        
        void validar_no(int posicao_no) const;
        int* get_distancias(int posicao_no) const;
    public:
        Grafo(int capacidade_inicial, double proporcao_aumento, char armazenamento);
        ~Grafo();
        bool existe_aresta(int origem, int destino) const;
        int get_grau_entrada(int posicao_no) const;

        // Descrição: registra novo nó no grafo e reserva espaço para armazenar suas arestas
        void adicionar_no(const ItemSistema &no);
        
        // Descrição: imprime nós com aresta direcionada para o nó em 'posicao_no'
        void imprimir_entradas(int posicao_no) const;

        // Descrição: imprime nós cujo nó em 'posicao_no' tem aresta direcionada
        void imprimir_saidas(int posicao_no) const;

        // Descrição: imprime nós com aresta direcionada para o nó em 'posicao_no' e vice-versa
        void imprimir_mutuos(int posicao_no) const;

        void remover_aresta(int origem, int destino);
        void adicionar_aresta(int origem, int destino);
        void mudar_armazenamento(char novo_modo);

        // Descrição: retorna o vetor com as proximidades entre o nó em 'posicao_no' e os demais
        double* get_proximidades(int posicao_no) const;

        // Descrição: retorna a afinidade entre os nós em 'orgiem' e 'destino'
        double get_afinidade(int origem, int destino) const;
};
#endif