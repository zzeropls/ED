// Arquivo: Usuario.hpp
// Conteudo: Definicao do TAD Usuario

#ifndef USUARIO_H
#define USUARIO_H

#include "ListaOrdenada.hpp"
#include "Registro.hpp"
#include "ListaArranjo.hpp"
#include "ValoresNulos.hpp"
#include <iostream>

class Usuario {
    private:
        static int capacidade_inicial_compras; 
        static int capacidade_inicial_produtos;
        static int prox_id;
        int id = ID_INVALIDO;
        int idade;
        std::string nome;
        std::string cidade;
        std::string estado;
        std::string nacionalidade;
        ListaArranjo<int> *historico_compras; // Lista de id's das compras feitas pelo usuário
        ListaOrdenada<Registro<int, int>> *historico_produtos; // Lista de id's dos produtos comprados e suas quantidades
    public:
        Usuario();
        ~Usuario();
        static void set_capacidade_historico_compras(int capacidade);
        static void set_capacidade_historico_produtos(int capacidade);
        static int total_usuarios();
        const ListaArranjo<int>* get_historico_compras() const;
        const ListaOrdenada<Registro<int, int>>* get_historico_produtos() const;
        int registrar(std::string nome, int idade, std::string cidade, std::string estado, std::string nacionalidade);
        void atualizar_historico_compras(int id_compra);
        void atualizar_historico_produtos(int id_produto, int qtd_comprada);
        void imprimir() const;
        void liberar();
};

#endif