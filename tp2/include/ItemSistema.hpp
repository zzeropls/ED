// Arquivo: ItemSistema.hpp
// Conteudo: Definicao do TAD ItemSistema

#ifndef ITEM_SISTEMA_H
#define ITEM_SISTEMA_H

#include <iostream>

#define SEM_ID -100

// Descrição: superclasse para representar usuários e temas
class ItemSistema {
    protected:
        static int total_itens;
        std::string nome = "SEM NOME!";
        int id = SEM_ID;
    public:
        ItemSistema();
        virtual ~ItemSistema();
        int get_id() const;
        std::string get_nome() const;
        void set_nome(std::string nome);
        void set_id(int id);
        ItemSistema& operator=(const ItemSistema& i);
};

std::ostream& operator<<(std::ostream& os, const ItemSistema& item);

#endif