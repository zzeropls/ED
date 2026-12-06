// Arquivo: Sistema.hpp
// Conteudo: Definicao do TAD Sistema

#ifndef SISTEMA_H
#define SISTEMA_H

#include "Grafo.hpp"
#include "Dicionario.hpp"
#include "RankingUsuarios.hpp"
#include <iostream>
//#include <chrono>

// Descrição:
class Sistema {
    private:
        Dicionario *dicionario;
        Grafo *grafo_social;
        Grafo *grafo_temas;

        void mudar_armazenamento();
        void cadastrar_usuario();
        void cadastrar_tema();
        void seguimento();
        void remocao_seguimento();
        void consulta_usuario() const;
        void consulta_relacao() const;
        void consulta_interesse() const;
        void consulta_popularidade() const;
        void consulta_recomendacao() const;
    public:
        Sistema(int capacidade_inicial_usuarios, double proporcao_aumento_usuarios, 
                int capacidade_inicial_temas, double proporcao_aumento_temas);
        Sistema(int capacidade_inicial_usuarios, double proporcao_aumento_usuarios, 
                int capacidade_inicial_temas, double proporcao_aumento_temas, char entrada);
        ~Sistema();
        void processar_entrada(char e);
};

#endif