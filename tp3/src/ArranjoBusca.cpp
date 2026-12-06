#include "ArranjoBusca.hpp"
#include <cassert>

template <typename Chave>
ArranjoBusca<Chave>::ArranjoBusca(int capacidade_arranjo_busca, int capacidade_listas_ids) {
    this->capacidade_listas_ids = capacidade_listas_ids;
    this->v.alocar(capacidade_arranjo_busca);
}

template <typename Chave>
ArranjoBusca<Chave>::~ArranjoBusca() {
    for(int i = 0; i < this->num_chaves; i++)
        delete this->v[i].valor; // Liberando listas
    v.liberar();
}

// Encontra índice do elemento com aquela chave
template <typename Chave>
int ArranjoBusca<Chave>::localizar_chave(const Chave &chave) const {
    int esq = 0;
    int dir = this->num_chaves - 1;
    // Busca binária pelo vetor
    while(esq <= dir) {
        int i = esq + (dir - esq) / 2;
        if(chave < this->v[i].chave)
            dir = i - 1;
        else if(this->v[i].chave < chave)
            esq = i + 1;
        else
            return i;
    }
    return NAO_ENCONTRADO;
}

template <typename Chave>
void ArranjoBusca<Chave>::posicionar(Chave chave, int id) {
    if(this->v.get_capacidade() == this->num_chaves)
        this->v.aumentar_capacidade();
    // Encontra o posicionamento ideal para a nova chave
    int i = this->num_chaves;
    while(i > 0 && chave < this->v[i-1].chave) {
        this->v[i] = this->v[i-1];
        i--;
    }
    this->v[i].chave = chave;
    this->v[i].valor = new ListaArranjo<int>(this->capacidade_listas_ids);
    this->v[i].valor->inserir(id); 
    this->num_chaves++;
}

template <typename Chave>
void ArranjoBusca<Chave>::inserir(Chave chave, int id) {
    int i = this->localizar_chave(chave);

    if(i == NAO_ENCONTRADO)
        this->posicionar(chave, id);
    else 
        this->v[i].valor->inserir(id);
     
}

template <typename Chave>
ListaArranjo<int>* ArranjoBusca<Chave>::buscar(Chave chave) const {
    int i = this->localizar_chave(chave);
    
    if(i == NAO_ENCONTRADO)
        return nullptr;
    else 
        return this->v[i].valor;
}

// Implementação da busca via faixa de valores
template <typename Chave>
void ArranjoBusca<Chave>::buscar(Chave min, Chave max, ListaArranjo<const Lista<int>*>* listas) const {
    if(min > max)
        throw std::invalid_argument("Valores minimos e maximos invalidos");
    
    listas->limpar();

    if(this->num_chaves == 0)
        return;

    int esq = 0;
    int dir = this->num_chaves - 1;
    int inicio = this->num_chaves; // Inicializando inicio por segurança
    // Encontrando extremo inferior
    while(esq <= dir) {
        int meio = esq + (dir - esq) / 2;

        if(this->v[meio].chave < min)
            esq = meio + 1;
        else {
            inicio = meio;
            dir = meio - 1;
        }
    }
    // Inserindo valores válidos na faixa
    for(int i = inicio; i < this->num_chaves && this->v[i].chave <= max; i++)
        listas->inserir(this->v[i].valor);
}

template class ArranjoBusca<float>;
template class ArranjoBusca<int>;
template class ArranjoBusca<std::string>;