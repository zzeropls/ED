#include "Dicionario.hpp"
#include <cassert>

Dicionario::Dicionario(int capacidade_inicial_usuarios, double proporcao_aumento_usuarios, 
                       int capacidade_inicial_temas, double proporcao_aumento_temas) 
{
    this->usuarios = new Usuario[capacidade_inicial_usuarios];
    this->temas = new Tema[capacidade_inicial_temas];
    this->posicao_usuarios_GT = new int[capacidade_inicial_usuarios];
    this->posicao_temas_GT = new int[capacidade_inicial_temas];

    this->capacidade_usuarios = capacidade_inicial_usuarios;
    this->capacidade_temas = capacidade_inicial_temas;
    this->proporcao_aumento_usuarios = proporcao_aumento_usuarios;
    this->proporcao_aumento_temas = proporcao_aumento_temas;
}

Dicionario::~Dicionario() {
    delete[] this->usuarios;
    delete[] this->temas;
    delete[] this->posicao_usuarios_GT;
    delete[] this->posicao_temas_GT;
}

int Dicionario::get_num_usuarios() const { return this->total_usuarios; }

const Usuario& Dicionario::registrar_novo_usuario(std::string nome, int idade) {
    if(this->total_usuarios == this->capacidade_usuarios) {
        int nova_capacidade = this->capacidade_usuarios * this->proporcao_aumento_usuarios;

        // Aumentando capacidade de usuários
        Usuario* usuarios_expandido = new Usuario[nova_capacidade]; // Criando novo vetor aumentado para usuários
        assert(usuarios_expandido && "ERRO: Nao foi possivel realocar memoria para vetor de usuarios.");
        for(int i = 0; i < this->total_usuarios; i++)
            usuarios_expandido[i] = this->usuarios[i];// Copiando informação prévia

        delete[] this->usuarios;
        this->usuarios = usuarios_expandido;

        // Aumentando capacidade de posições
        int *posicao_usuarios_GT_expandido = new int[nova_capacidade]; // Criando novo vetor aumentado para posições
        assert(posicao_usuarios_GT_expandido && "ERRO: Nao foi possivel realocar memoria para vetor de posicoes usuarios.");
        for(int i = 0; i < this->total_usuarios; i++)
            posicao_usuarios_GT_expandido[i] = this->posicao_usuarios_GT[i];// Copiando informação prévia

        delete[] this->posicao_usuarios_GT;
        this->posicao_usuarios_GT = posicao_usuarios_GT_expandido;

        this->capacidade_usuarios = nova_capacidade;
    }
    int id = this->total_usuarios;

    this->usuarios[id].set_id(id);
    this->usuarios[id].set_nome(nome);
    this->usuarios[id].set_idade(idade);

    this->posicao_usuarios_GT[id] = id + this->total_temas;

    this->total_usuarios++;
    return this->usuarios[id];
}

const Tema& Dicionario::registrar_novo_tema(std::string nome, char tipo) {
    if(this->total_temas == this->capacidade_temas) {
        int nova_capacidade = this->capacidade_temas * this->proporcao_aumento_temas;

        Tema* temas_expandido = new Tema[nova_capacidade]; // Criando novo vetor aumentado para temas
        assert(temas_expandido && "ERRO: Nao foi possivel realocar memoria para vetor de posicoes temas.");
        for(int i = 0; i < this->total_temas; i++)
            temas_expandido[i] = this->temas[i]; // Copiando informação prévia

        delete[] this->temas;
        this->temas = temas_expandido;

        // Aumentando capacidade de posições
        int *posicao_temas_GT_expandido = new int[nova_capacidade]; // Criando novo vetor aumentado para posições
        assert(posicao_temas_GT_expandido && "ERRO: Nao foi possivel realocar memoria para vetor de temas.");
        for(int i = 0; i < this->total_temas; i++)
            posicao_temas_GT_expandido[i] = this->posicao_temas_GT[i];// Copiando informação prévia

        delete[] this->posicao_temas_GT;
        this->posicao_temas_GT = posicao_temas_GT_expandido;

        this->capacidade_temas = nova_capacidade;
    }
    int id = this->total_temas;

    this->temas[id].set_id(id);
    this->temas[id].set_nome(nome);
    this->temas[id].set_tipo_tema(tipo);

    this->posicao_temas_GT[id] = id + this->total_usuarios;

    this->total_temas++;
    return this->temas[id];
}

void Dicionario::validar_id_usuario(int id) const {
    if(id < 0 || id >= this->total_usuarios)
        throw std::out_of_range("Id de usuario " + std::to_string(id) + " invalido.");
}

void Dicionario::validar_id_tema(int id) const {
    if(id < 0 || id >= this->total_temas)
        throw std::out_of_range("Id de tema " + std::to_string(id) + " invalido.");
}

const Usuario& Dicionario::get_usuario(int id) const {
    this->validar_id_usuario(id);
    return this->usuarios[id];
}

const Tema& Dicionario::get_tema(int id) const {
    this->validar_id_tema(id);
    return this->temas[id];
}


int Dicionario::get_posicao_usuario_GS(int id) const { 
    this->validar_id_usuario(id);    
    return id; // Posicoes no grafo social correspondem diretamente aos ids dos usuários
}

int Dicionario::get_posicao_usuario_GT(int id) const { 
    this->validar_id_usuario(id);
    return this->posicao_usuarios_GT[id];
}

int Dicionario::get_posicao_tema_GT(int id) const {
    this->validar_id_tema(id);
    return this->posicao_temas_GT[id];
}
