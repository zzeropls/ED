#include "ArvoreBusca.hpp"
#include <cassert>
#include <cmath>

template <typename Chave>
No<Chave>::No() {
}

template <typename Chave>
No<Chave>::~No() {
}

template <typename Chave>
ArvoreBusca<Chave>::ArvoreBusca(int capacidade_listas_ids) {
    this->capacidade_listas_ids = capacidade_listas_ids;
}

template <typename Chave> 
void ArvoreBusca<Chave>::limpar_rec(No<Chave> *raiz) {
    if(!raiz) // Se a arvore esta vazia
        return;
    
    limpar_rec(raiz->esq); // Limpa a subárvore da esquerda
    limpar_rec(raiz->dir); // Limpa a da direita
    delete raiz->ids;
    delete raiz;
}

template <typename Chave>
ArvoreBusca<Chave>::~ArvoreBusca() {
    this->limpar_rec(this->raiz);
}

template <typename Chave> 
int ArvoreBusca<Chave>::balanceamento(No<Chave> *no) const {
    if(!no) // Se o nó for vazio
        return 0;
    
    // Altura de nullptr será 0
    int dir_altura = (no->dir) ? no->dir->altura : 0;
    int esq_altura = (no->esq) ? no->esq->altura : 0;

    // Retornando fator de balanceamento
    return dir_altura - esq_altura;
}

// Calculo eficiênte de altura em tempo constante
template <typename Chave> 
void ArvoreBusca<Chave>::atualizar_altura(No<Chave> *no) {
    // Altura de nullptr será 0
    int esq_altura = (no->esq) ? no->esq->altura : 0;
    int dir_altura = (no->dir) ? no->dir->altura : 0;

    // Considerando a altura dos nós isolados como 1
    no->altura = 1 + std::max(esq_altura, dir_altura);
}

// Inverte a posição do nó recebido com a do seu pai (nó vai para cima e para a direita)
template <typename Chave> 
No<Chave>* ArvoreBusca<Chave>::rotacionar_dir(No<Chave>* no) {
    No<Chave>* antigo_pai = no->pai; // Salvando pai atual num ponteiro auxiliar
    assert(antigo_pai);
    no->pai = no->pai->pai; // Novo pai será o antigo avô

    if(no->pai) { // Se o novo pai não for nulo 
        // Atualizando filho do novo pai
        if(no->chave < no->pai->chave)// Se estamos à esquerda do novo pai
            no->pai->esq = no; // Atualizando filho esquerdo 
        else 
            no->pai->dir = no; // Atualizando filho direito
    }
    
    antigo_pai->esq = no->dir; // Novo filho à esquerda do antigo pai será antigo filho à direita do nó rotacionado
    if(antigo_pai->esq) 
        antigo_pai->esq->pai = antigo_pai; // Atualizando informação do pai no antigo filho direito
    
    no->dir = antigo_pai; // Novo filho direito será o antigo pai
    antigo_pai->pai = no; // Novo pai do novo filho é o nó recebido
    
    this->atualizar_altura(antigo_pai);
    this->atualizar_altura(no);

    return no;
}

// Inverte a posição do nó recebido com a do seu pai (nó vai para cima e para a esquerda)
template <typename Chave> 
No<Chave>* ArvoreBusca<Chave>::rotacionar_esq(No<Chave>* no) {
    No<Chave>* antigo_pai = no->pai; // Salvando pai atual num ponteiro auxiliar
    assert(antigo_pai);
    no->pai = no->pai->pai; // Novo pai será o antigo avô

    if(no->pai) { // Se o novo pai não for nulo 
        // Atualizando filho do novo pai
        if(no->chave < no->pai->chave)// Se estamos à esquerda do novo pai
            no->pai->esq = no; // Atualizando filho esquerdo 
        else 
            no->pai->dir = no; // Atualizando filho direito
    }

    antigo_pai->dir = no->esq; // Novo filho à dir do antigo pai será antigo filho à esquerda do nó rotacionado
    if(antigo_pai->dir)
        antigo_pai->dir->pai = antigo_pai; // Atualizando informação do pai no antigo filho esquerdo
    
    no->esq = antigo_pai; // Novo filho esquerdo será o antigo pai
    antigo_pai->pai = no; // Novo pai do novo filho é o nó recebido 
    
    this->atualizar_altura(antigo_pai);
    this->atualizar_altura(no);

    return no;
}

template <typename Chave> 
No<Chave>* ArvoreBusca<Chave>::caso_DD(No<Chave>* no) {
    return this->rotacionar_esq(no->dir); // Invertendo nó atual com seu filho direito
}

template <typename Chave> 
No<Chave>* ArvoreBusca<Chave>::caso_DE(No<Chave>* no) {
    this->rotacionar_dir(no->dir->esq); // Invertendo filho direito com seu filho esquerdo
    return this->rotacionar_esq(no->dir); // Invertendo nó atual com seu filho direito (antigo filho esquerdo do antigo filho direito)
}

