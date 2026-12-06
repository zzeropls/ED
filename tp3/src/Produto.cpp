#include "Produto.hpp"
#include <iostream>

int Produto::prox_id = 0;

int Produto::total_produtos() {
    return Produto::prox_id;
}

int Produto::capacidade_inicial_compras = 0;
int Produto::capacidade_inicial_reposicoes = 0;
int Produto::capacidade_inicial_compradores = 0;

void Produto::set_capacidade_historico_compras(int capacidade) {
    Produto::capacidade_inicial_compras = capacidade;
}

void Produto::set_capacidade_historico_reposicoes(int capacidade) {
    Produto::capacidade_inicial_reposicoes = capacidade;
}

void Produto::set_capacidade_historico_compradores(int capacidade) {
    Produto::capacidade_inicial_compradores = capacidade;
}


Produto::Produto() {

}

Produto::~Produto() {

}

void Produto::liberar() {
    delete this->historico_compradores;
    delete this->historico_compras;
    delete this->historico_reposicoes;
}

// void Produto::validar_acesso() const {
//     if(this->id == ID_INVALIDO)
//         throw std::out_of_range("Tentativa de imprimir compra nao inicializada.");
// }

const ListaArranjo<int>* Produto::get_historico_compras() const {
    if(this->id == ID_INVALIDO)
        throw std::out_of_range("Tentativa de acessar historico de compras de um produto nao inicializado.");
    // std::cerr << "[DEBUG] Produto::get_historico_compras: produto=" << this->id << " num_compras=" << this->historico_compras->get_num_itens() << std::endl;
    return this->historico_compras;
}
const ListaArranjo<int>* Produto::get_historico_reposicoes() const {
    if(this->id == ID_INVALIDO)
        throw std::out_of_range("Tentativa de acessar historico de reposicoes de um produto nao inicializado.");
    // std::cerr << "[DEBUG] Produto::get_historico_reposicoes: produto=" << this->id << " num_reposicoes=" << this->historico_reposicoes->get_num_itens() << std::endl;
    return this->historico_reposicoes;
}
const ListaOrdenada<Registro<int, int>>* Produto::get_historico_compradores() const {
    if(this->id == ID_INVALIDO)
        throw std::out_of_range("Tentativa de acessar historico de compradores de um produto nao inicializado.");
    // std::cerr << "[DEBUG] Produto::get_historico_compradores: produto=" << this->id << " num_compradores=" << this->historico_compradores->get_num_itens() << std::endl;
    return this->historico_compradores;
}

bool Produto::tem_estoque(int demanda) const {
    if(this->id == ID_INVALIDO)
        throw std::out_of_range("Tentativa de acessar estoque de um produto nao inicializado.");

    return this->qtd_disponivel >= demanda;
}

int Produto::registrar(std::string nome, float preco, int qtd_inicial, std::string marca, std::string categoria, std::string condicao) {
    if(this->id != ID_INVALIDO)
        throw std::out_of_range("Tentativa de sobrescrever um produto ja inicializado.");
    
    this->id = Produto::prox_id++;
    this->nome = nome;
    this->preco = preco;
    this->qtd_disponivel = qtd_inicial;
    this->marca = marca;
    this->categoria = categoria;
    this->condicao = condicao;
    this->historico_compradores = new ListaOrdenada<Registro<int, int>>(Produto::capacidade_inicial_compradores);
    this->historico_compras = new ListaArranjo<int>(Produto::capacidade_inicial_compras);
    this->historico_reposicoes = new ListaArranjo<int>(Produto::capacidade_inicial_reposicoes);

    // std::cerr << "[DEBUG] Produto::registrar: id=" << this->id << " nome='" << this->nome << "' preco=" << this->preco << " qtd_inicial=" << this->qtd_disponivel << " categoria='" << this->categoria << "' marca='" << this->marca << "' condicao='" << this->condicao << "' historico_compradores_cap=" << Produto::capacidade_inicial_compradores << " historico_compras_cap=" << Produto::capacidade_inicial_compras << " historico_reposicoes_cap=" << Produto::capacidade_inicial_reposicoes << std::endl;
    return this->id;
}

int Produto::get_qtd_disponivel() const {
    return this->qtd_disponivel;
}

void Produto::vender(int id_compra, int id_comprador, int qtd_comprada) {
    if(!this->tem_estoque(qtd_comprada))
        throw std::invalid_argument("Quantidade comprada de " + std::to_string(qtd_comprada) + " supera o estoque de " + std::to_string(this->qtd_disponivel) + " do produto " + std::to_string(this->id)+ " .");
    
    // std::cerr << "[DEBUG] Produto::vender: id=" << this->id << " id_compra=" << id_compra << " id_comprador=" << id_comprador << " qtd_comprada=" << qtd_comprada << " estoque_antes=" << this->qtd_disponivel << " historico_compras_size=" << this->historico_compras->get_num_itens() << " historico_compradores_size=" << this->historico_compradores->get_num_itens() << std::endl;
    this->historico_compras->inserir(id_compra);
    this->historico_compradores->inserir_ou_incrementar(id_comprador, qtd_comprada);
    this->qtd_disponivel -= qtd_comprada;
    // std::cerr << "[DEBUG] Produto::vender: estoque_depois=" << this->qtd_disponivel << " historico_compras_size=" << this->historico_compras->get_num_itens() << " historico_compradores_size=" << this->historico_compradores->get_num_itens() << std::endl;
}

void Produto::repor(int id_reposicao, int qtd_reposta) {
    if(this->id == ID_INVALIDO)
        throw std::out_of_range("Tentativa de repor um produto nao inicializado. Id da reposicao: " + std::to_string(id_reposicao) + " .");

    // std::cerr << "[DEBUG] Produto::repor: id=" << this->id << " id_reposicao=" << id_reposicao << " qtd_reposta=" << qtd_reposta << " estoque_antes=" << this->qtd_disponivel << " historico_reposicoes_size=" << this->historico_reposicoes->get_num_itens() << std::endl;
    this->historico_reposicoes->inserir(id_reposicao);
    this->qtd_disponivel += qtd_reposta;
    // std::cerr << "[DEBUG] Produto::repor: estoque_depois=" << this->qtd_disponivel << " historico_reposicoes_size=" << this->historico_reposicoes->get_num_itens() << std::endl;
}

void Produto::imprimir() const {
    if(this->id == ID_INVALIDO)
        throw std::out_of_range("Tentativa de imprimir produto nao inicializado.");

    std::cout.precision(2);
    std::cout << std::fixed;
    std::cout << "produto " << this->id << " " << this->nome << " " << this->preco;
    std::cout << " " << this->qtd_disponivel << " " << this->categoria << " " << this->marca << " " << this->condicao;

    if(this->historico_compradores->vazia())
        return;

    std::cout << "\n";
    this->historico_compradores->imprimir("usuario");
}