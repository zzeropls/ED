#include "ListaAdj.hpp"
#include "MatrizAdj.hpp"
#include <iostream>
#include <cassert>

ListaAdj::ListaAdj(int capacidade_inicial) {
    this->L = new Lista<int>*[capacidade_inicial];
    this->capacidade = capacidade_inicial;
}

ListaAdj::ListaAdj(const MatrizAdj *matriz) {
    this->L = new Lista<int>*[matriz->capacidade];
    for(int i = 0; i < matriz->num_nos; i++) {
        this->L[i] = new Lista<int>;
        for(int j = 0; j < matriz->num_nos; j++) {
            if(matriz->M[i][j]) {
                this->L[i]->inserir(j);
            }
        }
    }

    this->capacidade = matriz->capacidade;
    this->num_arestas = matriz->num_arestas;
    this->num_nos = matriz->num_nos;
}

ListaAdj::~ListaAdj() {
    for(int i = 0; i < this->num_nos; i++) 
        delete this->L[i];

    delete[] this->L;
}

int ListaAdj::get_tipo() { return LISTA; }

void ListaAdj::aumentar_capacidade(int nova_capacidade) {
    Lista<int>** lista_expandida = new Lista<int>*[nova_capacidade]; // Criando nova lista aumentada
    assert(lista_expandida && "ERRO: Nao foi possivel realocar memoria para lista de adjacencia L.");

    for(int i = 0; i < this->num_nos; i++)
        lista_expandida[i] = this->L[i]; // Copiando informação prévia
    
    delete[] this->L;
    this->L = lista_expandida;
}

void ListaAdj::inicializar_novo_no() {  
    this->L[this->num_nos] = new Lista<int>();
    this->num_nos++;
}

int ListaAdj::get_grau_entrada(int posicao_no) const {
    return this->L[posicao_no]->get_tamanho();
}

void ListaAdj::adicionar(int origem, int destino) {
    this->L[origem]->inserir(destino);
    this->num_arestas++;
}

void ListaAdj::remover(int origem, int destino) {
    this->L[origem]->remover(destino);
    this->num_arestas--;
}

bool ListaAdj::existe_aresta(int origem, int destino) const {
    return this->L[origem]->existe_item(destino);
}

void ListaAdj::imprimir_entradas(int posicao_no, ItemSistema nos[]) const {
    for(int i = 0; i < this->num_nos; i++)
        if(this->L[i]->existe_item(posicao_no))
            std::cout << " " << nos[i];
}

void ListaAdj::imprimir_saidas(int posicao_no, ItemSistema nos[]) const {
    const NoLista<int> *vizinho = this->L[posicao_no]->get_inicio();
    int posicao_saida;
    while(vizinho) {
        posicao_saida = vizinho->get_item();
        std::cout << " " << nos[posicao_saida];

        vizinho = vizinho->get_prox();
    }
}

void ListaAdj::imprimir_mutuos(int posicao_no, ItemSistema nos[]) const {
    const NoLista<int> *vizinho = this->L[posicao_no]->get_inicio();
    int posicao_saida;
    while(vizinho) {
        posicao_saida = vizinho->get_item();
        if(this->L[posicao_saida]->existe_item(posicao_no))
            std::cout << " " << nos[posicao_saida];
        
        vizinho = vizinho->get_prox();
    }
}

int* ListaAdj::get_distancias(int origem) const {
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

        const NoLista<int> *vizinho = this->L[posicao_no]->get_inicio(); // Obtendo primeiro vizinho do nó
        while(vizinho) { // Percorrendo posições dos nós vizinhos
            int posicao_vizinho = vizinho->get_item();

            if(distancias[posicao_vizinho] == INALCANCAVEL) { // Caso ainda não tenha sido visitado
                distancias[posicao_vizinho] = distancia_atual; // Registra distância (e, consequentemente, que ele já foi visitado)
                proximos_nos.inserir(posicao_vizinho); // Adiciona na fila de visitações
            }

            vizinho = vizinho->get_prox();
        }
    }
    return distancias;
}

// Compara os conjuntos de vizinhos utilizando o fato de que as listas estão em ordem crescente
// OBS: lógica similar ao merge do mergesort
double ListaAdj::afinidade(int origem, int destino) const {
    double tam_uniao = 0, tam_intersecao = 0;

    const NoLista<int> *vizinho_origem = this->L[origem]->get_inicio();
    const NoLista<int> *vizinho_destino = this->L[destino]->get_inicio();

    // Percorrendo posições dos nós vizinhos
    while(vizinho_origem && vizinho_destino) { // Enquanto restarem vizinhos nas duas listas
        int v1 = vizinho_origem->get_item();
        int v2 = vizinho_destino->get_item();

        if(v1 < v2) { // Nó v1 é viznho do nó em 'origem' e não do em 'destino'
            vizinho_origem = vizinho_origem->get_prox();
        } else if(v2 < v1) { // Nó v2 é viznho do nó em 'destino' e não do em 'origem'
            vizinho_destino = vizinho_destino->get_prox();
        } else { // Nó v1 == v2 é viznho do nó em 'origem' e do em 'destino'
            vizinho_origem = vizinho_origem->get_prox();
            vizinho_destino = vizinho_destino->get_prox();
            tam_intersecao++;
        }
        tam_uniao++;
    }

    // Percorrendo nós restantes em alguma das listas de adjacência
    while(vizinho_origem || vizinho_destino) {
        while(vizinho_origem) { // Termina de 
            vizinho_origem = vizinho_origem->get_prox();
            tam_uniao++;
        }
        while(vizinho_destino) {
            vizinho_destino = vizinho_destino->get_prox();
            tam_uniao++;
        }
    }
    
    if(tam_uniao > 0)
        return tam_intersecao / tam_uniao;
    return 0;
}
