// Arquivo: Produto.hpp
// Conteudo: Definicao do TAD Produto

#ifndef PRODUTO_H
#define PRODUTO_H

#include "ListaOrdenada.hpp"
#include "Registro.hpp"
#include "ListaArranjo.hpp"
#include "ValoresNulos.hpp"
#include <iostream>

class Produto {
    private:
        static int capacidade_inicial_compras;
        static int capacidade_inicial_reposicoes;
        static int capacidade_inicial_compradores;
        static int prox_id;
        int id = ID_INVALIDO;
        int qtd_disponivel;
        float preco;
        std::string nome;
        std::string marca;
        std::string condicao;
        std::string categoria;
        // OBS 1: 
        // Inserções em ListaArranjo (historico_compras e historico_reposicoes)
        // será presumidamente ordenada, já que os id's atribuídos às compras e são sequenciais.
        ListaArranjo<int> *historico_compras;
        ListaArranjo<int> *historico_reposicoes;
        // OBS 2:
        // Para o histórico de clientes, é necessária uma ordenação explícita de inserção, 
        // pois podem aparecer em qualquer ordem ao longo do tempo. 
        ListaOrdenada<Registro<int, int>> *historico_compradores;

        //void validar_acesso() const;
    public:
        Produto();
        ~Produto();
        static void set_capacidade_historico_compras(int capacidade);
        static void set_capacidade_historico_reposicoes(int capacidade);
        static void set_capacidade_historico_compradores(int capacidade);
        static int total_produtos();
        const ListaArranjo<int>* get_historico_compras() const;
        const ListaArranjo<int>* get_historico_reposicoes() const;
        const ListaOrdenada<Registro<int, int>>* get_historico_compradores() const;
        bool tem_estoque(int demanda) const;
        int get_qtd_disponivel() const;
        int registrar(std::string nome, float preco, int qtd_inicial, std::string marca, std::string categoria, std::string condicao);
        void vender(int id_compra, int id_comprador, int qtd_comprada);
        void repor(int id_reposicao, int qtd_reposta);
        void imprimir() const;
        void liberar();
};

#endif