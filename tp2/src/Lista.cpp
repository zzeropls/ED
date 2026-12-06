#include "Lista.hpp"
#include <iostream>

template <typename TipoItem>
NoLista<TipoItem>::NoLista(TipoItem item) { this->item = item; }

template <typename TipoItem>
const NoLista<TipoItem>* NoLista<TipoItem>::get_prox() const { return this->prox; }

template <typename TipoItem>
TipoItem NoLista<TipoItem>::get_item() const { return this->item; }

template <typename TipoItem>
Lista<TipoItem>::Lista() {

}

template <typename TipoItem>
Lista<TipoItem>::~Lista() {
    NoLista<TipoItem> *remover;
    while(this->inicio) {
        remover = this->inicio;
        this->inicio = this->inicio->prox;
        delete remover;
    }
}

template <typename TipoItem>
int Lista<TipoItem>::get_tamanho() const { return this->tamanho; }

template <typename TipoItem>
const NoLista<TipoItem>* Lista<TipoItem>::get_inicio() const { return this->inicio; }

template <typename TipoItem>
void Lista<TipoItem>::inserir(TipoItem item) {
    if(this->inicio) {
        NoLista<TipoItem> *novo_no;
        if(this->inicio->item > item) { // Caso o item seja menor que o inicio atual 
            novo_no = new NoLista<TipoItem>(item);
            novo_no->prox = this->inicio;
            this->inicio = novo_no; // Redefinindo inicio
        } 
        else {
            NoLista<TipoItem> *no = this->inicio;
            while(no->prox && no->prox->item < item) // Encontrando posicao do novo no
                no = no->prox;
            
            if (no->item == item || (no->prox && no->prox->item == item)) {
                std::cerr << "ALERTA: Tentativa de inserir item " << item << " repetido na lista." << std::endl;
                return;
            }        

            novo_no = new NoLista<TipoItem>(item);
            novo_no->prox = no->prox;
            no->prox = novo_no;
        }
    } 
    else { // Se a lista está vazia
        this->inicio = new NoLista<TipoItem>(item);
    }
    this->tamanho++;
}

template <typename TipoItem>
void Lista<TipoItem>::remover(TipoItem item) {
    if(this->inicio) {
        NoLista<TipoItem> *no_remover;
        if(this->inicio->item == item) { 
            no_remover = this->inicio;
            this->inicio = this->inicio->prox; // Redefinindo inicio
        } 
        else {
            NoLista<TipoItem> *no = this->inicio;

            while(no->prox && no->prox->item < item) // Encontrando posicao do novo no
                no = no->prox;
            
            if (no->prox && no->prox->item == item) {
                no_remover = no->prox;
                no->prox = no->prox->prox;
            }  
            else {
                std::cerr << "ALERTA: Tentativa de inserir item " << item << " nao incluso na lista." << std::endl;
                return;
            }      
        }
        delete no_remover;
        tamanho--;
    } 
    else { // Se a lista está vazia
        std::cerr << "ALERTA: Tentativa de remover item " << item << " de uma lista vazia." << std::endl;
        return;
    }   
}

template <typename TipoItem>
bool Lista<TipoItem>::existe_item(TipoItem item) const {
    NoLista<TipoItem> *no = this->inicio;
    while(no && no->item < item) // Encontrando posicao do nó cantidato a ter o item
        no = no->prox;
    
    if(no && no->item == item)
        return true;

    return false;   
}

template <typename TipoItem>
bool Lista<TipoItem>::is_vazia() const { return !this->inicio; }