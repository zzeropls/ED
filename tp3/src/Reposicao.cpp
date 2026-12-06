#include "Reposicao.hpp"
#include <stdexcept>

int Reposicao::prox_id = 0;

int Reposicao::total_reposicoes() {
    return prox_id;
}

Reposicao::Reposicao() { 

}

Reposicao::~Reposicao() { 
    
}

void Reposicao::liberar() {
    delete[] this->produtos;
    delete[] this->quantidades;
}

int Reposicao::registrar(int timestamp, const ListaOrdenada<Registro<int, int>> *lista_produtos) {
    this->id = Reposicao::prox_id++;
    this->timestamp = timestamp;

    this->num_produtos = lista_produtos->get_num_itens();
    this->produtos = new int[this->num_produtos];
    this->quantidades = new int[this->num_produtos];

    // std::cerr << "[DEBUG] Reposicao::registrar: id=" << this->id << " timestamp=" << this->timestamp << " num_produtos=" << this->num_produtos << std::endl;
    for(int i = 0; i < this->num_produtos; i++) {
        this->produtos[i] = lista_produtos->get_item(i).get_chave();
        this->quantidades[i] = lista_produtos->get_item(i).get_valor();
        // std::cerr << "[DEBUG] Reposicao::registrar: produto[" << i << "]=" << this->produtos[i] << " qtd=" << this->quantidades[i] << std::endl;
    }

    return this->id;
}

int Reposicao::get_timestamp() const {
    return this->timestamp;
}

void Reposicao::imprimir() const {
    if(this->id == ID_INVALIDO)
        throw std::out_of_range("Tentativa de imprimir reposicao nao inicializada.");

    // std::cerr << "[DEBUG] Reposicao::imprimir: id=" << this->id << " timestamp=" << this->timestamp << " num_produtos=" << this->num_produtos << std::endl;
    std::cout << "reposicao " << this->id << " timestamp " << this->timestamp;
    
    if(this->num_produtos == 0)
        return;
    
    std::cout << "\n";
    int i = 0;
    for(i = 0; i < this->num_produtos - 1; i++) 
        std::cout << "produto_" << i+1 << " " << this->produtos[i] << " " << this->quantidades[i] << " ";
    std::cout << "produto_" << i+1 << " " << this->produtos[i] << " " << this->quantidades[i];
}