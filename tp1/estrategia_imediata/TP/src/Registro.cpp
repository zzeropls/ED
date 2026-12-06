#include "Registro.hpp"
#include <string>
#include <stdexcept>
#include <iostream>

template <typename Item> 
Registro<Item>::Registro(unsigned int janela_registro) {
    this->janela_registro = janela_registro;
    this->itens = new Item[janela_registro];
}

template <typename Item> 
Registro<Item>::~Registro() { delete[] this->itens; }

template <typename Item> 
int Registro<Item>::get_num_itens() const { 
    if(this->num_registros < this->janela_registro) 
        return this->num_registros;
    else return this->janela_registro; 
}

template <typename Item>
void Registro<Item>::inserir(Item x) { 
    // Registro do novo item feito sobrescrevendo o item mais antigo registrado dentro da janela de registro
    // Ou adicionando na próxima posição vaga (se num_registros < janela_registro)
    this->itens[this->num_registros % this->janela_registro] = x; 
    this->num_registros++;
}

template <typename Item> 
Item& Registro<Item>::mais_recente() {
    if(this->num_registros == 0) 
        throw std::out_of_range("Tentativa de acessar item mais recente de um Registro vazio");

    return this->itens[(this->num_registros - 1) % this->janela_registro];
}

template <typename Item> 
Item& Registro<Item>::get_item(int n) { 
    if(n >= this->janela_registro || n < 0)
        throw std::out_of_range("Tentativa de acessar o item de indice " + std::to_string(n) + 
                                " fora da janela de registro " + std::to_string(this->janela_registro));
    else if(n >= this->num_registros)
        throw std::out_of_range("Tentativa de acessar o item de indice " + std::to_string(n) + 
                                " superior ao numero de registros " + std::to_string(this->num_registros));
    
    int i;
    if(this->num_registros > this->janela_registro) // Caso os registros ultrapassem a janela de registro
        i = (this->num_registros + n) % this->janela_registro; // Recuperamos a posição do item via aritmética modular
    else // Caso o vetor não esteja completo
        i = n; // Posição dos registros correspondente aos índices do vetor

    return this->itens[i];
}