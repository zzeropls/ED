#include "ArvoreAVL.hpp"
#include <stdexcept>
#include <iostream>
#include <cassert>

template <typename Item>
No<Item>::No(Item item) { this->item = item; }

template <typename Item> 
ArvoreAVL<Item>::ArvoreAVL() {}

template <typename Item> 
void ArvoreAVL<Item>::limpar_rec(No<Item> *raiz) {
    if(!raiz) // Se a arvore esta vazia
        return;
    
    limpar_rec(raiz->esq); // Limpa a subárvore da esquerda
    limpar_rec(raiz->dir); // Limpa a da direita
    delete raiz;
}

template <typename Item> 
ArvoreAVL<Item>::~ArvoreAVL() {
    this->limpar_rec(this->raiz);
}

template <typename Item> 
int ArvoreAVL<Item>::balanceamento(No<Item> *no) const {
    if(!no) // Se o nó for vazio
        return 0;
    
    // Altura de nullptr será 0
    int dir_altura = (no->dir) ? no->dir->altura : 0;
    int esq_altura = (no->esq) ? no->esq->altura : 0;

    // Retornando fator de balanceamento
    return dir_altura - esq_altura;
}

// Função auxiliar para obter maior entre a e b
int max(int a, int b) {
    if(a > b) return a;
    return b;
}

// Calculo eficiênte de altura em tempo constante
template <typename Item> 
void ArvoreAVL<Item>::atualizar_altura(No<Item> *no) {
    // Altura de nullptr será 0
    int esq_altura = (no->esq) ? no->esq->altura : 0;
    int dir_altura = (no->dir) ? no->dir->altura : 0;

    // Considerando a altura dos nós isolados como 1
    no->altura = 1 + max(esq_altura, dir_altura);
}

