#include "Vetor.hpp"
#include "Registro.hpp"
#include "Usuario.hpp"
#include "Compra.hpp"
#include "Reposicao.hpp"
#include "Produto.hpp"
#include "Lista.hpp"
#include "ListaArranjo.hpp"
#include "ListaOrdenada.hpp"
#include <stdexcept>

template <typename Item>
Vetor<Item>::Vetor() {
    this->v = nullptr;
}

template <typename Item>
Vetor<Item>::Vetor(int capacidade) {
    this->alocar(capacidade);
}

template <typename Item>
Vetor<Item>::~Vetor() {
}

template <typename Item>
int Vetor<Item>::get_capacidade() const {
    return this->capacidade;
}

template <typename Item>
bool Vetor<Item>::nulo() const {
    return this->v;
}

template <typename Item>
void Vetor<Item>::aumentar_capacidade() {
    if(!this->v)
        throw std::logic_error("Tentativa de aumentar vetor nao alocado.");
    
    int nova_capacidade = this->capacidade * 2;
    Item *novo_vetor = new Item[nova_capacidade];
    for(int i = 0; i < this->capacidade; i++) 
        novo_vetor[i] = this->v[i];
    
    delete[] this->v;
    this->v = novo_vetor;
    this->capacidade = nova_capacidade;
}

template <typename Item>
void Vetor<Item>::alocar(int capacidade) {
    if(this->v)
        throw std::logic_error("Tentativa de alocar vetor ja alocado.");
    else if(capacidade <= 0)
        throw std::invalid_argument("Tentativa de alocar vetor com capacidade " + std::to_string(capacidade) + " invalida.");
    
    this->v = new Item[capacidade];
    this->capacidade = capacidade;
}

template <typename Item>
void Vetor<Item>::liberar() {
    if(!this->v)
        throw std::logic_error("Tentativa de liberar vetor nulo.");
    
    delete[] this->v;
    this->v = nullptr;
    this->capacidade = 0;
}

template <typename Item>
Item* Vetor<Item>::get() {
    return this->v;
}

template <typename Item>
const Item* Vetor<Item>::get() const {
    return this->v;
}

template <typename Item>
Item& Vetor<Item>::get(int i) {
    if(i < 0 || i >= this->capacidade)
        throw std::out_of_range("Tentativa de acessar a posição " + std::to_string(i) + " de vetor de capacidade " + std::to_string(this->capacidade) + ".");

    return this->v[i];
}

template <typename Item>
Item& Vetor<Item>::operator[] (int i) {
    if(i < 0 || i >= this->capacidade)
        throw std::out_of_range("Tentativa de acessar a posição " + std::to_string(i) + " de vetor de capacidade " + std::to_string(this->capacidade) + ".");

    return this->v[i];
}

template <typename Item>
const Item& Vetor<Item>::operator[] (int i) const {
    if(i < 0 || i >= this->capacidade)
        throw std::out_of_range("Tentativa de acessar a posição " + std::to_string(i) + " de vetor de capacidade " + std::to_string(this->capacidade) + ".");

    return this->v[i];
}

template class Vetor<int>;
template class Vetor<float>;
template class Vetor<Lista<int>*>;
template class Vetor<Lista<const Lista<int>*>*>;
template class Vetor<Lista<int>const*>;
template class Vetor<Registro<int, int>>;
template class Vetor<Usuario>;
template class Vetor<Produto>;
template class Vetor<Compra>;
template class Vetor<Reposicao>;
template class Vetor<Registro<float, ListaArranjo<int>*> >;
template class Vetor<Registro<int, ListaArranjo<int>*> >;
template class Vetor<Registro<std::string, ListaArranjo<int>*> >;
template class Vetor<Lista<Lista<int> const*> const*>;
template class Vetor<Lista<Registro<int, int> > const*>;
template class Vetor<Lista<Lista<Lista<int> const*> const*> const*>;