// Arquivo: Cliente.hpp
// Conteudo: Definicao do TAD Cliente

#ifndef CLIENTE_H
#define CLIENTE_H

#include "Carteira.hpp"

// Classe para representar um cliente no sistema
class Cliente {
    private:
        int id;
        Carteira *carteira; // Conjunto de ações compradas pelo cliente
        static int num_clientes; 
    public:
        Cliente();
        ~Cliente();

        const Carteira* get_carteira() const;
        static int get_num_clientes();

        // Descrição: efetua compra da ação recebida, que será inserida na carteira do cliente 
        void comprar(Acao *acao);

        // Descrição: efetua venda da ação recebida, que será removida da carteira do cliente 
        void vender(Acao *acao);
};

#endif