// Inverte a posição do nó recebido com a do seu pai (nó vai para cima e para a direita)
template <typename Item> 
No<Item>* ArvoreAVL<Item>::rotacionar_dir(No<Item>* no) {
    No<Item>* antigo_pai = no->pai; // Salvando pai atual num ponteiro auxiliar
    assert(antigo_pai);
    no->pai = no->pai->pai; // Novo pai será o antigo avô

    if(no->pai) { // Se o novo pai não for nulo 
        // Atualizando filho do novo pai
        if(no->item < no->pai->item)// Se estamos à esquerda do novo pai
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
template <typename Item> 
No<Item>* ArvoreAVL<Item>::rotacionar_esq(No<Item>* no) {
    No<Item>* antigo_pai = no->pai; // Salvando pai atual num ponteiro auxiliar
    assert(antigo_pai);
    no->pai = no->pai->pai; // Novo pai será o antigo avô

    if(no->pai) { // Se o novo pai não for nulo 
        // Atualizando filho do novo pai
        if(no->item < no->pai->item)// Se estamos à esquerda do novo pai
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

template <typename Item> 
No<Item>* ArvoreAVL<Item>::caso_DD(No<Item>* no) {
    return this->rotacionar_esq(no->dir); // Invertendo nó atual com seu filho direito
}

template <typename Item> 
No<Item>* ArvoreAVL<Item>::caso_DE(No<Item>* no) {
    this->rotacionar_dir(no->dir->esq); // Invertendo filho direito com seu filho esquerdo
    return this->rotacionar_esq(no->dir); // Invertendo nó atual com seu filho direito (antigo filho esquerdo do antigo filho direito)
}

template <typename Item> 
No<Item>* ArvoreAVL<Item>::caso_EE(No<Item>* no) {
    return this->rotacionar_dir(no->esq); // Invertendo o nó atual com seu filho esquerdo
}

template <typename Item> 
No<Item>* ArvoreAVL<Item>::caso_ED(No<Item>* no) {
    this->rotacionar_esq(no->esq->dir); // Invertendo filho esquerdo com seu filho direito
    return this->rotacionar_dir(no->esq); // Invertendo nó atual com seu filho esquerdo (antigo filho direito do antigo filho esquerdo)
}

template <typename Item> 
No<Item>* ArvoreAVL<Item>::inserir_rec(No<Item> *filho, No<Item> *pai, const Item &item) {
    if(!filho) { // Caso o nó seja nullptr
        filho = new No<Item>(item); // Inicializando novo nó
        filho->pai = pai; // Setando pai
        this->num_itens++; // Incrementando número de itens
        return filho;
    } else if(filho->item < item) { // Caso o item seja maior que o do nó atual
        filho->dir = this->inserir_rec(filho->dir, filho, item); // Insere à direita

        if(this->balanceamento(filho) == 2) // Garantindo balanceamento da árvore
            filho = (filho->dir->item < item) ? this->caso_DD(filho) : this->caso_DE(filho);
    }
    else if(item < filho->item) { // Caso o item seja menor que o do nó atual 
        filho->esq = this->inserir_rec(filho->esq, filho, item); // Insere à esquerda

        if(this->balanceamento(filho) == -2) // Garantindo balanceamento da árvore
            filho = (item < filho->esq->item) ? this->caso_EE(filho) : this->caso_ED(filho);
    } else { // Se o item já está na árvore AVL 
        std::cerr << "ALERTA: tentativa de inserir item ja incluso na arvore AVL." << std::endl;
    }
    // OBS: inserção de itens iguais já inclusos não produz efeito! 

    this->atualizar_altura(filho);

    return filho;
}

template <typename Item> 
void ArvoreAVL<Item>::inserir(Item item) {
    this->raiz = this->inserir_rec(this->raiz, nullptr, item);
}

template <typename Item> 
void ArvoreAVL<Item>::remover(Item item) {
    this->raiz = this->remover_rec(this->raiz, item);
}

// OBS: deleção de itens não inclusos não produz efeito! 
template <typename Item> 
No<Item>* ArvoreAVL<Item>::remover_rec(No<Item> *no, const Item &item) {
    if(!no) { // Caso o item não esteja na árvore
        std::cerr << "ALERTA: tentativa de remover item nao incluso na arvore AVL." << std::endl;
        return no; // Retornando o no atual (nada será modificado na árvore)
    }

    // Tentando encontrar nó com o item a ser removido
    if(no->item < item) { // Caso o item seja maior que o do nó atual

        no->dir = this->remover_rec(no->dir, item); // Remove à direita
        this->atualizar_altura(no);
        
        if(this->balanceamento(no) == -2) // Garantindo balanceamento da árvore
            no = (this->balanceamento(no->esq) <= 0) ? this->caso_EE(no) : this->caso_ED(no);
    }
    else if(item < no->item) { // Caso o item seja menor que o do nó atual 

        no->esq = this->remover_rec(no->esq, item); // Remove à esquerda
        this->atualizar_altura(no);
        
        if(this->balanceamento(no) == 2) // Garantindo balanceamento da árvore
            no = (this->balanceamento(no->dir) >=  0) ? this->caso_DD(no) : this->caso_DE(no);
    } else { // Caso o nó com o item tenha sido encontrado

        // CASO 1 - Nó não tem filhos
        if(!no->dir && !no->esq) {
            delete no;
            no = nullptr;
            this->num_itens--;
        
        // CASO 2 - Nó tem APENAS o filho esquerdo
        } else if(!no->dir && no->esq) { 
            no->esq->pai = no->pai;
            No<Item> *remover = no;
            no = no->esq; // Substituindo nó pelo seu filho
            delete remover;
            this->num_itens--;

        // CASO 3 - Nó tem APENAS o filho direito
        } else if(no->dir && !no->esq) {
            no->dir->pai = no->pai; // Substituindo pai do filho direito
            No<Item> *remover = no;
            no = no->dir; // Substituindo nó pelo seu filho
            delete remover;
            this->num_itens--;

        // CASO 4 - Nó tem 2 filhos :'(
        } else {
            No<Item> *sucessor = no->dir;
            // Encontrando nó com o item sucessor ao item removido
            while(sucessor->esq) sucessor = sucessor->esq;

            no->item = sucessor->item; // Substituindo item atual pelo seu sucessor
            no->dir = this->remover_rec(no->dir, no->item); // Removendo item duplicado
            this->atualizar_altura(no);

            if(this->balanceamento(no) == -2) // Garantindo balanceamento da árvore
                no = (this->balanceamento(no->esq) <= 0) ? this->caso_EE(no) : this->caso_ED(no);
        }
    }
    return no;
}

template <typename Item> 
int ArvoreAVL<Item>::get_num_itens() const { return this->num_itens; }