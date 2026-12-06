#include "Registro.hpp"
#include "ListaArranjo.hpp"

// template<>
// int Registro<int, int>::valor_nulo() { return -999; }

template <>
Registro<int, int>::Registro() {
    this->valor = -9999;
    this->chave = -9999;
}

template <>
Registro<float, ListaArranjo<int>*>::Registro() {
    this->valor = nullptr;
    this->chave = -999;
}

template <>
Registro<int, ListaArranjo<int>*>::Registro() {
    this->valor = nullptr;
    this->chave = -999;
}

template <>
Registro<std::string, ListaArranjo<int>*>::Registro() {
    this->valor = nullptr;
    this->chave = "INVALIDO";
}

// template <typename Chave, typename Valor>
// Registro<Chave, Valor>::Registro(Chave chave) {
//     this->chave = chave;
//     this->valor = Registro<Chave, Valor>::valor_nulo();
// }

template <typename Chave, typename Valor>
Registro<Chave, Valor>::Registro(Chave chave, Valor valor) {
    this->chave = chave;
    this->valor = valor;
}

template <typename Chave, typename Valor>
Chave Registro<Chave, Valor>::get_chave() const {
    return this->chave;
}

template <typename Chave, typename Valor>
Valor Registro<Chave, Valor>::get_valor() const {
    return this->valor;
}

template <typename Chave, typename Valor>
void Registro<Chave, Valor>::set_valor(Valor valor) {
    this->valor = valor;
}

template <typename Chave, typename Valor>
void Registro<Chave, Valor>::imprimir() const {
    std::cout << this->chave << " " << this->valor;
}

template <typename Chave, typename Valor>
bool Registro<Chave, Valor>::operator< (const Registro &r) const {
    return this->chave < r.chave;
}

template <>
std::ostream& operator<<(std::ostream& os, const Registro<int, int> &r) {
    return os << r.chave << " " << r.valor;
}

template class Registro<int, int>;
template class Registro<std::string, const ListaArranjo<int>*>;
template class Registro<float, const ListaArranjo<int>*>;
template class Registro<int, const ListaArranjo<int>*>;
template class Registro<float, ListaArranjo<int>*>;
template class Registro<std::string, ListaArranjo<int>*>;