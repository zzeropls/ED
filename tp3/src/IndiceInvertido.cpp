#include "IndiceInvertido.hpp"

// template <typename Chave>
// void IndiceInvertido<Chave>::set_capacidade_listas_ids(int capacidade) {
//     IndiceInvertido<Chave>::capacidade_listas_ids = capaciade;
// }

template <typename Chave>
IndiceInvertido<Chave>::IndiceInvertido() {
    this->num_chaves = 0;
}

template <typename Chave>
IndiceInvertido<Chave>::~IndiceInvertido() {

}

template <typename Chave>
int IndiceInvertido<Chave>::get_num_chaves() const {
    return this->num_chaves;
}

template <typename Chave>
bool IndiceInvertido<Chave>::vazio() const {
    return this->num_chaves == 0;
}

template class IndiceInvertido<int>;
template class IndiceInvertido<std::string>;
template class IndiceInvertido<float>;