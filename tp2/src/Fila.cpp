#include "Fila.hpp"
#include <iostream>

template <typename TipoItem>
NoFila<TipoItem>::NoFila(TipoItem item) { this->item = item; }

template <typename TipoItem>
Fila<TipoItem>::Fila() {}

template <typename TipoItem>
Fila<TipoItem>::~Fila() {
    NoFila<TipoItem> *remover;
    while(this->inicio) {
        remover = this->inicio;
        this->inicio = this->inicio->prox;
        delete remover;
    }
}

template <typename TipoItem>
void Fila<TipoItem>::inserir(TipoItem item) {
    if(this->inicio) { // Se a fila não está vazia
        // Insere item no final
        this->final->prox = new NoFila<TipoItem>(item);
        this->final = this->final->prox;
    } else { 
        this->inicio = new NoFila<TipoItem>(item);
        this->final = this->inicio;
    }
}

template <typename TipoItem>
TipoItem Fila<TipoItem>::remover() {
    if(!this->inicio)  
        throw std::logic_error("ERRO: tentativa de remover item de lista vazia.");
    
    NoFila<TipoItem> *primeiro_fila = this->inicio;
    TipoItem item = primeiro_fila->item;

    this->inicio = this->inicio->prox;
    delete primeiro_fila;

    return item;
}

template <typename TipoItem>
bool Fila<TipoItem>::nao_esta_vazia() const { return this->inicio; }