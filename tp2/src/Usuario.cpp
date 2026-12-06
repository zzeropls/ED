#include "Usuario.hpp"

Usuario::Usuario() {}

Usuario& Usuario::operator=(const Usuario& u) {
    this->id = u.id;
    this->nome = u.nome;
    this->idade = u.idade;
    return *this;
}

Usuario::~Usuario() {}

void Usuario::set_idade(int idade) { this->idade = idade; }