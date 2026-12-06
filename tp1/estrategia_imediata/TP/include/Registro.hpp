// Arquivo: Registro.hpp
// Conteudo: Definicao do TAD Registro

#ifndef REGISTRO_H
#define REGISTRO_H

/* Descricao: estrutura de dados similar a um vetor, 
que armazena no maximo uma janela de registros de itens 
e depois sobrescreve os valores mais antigos pelos mais recentes */
template <typename Item> 
class Registro {
    private:
        Item *itens;
        int janela_registro;
        int num_registros = 0;
    public:
        Registro<Item>(unsigned int janela_registro);
        ~Registro();
        void inserir(Item x);
        // Retorna o item mais recentemente inserido
        Item& mais_recente();
        // Retorna o item registrado janela de registro - n insersões atrás (ou seja, Registro.get_item(0) é o ítem mais antigo registrado)
        // OBS: n vai de 0 até janela_registro -1
        Item& get_item(int n);

        int get_num_itens() const;
};

template class Registro <double>;

#endif