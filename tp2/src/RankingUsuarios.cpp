#include "RankingUsuarios.hpp"
#include <cassert>

// Comparação de pontuações de usuários com desempate via id.
bool PontuacaoUsuario::operator< (const PontuacaoUsuario& p) {
    if(this->pontuacao < p.pontuacao)
        return true;

    if(this->pontuacao > p.pontuacao)
        return false;

    return this->id > p.id;
}

RankingUsuarios::RankingUsuarios(int capacidade) { 
    this->pontuacoes = new PontuacaoUsuario[capacidade];
    this->capacidade = capacidade;
}

RankingUsuarios::~RankingUsuarios() { 
    delete[] this->pontuacoes;
}

void RankingUsuarios::inserir(int id, double pontuacao) {
    assert(this->num_itens < this->capacidade && "ERRO: capacidade do ranking atingida.");
    this->pontuacoes[this->num_itens].id = id;
    this->pontuacoes[this->num_itens].pontuacao = pontuacao;
    this->num_itens++;
}

// Partição clássica do quicksort (para ordenação decrescente)
void RankingUsuarios::particionar(int esq, int dir, int &i, int &j) {
    i = esq; 
    j = dir;

    PontuacaoUsuario pivo = pontuacoes[(dir + esq) / 2];
    do {
        while(pivo < this->pontuacoes[i]) i++;
        while(this->pontuacoes[j] < pivo) j--;
        if(i <= j) {
            PontuacaoUsuario aux = this->pontuacoes[i];
            this->pontuacoes[i] = this->pontuacoes[j];
            this->pontuacoes[j] = aux;
            i++; 
            j--;
        }
    } while(i <= j);
}

// Ordenação decrescente recursiva clássica do quicksort
void RankingUsuarios::ordenar(int esq, int dir) {
    int i, j;
    this->particionar(esq, dir, i, j);
    if(j > esq) 
        this->ordenar(esq, j);
    if(dir > i) 
        this->ordenar(i, dir);
}

// Algoritmo do quicksort otimizado para ordenação dos k maiores elementos  
void RankingUsuarios::ordenar_maiores(int esq, int dir, int k) {
    int i, j;
    this->particionar(esq, dir, i, j);

    // Ordenando partição à esquerda normalmente
    if(j > esq) 
        this->ordenar_maiores(esq, j, k);
    
    // Ordenando partição à direta apenas enquanto incluir algum dos k maiores
    if(dir > i && k > i) 
        this->ordenar_maiores(i, dir, k); 
}

void RankingUsuarios::imprimir_melhores(int k, const Dicionario *dicionario) {
    if(k < this->num_itens) {
        this->ordenar_maiores(0, this->num_itens-1, k);
    } else {
        this->ordenar(0, this->num_itens-1);
        k = this->num_itens;
    } 
    for(int i = 0; i < k; i++)
        std::cout << " " << dicionario->get_usuario(this->pontuacoes[i].id);
    std::cout << std::endl;
}