// Arquivo: Dicionario.hpp
// Conteudo: Definicao do TAD Dicionario

#ifndef DICIONARIO_H
#define DICIONARIO_H

#include "Usuario.hpp"
#include "Tema.hpp"

// Descrição: classe para armazenar os componentes do sistema, bem como localizá-los nos grafos
class Dicionario {
    private:
        int total_usuarios = 0;
        int total_temas = 0;
        int capacidade_usuarios;
        double proporcao_aumento_usuarios;
        int capacidade_temas;
        double proporcao_aumento_temas; 
        Usuario *usuarios;
        Tema *temas;
        int *posicao_usuarios_GT;
        int *posicao_temas_GT;

        void validar_id_usuario(int id) const;
        void validar_id_tema(int id) const;
    public:
        Dicionario(int capacidade_inicial_usuarios, double proporcao_aumento_usuarios, 
                   int capacidade_inicial_temas, double proporcao_aumento_temas);
        ~Dicionario();
        const Usuario& registrar_novo_usuario(std::string nome, int idade);
        const Tema& registrar_novo_tema(std::string nome, char tipo);
        const Usuario& get_usuario(int id) const;
        const Tema& get_tema(int id) const;
        int get_num_usuarios() const;
        int get_posicao_usuario_GS(int id) const;
        int get_posicao_usuario_GT(int id) const;
        int get_posicao_tema_GT(int id) const;
};

#endif