template <typename Chave> 
No<Chave>* ArvoreBusca<Chave>::caso_EE(No<Chave>* no) {
    return this->rotacionar_dir(no->esq); // Invertendo o nó atual com seu filho esquerdo
}

template <typename Chave> 
No<Chave>* ArvoreBusca<Chave>::caso_ED(No<Chave>* no) {
    this->rotacionar_esq(no->esq->dir); // Invertendo filho esquerdo com seu filho direito
    return this->rotacionar_dir(no->esq); // Invertendo nó atual com seu filho esquerdo (antigo filho direito do antigo filho esquerdo)
}

template <typename Chave>
void ArvoreBusca<Chave>::inserir(Chave chave, int id) {
    this->raiz = this->inserir_rec(this->raiz, nullptr, chave, id);
}

template <typename Chave>
No<Chave>* ArvoreBusca<Chave>::inserir_rec(No<Chave> *no, No<Chave> *pai, const Chave &chave, const int &id) {
    if(!no) { // Caso o nó seja nullptr
        no = new No<Chave>; // Inicializando novo nó
        no->chave = chave;
        no->ids = new ListaArranjo<int>(this->capacidade_listas_ids);
        no->ids->inserir(id);
        no->pai = pai; // Setando pai
        this->num_chaves++; // Incrementando número de chaves
        return no;
    } else if(no->chave < chave) { // Caso a chave seja maior que a do nó atual
        no->dir = this->inserir_rec(no->dir, no, chave, id); // Insere à direita

        if(this->balanceamento(no) == 2) // Garantindo balanceamento da árvore
            no = (no->dir->chave < chave) ? this->caso_DD(no) : this->caso_DE(no);
    }
    else if(chave < no->chave) { // Caso a chave seja menor que a do nó atual 
        no->esq = this->inserir_rec(no->esq, no, chave, id); // Insere à esquerda

        if(this->balanceamento(no) == -2) // Garantindo balanceamento da árvore
            no = (chave < no->esq->chave) ? this->caso_EE(no) : this->caso_ED(no);
    } else { // Se o chave já está na árvore Busca 
        assert(no->ids && "ERRO EM ARVORE BUSCA: Lista de ids nao foi alocada!.");
        no->ids->inserir(id);
    }

    this->atualizar_altura(no);

    return no;
}

template <typename Chave>
ListaArranjo<int>* ArvoreBusca<Chave>::buscar(Chave chave) const {
    auto no = this->buscar_rec(this->raiz, chave);
    if(no) 
        return no->ids;
    
    return nullptr;
}

template <typename Chave>
No<Chave>* ArvoreBusca<Chave>::buscar_rec(No<Chave> *no, const Chave &chave) const {
    if(no) { // Busca considerando chaves únicas!
        if(no->chave < chave)
            return this->buscar_rec(no->dir, chave);
        else if(chave < no->chave)
            return this->buscar_rec(no->esq, chave);
    }
    return no;
}

template <typename Chave>
void ArvoreBusca<Chave>::buscar(Chave min, Chave max, ListaArranjo<const Lista<int>*>* listas) const {
    assert(listas->vazia() && "Erro em arvoreBusca: lista de listas de ids nao esta vazia.");
    if(min == max) {
        auto l = this->buscar_rec(this->raiz, min)->ids;
        if(l) // Evitando de inserir nullptr
            listas->inserir(l);
    }
    else if(min < max)
        this->buscar_rec(this->raiz, min, max, listas);
    else {
        std::cerr << "[ArvoreBusca] ALERTA: chave minima " << min << " > " << " chave maxima " << max << ".\n";
        throw std::invalid_argument("[ArvoreBusca] Valores minimos e maximos invalidos busca em ArvoreBusca.");
    }                
}

// Percorre in-ordem e insere as listas de ids com chaves na faixa [min, max] desejada
template <typename Chave>
void ArvoreBusca<Chave>::buscar_rec(No<Chave> *no, const Chave &min, const Chave &max, ListaArranjo<const Lista<int>*>* listas) const {
    if(!no)
        return;
    
    // Busca considerando chaves únicas!
    if(no->chave > min) // Podem haver valores válidos à esquerda
        this->buscar_rec(no->esq, min, max, listas);
    
    if(no->chave >= min && no->chave <= max) { // Nó está na faixa desejada
        assert(no->ids); // Evitando de inserir nullptr
        listas->inserir(no->ids); 
    }

    if(no->chave < max) // Podem haver valores válidos à direita
        this->buscar_rec(no->dir, min, max, listas);
}

template class ArvoreBusca<int>;
template class ArvoreBusca<float>;
template class ArvoreBusca<std::string>;
template class No<int>;
template class No<float>;
template class No<std::string>;