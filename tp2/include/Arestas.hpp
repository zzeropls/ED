// Arquivo: Arestas.hpp
// Conteudo: Definicao do TAD Arestas

#ifndef ARESTA_H
#define ARESTA_H

#define MATRIZ 'M'
#define LISTA 'L'

#include "ItemSistema.hpp"
#include "Fila.hpp"

#define INALCANCAVEL -10000

// Descrição:
class Arestas {
    protected:
        int num_arestas = 0;
        int num_nos = 0;
        int capacidade;
    public:
        Arestas();
        virtual ~Arestas();
        int get_num_arestas() const;
        int virtual get_tipo() = 0;

        // Descrição: realoca memória para armazenar até 'nova_capacidade' arestas
        void virtual aumentar_capacidade(int nova_capacidade) = 0;

        // Descrição: inicializa conjunto vazio de arestas para um novo nó
        void virtual inicializar_novo_no() = 0;

        // Descrição: informa quantas arestas estao direcionadas para o nó em 'posicao_no'
        int virtual get_grau_entrada(int posicao_no) const = 0;

        // Descrição: adiciona aresta direcionada do no em 'origem' para o em 'destino'
        void virtual adicionar(int origem, int destino) = 0;

        // Descrição: remove aresta direcionada do no em 'origem' para o em 'destino'
        void virtual remover(int origem, int destino) = 0;

        // Descrição: informa se existe aresta direcionada do no em 'origem' para o em 'destino'
        bool virtual existe_aresta(int origem, int destino) const = 0;

        // Descrição: imprime os nós direcionados para 'posicao_no' em sequência
        void virtual imprimir_entradas(int posicao_no, ItemSistema nos[]) const = 0;

        // Descrição: imprime os nós que o nó em 'posicao_no' aponta em sequência
        void virtual imprimir_saidas(int posicao_no, ItemSistema nos[]) const = 0;

        // Descrição: imprime os nós com relação mútua ao nó em 'posicao_no'
        void virtual imprimir_mutuos(int posicao_no, ItemSistema nos[]) const = 0;

        // Descrição: retorna as distancias relativas entre o nó em 'origem' e os demais
        int virtual * get_distancias(int origem) const = 0;

        // Descrição: calcula a afinidade entre nós
        double virtual afinidade(int origem, int destino) const = 0;
};

#endif