#include "ItemSistema.hpp"

ItemSistema::ItemSistema() {}

ItemSistema::~ItemSistema() {}

int ItemSistema::get_id() const { 
    if(this->id == SEM_ID) 
        std::cerr << "ALERTA: tentativa de acessar id de ItemSistema nao incializado!\n";
    
    return this->id; 
}

void ItemSistema::set_id(int id) { this->id = id; }

std::string ItemSistema::get_nome() const { 
    if(this->id == SEM_ID) 
        std::cerr << "ALERTA: tentativa de acessar nome de ItemSistema nao incializado!\n";
    else if(this->nome == "SEM NOME!")
        std::cerr << "ALERTA: tentativa de acessar nome dO ItemSistema de id " << this->id << ", que nao foi definido!\n";
    
    return this->nome; 
}

void ItemSistema::set_nome(std::string nome) { this->nome = nome; }

ItemSistema& ItemSistema::operator=(const ItemSistema& i) {
    this->id = i.id;
    this->nome = i.nome;
    return *this;
}

std::ostream& operator<<(std::ostream& os, const ItemSistema& item) { 
    os << item.get_nome(); 
    return os;
}