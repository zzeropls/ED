#include "Usuario.hpp"

int Usuario::prox_id = 0;

int Usuario::capacidade_inicial_compras = 0;
int Usuario::capacidade_inicial_produtos = 0;

int Usuario::total_usuarios() {
    return Usuario::prox_id;
}

void Usuario::set_capacidade_historico_compras(int capacidade) {
    Usuario::capacidade_inicial_compras = capacidade;
}

void Usuario::set_capacidade_historico_produtos(int capacidade) {
    Usuario::capacidade_inicial_produtos = capacidade;
}

Usuario::Usuario() {

}

Usuario::~Usuario() {

}

void Usuario::liberar() {
    delete this->historico_compras;
    delete this->historico_produtos;
}

const ListaArranjo<int>* Usuario::get_historico_compras() const {
    if(this->id == ID_INVALIDO)
        throw std::out_of_range("Tentativa de acessar historico de compras de um usuario nao inicializado.");
    // std::cerr << "[DEBUG] Usuario::get_historico_compras: usuario=" << this->id << " num_compras=" << this->historico_compras->get_num_itens() << std::endl;
    return this->historico_compras;
}

const ListaOrdenada<Registro<int, int>>* Usuario::get_historico_produtos() const {
    if(this->id == ID_INVALIDO)
        throw std::out_of_range("Tentativa de acessar historico de produtos de um usuario nao inicializado.");
    // std::cerr << "[DEBUG] Usuario::get_historico_produtos: usuario=" << this->id << " num_produtos=" << this->historico_produtos->get_num_itens() << std::endl;
    return this->historico_produtos;
}

int Usuario::registrar(std::string nome, int idade, std::string cidade, std::string estado, std::string nacionalidade) {
    if(this->id != ID_INVALIDO)
        throw std::out_of_range("Tentativa de sobrescrever um Usuario ja inicializado.");
    
    this->id = Usuario::prox_id++;
    this->nome = nome;
    this->idade = idade;
    this->cidade = cidade;
    this->estado = estado;
    this->nacionalidade = nacionalidade;
    this->historico_produtos = new ListaOrdenada<Registro<int, int>>(Usuario::capacidade_inicial_produtos);
    this->historico_compras = new ListaArranjo<int>(Usuario::capacidade_inicial_compras);

    // std::cerr << "[DEBUG] Usuario::registrar: id=" << this->id << " nome='" << this->nome << "' idade=" << this->idade << " cidade='" << this->cidade << "' estado='" << this->estado << "' nacionalidade='" << this->nacionalidade << "'" << std::endl;
    return this->id;
}

// Registro sequencial da compra (mantém a ordenação quando as compras são processadas em ordem)
void Usuario::atualizar_historico_compras(int id_compra) {
    // std::cerr << "[DEBUG] Usuario::comprar: usuario=" << this->id << " compra=" << id_compra << " produto=" << id_produto << " qtd=" << qtd_comprada << " estoque_usuario_produtos=" << this->historico_produtos->get_num_itens() << "" << std::endl;
    this->historico_compras->inserir(id_compra);
}

// Inserção ordenada de produto e quantidade, ou incremento de quantidade
void Usuario::atualizar_historico_produtos(int id_produto, int qtd_comprada) {
    this->historico_produtos->inserir_ou_incrementar(id_produto, qtd_comprada);
}

void Usuario::imprimir() const {
    if(this->id == ID_INVALIDO)
        throw std::out_of_range("Tentativa de imprimir usuario nao inicializado.");

    std::cout << "usuario " << this->id << " " << this->nome << " " << this->idade;
    std::cout << " " << this->cidade << " " << this->estado << " " << this->nacionalidade;
    
    if(this->historico_produtos->vazia())
        return;

    std::cout << "\n";
    this->historico_produtos->imprimir("produto");
}