#include "Tema.hpp"

Tema::Tema() {}

Tema& Tema::operator=(const Tema& t) {
    this->id = t.id;
    this->nome = t.nome;
    this->tipo = t.tipo;
    return *this;
}

Tema::~Tema() {}

void Tema::set_tipo_tema(char tipo) { this->tipo = tipo; }