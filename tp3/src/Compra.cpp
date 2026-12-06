#include "Compra.hpp"
#include <stdexcept>
#include <cassert>

int Compra::prox_id = 0;

int Compra::total_compras() {
    return prox_id;
}

Compra::Compra() { 
    
}

Compra::~Compra() { 
    
}

void Compra::liberar() {
    delete[] this->produtos;
    delete[] this->quantidades;
}

// Inicialização da compra
int Compra::registrar(int id_usuario, int timestamp, const ListaOrdenada<Registro<int, int>> *lista_produtos) {
    this->id = Compra::prox_id++;
    this->id_usuario = id_usuario;
    this->timestamp = timestamp;

    this->num_produtos = lista_produtos->get_num_itens();
    assert(this->num_produtos > 0);
    this->produtos = new int[this->num_produtos];
    this->quantidades = new int[this->num_produtos];

    for(int i = 0; i < this->num_produtos; i++) {
        this->produtos[i] = lista_produtos->get_item(i).get_chave();
        this->quantidades[i] = lista_produtos->get_item(i).get_valor();
    }

    return this->id;
}

int Compra::get_timestamp() const {
    return this->timestamp;
}


void Compra::imprimir() const {
    if(this->id == ID_INVALIDO)
        throw std::out_of_range("Tentativa de imprimir compra nao inicializada.");

    std::cout << "compra " << this->id  << " timestamp " << this->timestamp << " usuario " << this->id_usuario;

    if(this->num_produtos == 0)
        return;
    
    std::cout << "\n";
    int i = 0;
    for(i = 0; i < this->num_produtos - 1; i++) 
        std::cout << "produto_" << i+1 << " " << this->produtos[i] << " " << this->quantidades[i] << " ";
    std::cout << "produto_" << i+1 << " " << this->produtos[i] << " " << this->quantidades[i];
}