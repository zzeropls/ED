// Arquivo: Sistema.hpp
// Conteudo: Definicao do TAD Sistema

#ifndef SISTEMA_H
#define SISTEMA_H

#include "ValoresNulos.hpp"
#include "Vetor.hpp"
#include "ListaArranjo.hpp"
#include "BuscadorEstoque.hpp"
#include "ListaOrdenada.hpp"
#include "IndiceInvertido.hpp"
#include "ArvoreBusca.hpp"
#include "Produto.hpp"
#include "Compra.hpp"
#include "Usuario.hpp"
#include "Reposicao.hpp"
#include <iostream>
#include <chrono>

// Descrição: sistema do MercadoDCC :)
class Sistema {
    private:
        Vetor<Usuario> usuarios;
        Vetor<Compra> compras;
        Vetor<Produto> produtos;
        Vetor<Reposicao> reposicoes;

        IndiceInvertido<std::string> *buscador_usuario_nome;
        IndiceInvertido<std::string> *buscador_usuario_cidade;
        IndiceInvertido<std::string> *buscador_usuario_estado;
        IndiceInvertido<std::string> *buscador_usuario_nacionalidade;
        IndiceInvertido<int> *buscador_usuario_idade;

        IndiceInvertido<std::string> *buscador_produto_nome;
        IndiceInvertido<std::string> *buscador_produto_categoria;
        IndiceInvertido<std::string> *buscador_produto_marca;
        IndiceInvertido<std::string> *buscador_produto_condicao;
        IndiceInvertido<float> *buscador_produto_preco;

        BuscadorEstoque *buscador_estoque;

        // Atualizações nos dados do sistema:
        void registrar_usuario();
        void registrar_produto();
        void registrar_compra();
        void registrar_reposicao();

        // Funções auxiliares de verificação
        bool produto_valido(int id) const;
        bool usuario_valido(int id) const;
        bool reposicao_valida(int id) const;
        bool compra_valida(int id) const;

        // Aplica filtro individualmente sobre os usuários
        const Lista<int>* filtrar_usuarios(std::string atributo, std::stringstream &ss, bool &alocou_lista) const;
        // Imprime consulta (interseção dos resultados dos filtros individuais)
        void imprimir_consulta_usuario(const Lista<int> *resultado) const;
        // Processa uma consulta através da interseção dos resultados da aplicação individual dos filtros
        void consulta_usuario() const;

         // Aplica filtro individualmente sobre os produtos
        const Lista<int>* filtrar_produtos(std::string atributo, std::stringstream &ss, bool &alocou_lista) const;
        // Imprime consulta (interseção dos resultados dos filtros individuais)
        void imprimir_consulta_produto(const Lista<int> *resultado) const;
        // Processa uma consulta através da interseção dos resultados da aplicação individual dos filtros
        void consulta_produto() const;

        // Aplica filtro sobre as compras por faixa de timestamp
        const Lista<int>* buscar_compras_por_timestamp(int t_min, int t_max) const;
        // Aplica filtro individualmente sobre as compras
        const Lista<int>* filtrar_compras(std::string atributo, std::stringstream &ss, bool &alocou_lista) const;
        // Imprime consulta (interseção dos resultados dos filtros individuais)
        void imprimir_consulta_compra(const Lista<int> *resultado) const;
        // Processa uma consulta através da interseção dos resultados da aplicação individual dos filtros
        void consulta_compra() const;

        // Aplica filtro sobre as reposições por faixa de timestamp
        const Lista<int>* buscar_reposicoes_por_timestamp(int t_min, int t_max) const;
        // Aplica filtro individualmente sobre as reposições
        const Lista<int>* filtrar_reposicoes(std::string atributo, std::stringstream &ss, bool &alocou_lista) const;
        // Imprime consulta (interseção dos resultados dos filtros individuais)
        void imprimir_consulta_reposicao(const Lista<int> *resultado) const;
        // Processa uma consulta através da interseção dos resultados da aplicação individual dos filtros
        void consulta_reposicao() const;

        // Seleciona consulta
        void consulta() const;
    public:
        Sistema(std::string tipo_indices_invertidos);
        ~Sistema();
        // Seleciona método de processamento do tipo da entrada
        void processar_entrada(char e);
};

#endif