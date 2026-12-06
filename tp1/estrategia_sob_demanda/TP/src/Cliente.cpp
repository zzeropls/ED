#include "Cliente.hpp"

int Cliente::num_clientes = 0;

int Cliente::get_num_clientes() { return Cliente::num_clientes; }

Cliente::Cliente() {
    this->id = Cliente::num_clientes++; // Inicializando id do cliente corretamente
    this->carteira = new Carteira(); // Alocando carteira
}

Cliente::~Cliente() {
    delete this->carteira;
}

void Cliente::comprar(Acao *acao) {
    this->carteira->inserir(acao);
}

void Cliente::vender(Acao *acao) {
    this->carteira->remover(acao);
}

const Carteira* Cliente::get_carteira() const {
    return this->carteira;
}
