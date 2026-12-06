#include "Grafo.hpp"
#include "MatrizAdj.hpp"
#include "ListaAdj.hpp"
#include <stdexcept>
#include <cassert>

Grafo::Grafo(int capacidade_inicial, double proporcao_aumento, char armazenamento) {
    if(capacidade_inicial <= 0) 
        throw std::out_of_range("Capacidade inicial do grafo " + std::to_string(capacidade_inicial) + " invalida.");
    
    switch (armazenamento) {
        case 'M':
            this->arestas = new MatrizAdj(capacidade_inicial);
            break;
        case 'L':
            this->arestas = new ListaAdj(capacidade_inicial);
            break;
        default:
            std::string mensagem_erro = "Modo de armazenamento \'" + armazenamento;
            mensagem_erro += "\' invalido.";
            throw std::out_of_range(mensagem_erro);
    }

    this->nos = new ItemSistema[capacidade_inicial];
    this->armazenamento = armazenamento;
    this->capacidade = capacidade_inicial;
    this->proporcao_aumento = proporcao_aumento;
}

Grafo::~Grafo() {
    delete[] this->nos;
    delete this->arestas;
}

void Grafo::validar_no(int posicao_no) const {
    if(posicao_no < 0 || posicao_no >= num_nos)
        throw std::out_of_range("Posicao " + std::to_string(posicao_no) + " invalida para grafo com " 
                               + std::to_string(num_nos) + " nos.");
}

bool Grafo::existe_aresta(int origem, int destino) const {
    this->validar_no(origem);
    this->validar_no(destino);
    return this->arestas->existe_aresta(origem, destino);
}

int Grafo::get_grau_entrada(int posicao_no) const {
    this->validar_no(posicao_no);
    return this->arestas->get_grau_entrada(posicao_no);
}

void Grafo::imprimir_entradas(int posicao_no) const {
    this->validar_no(posicao_no);
    this->arestas->imprimir_entradas(posicao_no, this->nos);
}

void Grafo::imprimir_saidas(int posicao_no) const {
    this->validar_no(posicao_no);
    this->arestas->imprimir_saidas(posicao_no, this->nos);
}

void Grafo::imprimir_mutuos(int posicao_no) const {
    this->validar_no(posicao_no);
    this->arestas->imprimir_mutuos(posicao_no, this->nos);
}

void Grafo::adicionar_no(const ItemSistema &no) {
    if(this->num_nos == this->capacidade) {
        int nova_capacidade = this->capacidade * this->proporcao_aumento;

        ItemSistema *nos_expandido = new ItemSistema[nova_capacidade]; // Aumentando vetor de nós
        assert(nos_expandido && "ERRO: Nao foi possivel realocar vetor de nos em grafo.");

        for(int i = 0; i < this->num_nos; i++)
            nos_expandido[i] = this->nos[i]; // Copiando informação prévia

        this->arestas->aumentar_capacidade(nova_capacidade); // Aumentando conjunto de arestas

        delete[] this->nos;
        this->nos = nos_expandido;

        this->capacidade = nova_capacidade;
    }
    this->nos[this->num_nos] = no;
    this->arestas->inicializar_novo_no();
    this->num_nos++;
}

void Grafo::remover_aresta(int origem, int destino) {
    this->validar_no(origem);
    this->validar_no(destino);
    this->arestas->remover(origem, destino);
}

void Grafo::adicionar_aresta(int origem, int destino) {
    this->validar_no(origem);
    this->validar_no(destino);
    this->arestas->adicionar(origem, destino);
}

void Grafo::mudar_armazenamento(char novo_modo) {
    if(novo_modo == MATRIZ) {
        if(this->arestas->get_tipo() == MATRIZ)
            throw std::logic_error("Modo de armazenamento por matriz ja esta sendo utilizado.");

        ListaAdj *lista = dynamic_cast<ListaAdj*>(this->arestas);
        this->arestas = new MatrizAdj(lista);
        delete lista;
    } else if(novo_modo == LISTA) {
        if(this->arestas->get_tipo() == LISTA)
            throw std::logic_error("Modo de armazenamento por matriz ja esta sendo utilizado.");

        MatrizAdj *matriz = dynamic_cast<MatrizAdj*>(this->arestas);
        this->arestas = new ListaAdj(matriz);
        delete matriz;
    } else {
        std::string mensagem_erro = "Modo de armazenamento \'" + novo_modo;
        mensagem_erro += "\' invalido.";
        throw std::out_of_range(mensagem_erro);
    }
}

double* Grafo::get_proximidades(int origem) const {
    this->validar_no(origem);
    
    double *proximidades = new double[this->num_nos];
    int *distancias = this->arestas->get_distancias(origem);

    for(int i = 0; i < this->num_nos; i++) 
        proximidades[i] = (distancias[i] > 0) ? 2.0 / distancias[i] : 0;

    delete[] distancias;
    return proximidades;
}

double Grafo::get_afinidade(int origem, int destino) const {
    this->validar_no(origem);
    this->validar_no(destino);
    return this->arestas->afinidade(origem, destino);
}
