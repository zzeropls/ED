#include "MatrizAdj.hpp"
#include "ListaAdj.hpp"
#include <iostream>
#include <cstdio>
#include <cassert>

MatrizAdj::MatrizAdj(int capacidade_inicial) {
    this->M = new bool*[capacidade_inicial];

    for(int i = 0; i < capacidade_inicial; i++)
        this->M[i] = new bool[capacidade_inicial];
    
    this->capacidade = capacidade_inicial;
}

MatrizAdj::MatrizAdj(const ListaAdj *lista) {
    this->M = new bool*[lista->capacidade];

    for(int i = 0; i < lista->capacidade; i++)
        this->M[i] = new bool[lista->capacidade];

    for(int i = 0; i < lista->num_nos; i++) {
        for(int j = 0; j < lista->num_nos; j++)
            this->M[i][j] = 0;
        
        const NoLista<int> *it_saidas = lista->L[i]->get_inicio();
        while(it_saidas) {
            this->M[i][it_saidas->get_item()] = 1;
            it_saidas = it_saidas->get_prox();
        }
    }

    this->capacidade = lista->capacidade;
    this->num_arestas = lista->num_arestas;
    this->num_nos = lista->num_nos;
}

MatrizAdj::~MatrizAdj() {
    for(int i = 0; i < this->capacidade; i++) 
        delete[] this->M[i];

    delete[] this->M;
}

int MatrizAdj::get_tipo() { return MATRIZ; }

void MatrizAdj::aumentar_capacidade(int nova_capacidade) {
    bool **matriz_expandida = new bool*[nova_capacidade]; // Criando nova matriz aumentada
    assert(matriz_expandida && "ERRO: Nao foi possivel realocar matriz de adjacencia M.\n");

    for(int i = 0; i < nova_capacidade; i++) {
        matriz_expandida[i] = new bool[nova_capacidade]; // Alocando nova linha
        assert(matriz_expandida[i] && "ERRO: Nao foi possivel realocar linha da matriz de adjacencia M.\n");
    }

    for(int i = 0; i < this->capacidade; i++) {
        for(int j = 0; j < this->capacidade; j++)
            matriz_expandida[i][j] = this->M[i][j]; // Copiando informação prévia
        delete[] this->M[i]; // Desalocando linha antiga
    }

    delete[] this->M;
    this->M = matriz_expandida;

    this->capacidade = nova_capacidade;
}

void MatrizAdj::inicializar_novo_no() {
    for(int i = 0; i <= this->num_nos; i++) {
        this->M[i][this->num_nos] = 0;
        this->M[this->num_nos][i] = 0;
    }
    this->num_nos++;
}

int MatrizAdj::get_grau_entrada(int posicao_no) const {
    int soma = 0;
    for(int i = 0; i < this->num_nos; i++)
        if(this->M[i][posicao_no]) 
            soma++;
    return soma;
}

void MatrizAdj::adicionar(int origem, int destino) {
    if(this->M[origem][destino]) {
        std::cerr << "ALERTA: Tentativa de adiconar aresta preexistente entre " << origem << " e " << destino << std::endl;
        return;
    }
    this->M[origem][destino] = 1;
    this->num_arestas++;
}

void MatrizAdj::remover(int origem, int destino) {
    if(!this->M[origem][destino]) {
        std::cerr << "ALERTA: Tentativa de remover aresta inexistente entre " << origem << " e " << destino << std::endl;
        return;
    }
    this->M[origem][destino] = 0;
    this->num_arestas--;
}

bool MatrizAdj::existe_aresta(int origem, int destino) const {
    return this->M[origem][destino];
}

void MatrizAdj::imprimir_entradas(int posicao_no, ItemSistema nos[]) const {
    for(int i = 0; i < this->num_nos; i++) 
        if(this->M[i][posicao_no]) 
            std::cout << " " << nos[i];
}

void MatrizAdj::imprimir_saidas(int posicao_no, ItemSistema nos[]) const {
    for(int j = 0; j < this->num_nos; j++)
        if(this->M[posicao_no][j])
            std::cout << " " << nos[j];
}

void MatrizAdj::imprimir_mutuos(int posicao_no, ItemSistema nos[]) const {
    for(int i = 0; i < this->num_nos; i++)
        if(this->M[i][posicao_no] && this->M[posicao_no][i]) 
            std::cout << " " << nos[i];
}

int* MatrizAdj::get_distancias(int origem) const {
    int *distancias = new int[this->num_nos]; 

    for(int i = 0; i < this->num_nos; i++) 
        distancias[i] = INALCANCAVEL; 
    distancias[origem] = 0;

    Fila<int> proximos_nos; // Criando fila de nós a serem visitados
    proximos_nos.inserir(origem);

    // Percorrendo nós por nível e armazenando distâncias
    while(proximos_nos.nao_esta_vazia()) { 
        int posicao_no = proximos_nos.remover();
        int distancia_atual = distancias[posicao_no] + 1;

        // Percorrendo posições dos nós vizinhos
        for(int j = 0; j < this->num_nos; j++) {
            // Caso o nó seja vizinho e ele ainda não tenha sido visitado
            if(this->M[posicao_no][j] && distancias[j] == INALCANCAVEL) { 
                distancias[j] = distancia_atual; // Registra distância (e, consequentemente, que ele já foi visitado)
                proximos_nos.inserir(j); // Adiciona na fila de visitações
            }
        }
    }
    return distancias;
}

int MatrizAdj::encontrar_proximo_vizinho(int no, int posicao_inicial) const {
    int i = posicao_inicial;
    while(i < this->num_nos && !this->M[no][i]) i++; // Procurando posição dos vizinhos do nó em 'origem'
    return i;
}

double MatrizAdj::afinidade(int origem, int destino) const {
    double tam_uniao = 0, tam_intersecao = 0;

    int v1 = encontrar_proximo_vizinho(origem, 0);
    int v2 = encontrar_proximo_vizinho(destino, 0);

    // Percorrendo posições dos nós vizinhos
    while(v1 < this->num_nos && v2 < this->num_nos) { 
        if(v1 < v2) { // Nó v1 é viznho do nó em 'origem' e não do em 'destino'
            v1 = this->encontrar_proximo_vizinho(origem, v1+1);
        } else if(v2 < v1) { // Nó v2 é viznho do nó em 'destino' e não do em 'origem'
            v2 = this->encontrar_proximo_vizinho(destino, v2+1);
        } else { // Nó v1 == v2 é viznho do nó em 'origem' e do em 'destino'
            v1 = this->encontrar_proximo_vizinho(origem, v1+1);
            v2 = this->encontrar_proximo_vizinho(destino, v2+1);
            tam_intersecao++;
        }
        tam_uniao++;
    }

    // Percorrendo nós restantes em alguma das listas de adjacência
    while(v1 < this->num_nos || v2 < this->num_nos) {
        while(v1 < this->num_nos) {
            v1 = this->encontrar_proximo_vizinho(origem, v1+1);
            tam_uniao++;
        }
        while(v2 < this->num_nos) {
            v2 = this->encontrar_proximo_vizinho(destino, v2+1);
            tam_uniao++;
        }
    }

    if(tam_uniao > 0)
        return tam_intersecao / tam_uniao;
    else return 0;
}