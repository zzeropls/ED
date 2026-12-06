// Arquivo: Usuario.hpp
// Conteudo: Definicao do TAD Usuario

#ifndef USUARIO_H
#define USUARIO_H

#include "ItemSistema.hpp"

#define USUARIO -5555
#define SEM_IDADE -999

class Usuario : public ItemSistema {
    private:
        int idade = SEM_IDADE;
    public:
        Usuario();
        ~Usuario();
        void set_idade(int idade);
        Usuario& operator=(const Usuario& u);
};

#endif