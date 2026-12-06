// Arquivo: Tema.hpp
// Conteudo: Definicao do TAD Tema

#ifndef ITEM_H
#define ITEM_H

#include "ItemSistema.hpp"

#define TEMA -4444
#define SEM_TIPO 0

class Tema : public ItemSistema {
    private:
        char tipo = SEM_TIPO;
    public:
        Tema();
        ~Tema();
        void set_tipo_tema(char tipo);
        Tema& operator=(const Tema& t);
};

#endif