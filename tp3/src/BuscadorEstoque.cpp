#include "BuscadorEstoque.hpp"
#include <stdexcept>
#include <iostream>
#include <cassert>
#include <cmath>

// Informa se o nó é menor que o it
// bool comparar(NoEstoque *no, int id, int qtd) {
//     return (no->qtd < qtd) || ((no->qtd == qtd) && (no->id_produto < id));
// }

NoEstoque::NoEstoque(int id, int qtd) { 
    this->par.id_produto = id;
    this->par.qtd = qtd;   
}

ParIdQtd::ParIdQtd(int id, int qtd) { 
    this->id_produto = id;
    this->qtd = qtd;   
}

ParIdQtd::ParIdQtd() {
}

// Permite diferenciar nós de mesma chave (ou seja, qtd)
bool ParIdQtd::operator<(const ParIdQtd& p) const { 
    return (this->qtd < p.qtd) || ((this->qtd == p.qtd) && (this->id_produto < p.id_produto));
}
 
BuscadorEstoque::BuscadorEstoque() {

}
 
void BuscadorEstoque::limpar_rec(NoEstoque *raiz) {
    if(!raiz) // Se a arvore esta vazia
        return;
    
    limpar_rec(raiz->esq); // Limpa a subárvore da esquerda
    limpar_rec(raiz->dir); // Limpa a da direita
    delete raiz;
}
 
BuscadorEstoque::~BuscadorEstoque() {
    this->limpar_rec(this->raiz);
}
 
int BuscadorEstoque::balanceamento(NoEstoque *no) const {
    if(!no) // Se o nó for vazio
        return 0;
    
    // Altura de nullptr será 0
    int dir_altura = (no->dir) ? no->dir->altura : 0;
    int esq_altura = (no->esq) ? no->esq->altura : 0;

    // Retornando fator de balanceamento
    return dir_altura - esq_altura;
}

// Calculo eficiênte de altura em tempo constante 
void BuscadorEstoque::atualizar_altura(NoEstoque *no) {
    // Altura de nullptr será 0
    int esq_altura = (no->esq) ? no->esq->altura : 0;
    int dir_altura = (no->dir) ? no->dir->altura : 0;

    // Considerando a altura dos nós isolados como 1
    no->altura = 1 + std::max(esq_altura, dir_altura);
}

// Inverte a posição do nó recebido com a do seu pai (nó vai para cima e para a direita) 
NoEstoque* BuscadorEstoque::rotacionar_dir(NoEstoque* no) {
    NoEstoque* antigo_pai = no->pai; // Salvando pai atual num ponteiro auxiliar
    assert(antigo_pai);
    no->pai = no->pai->pai; // Novo pai será o antigo avô

    if(no->pai) { // Se o novo pai não for nulo 
        // Atualizando filho do novo pai
        if(no->par < no->pai->par)// Se estamos à esquerda do novo pai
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
NoEstoque* BuscadorEstoque::rotacionar_esq(NoEstoque* no) {
    NoEstoque* antigo_pai = no->pai; // Salvando pai atual num ponteiro auxiliar
    assert(antigo_pai);
    no->pai = no->pai->pai; // Novo pai será o antigo avô

    if(no->pai) { // Se o novo pai não for nulo 
        // Atualizando filho do novo pai
        if(no->par < no->pai->par)// Se estamos à esquerda do novo pai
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
 
NoEstoque* BuscadorEstoque::caso_DD(NoEstoque* no) {
    return this->rotacionar_esq(no->dir); // Invertendo nó atual com seu filho direito
}
 
NoEstoque* BuscadorEstoque::caso_DE(NoEstoque* no) {
    this->rotacionar_dir(no->dir->esq); // Invertendo filho direito com seu filho esquerdo
    return this->rotacionar_esq(no->dir); // Invertendo nó atual com seu filho direito (antigo filho esquerdo do antigo filho direito)
}
 
NoEstoque* BuscadorEstoque::caso_EE(NoEstoque* no) {
    return this->rotacionar_dir(no->esq); // Invertendo o nó atual com seu filho esquerdo
}
 
NoEstoque* BuscadorEstoque::caso_ED(NoEstoque* no) {
    this->rotacionar_esq(no->esq->dir); // Invertendo filho esquerdo com seu filho direito
    return this->rotacionar_dir(no->esq); // Invertendo nó atual com seu filho esquerdo (antigo filho direito do antigo filho esquerdo)
}
 
NoEstoque* BuscadorEstoque::inserir_rec(NoEstoque *filho, NoEstoque *pai, const ParIdQtd &par) {
    if(!filho) { // Caso o nó seja nullptr
        filho = new NoEstoque(par.id_produto, par.qtd); // Inicializando novo nó
        filho->pai = pai; // Setando pai
        this->num_itens++; // Incrementando número de itens
        return filho;
    } else if(filho->par < par) { // Caso o par seja maior que o do nó atual
        filho->dir = this->inserir_rec(filho->dir, filho, par); // Insere à direita

        if(this->balanceamento(filho) == 2) // Garantindo balanceamento da árvore
            filho = (filho->dir->par < par) ? this->caso_DD(filho) : this->caso_DE(filho);
    }
    else if(par < filho->par) { // Caso o par seja menor que o do nó atual 
        filho->esq = this->inserir_rec(filho->esq, filho, par); // Insere à esquerda

        if(this->balanceamento(filho) == -2) // Garantindo balanceamento da árvore
            filho = (par < filho->esq->par) ? this->caso_EE(filho) : this->caso_ED(filho);
    } else { // Se o par já está na árvore AVL 
        std::cerr << "ALERTA: tentativa de inserir par (id_produto= " << par.id_produto << ", qtd=" << par.qtd << ") ja incluso na arvore AVL." << std::endl;
        throw std::logic_error("Insercao invalida em BuscadorEstoque.");
    }

    this->atualizar_altura(filho);

    return filho;
}
 
void BuscadorEstoque::inserir(int id_produto, int qtd) {
    this->raiz = this->inserir_rec(this->raiz, nullptr, ParIdQtd(id_produto, qtd));
}
 
void BuscadorEstoque::remover(int id_produto, int qtd) {
    this->raiz = this->remover_rec(this->raiz, ParIdQtd(id_produto, qtd));
}

// OBS: deleção de itens não inclusos não produz efeito!  
NoEstoque* BuscadorEstoque::remover_rec(NoEstoque *no, const ParIdQtd &par) {
    if(!no) { // Caso o par não esteja na árvore
        std::cerr << "ALERTA: tentativa de remover par (id_produto= " << par.id_produto << ", qtd=" << par.qtd << ") nao incluso na arvore AVL." << std::endl;
        throw std::logic_error("Remocao invalida em BuscadorEstoque.");
        return no; // Retornando o no atual (nada será modificado na árvore)
    }

    // Tentando encontrar nó com o par a ser removido
    if(no->par < par) { // Caso o par seja maior que o do nó atual

        no->dir = this->remover_rec(no->dir, par); // Remove à direita
        this->atualizar_altura(no);
        
        if(this->balanceamento(no) == -2) // Garantindo balanceamento da árvore
            no = (this->balanceamento(no->esq) <= 0) ? this->caso_EE(no) : this->caso_ED(no);
    }
    else if(par < no->par) { // Caso o par seja menor que o do nó atual 

        no->esq = this->remover_rec(no->esq, par); // Remove à esquerda
        this->atualizar_altura(no);
        
        if(this->balanceamento(no) == 2) // Garantindo balanceamento da árvore
            no = (this->balanceamento(no->dir) >=  0) ? this->caso_DD(no) : this->caso_DE(no);
    } else { // Caso o nó com o par tenha sido encontrado

        // CASO 1 - Nó não tem filhos
        if(!no->dir && !no->esq) {
            delete no;
            no = nullptr;
            this->num_itens--;
        
        // CASO 2 - Nó tem APENAS o filho esquerdo
        } else if(!no->dir && no->esq) { 
            no->esq->pai = no->pai;
            NoEstoque *remover = no;
            no = no->esq; // Substituindo nó pelo seu filho
            delete remover;
            this->num_itens--;

        // CASO 3 - Nó tem APENAS o filho direito
        } else if(no->dir && !no->esq) {
            no->dir->pai = no->pai; // Substituindo pai do filho direito
            NoEstoque *remover = no;
            no = no->dir; // Substituindo nó pelo seu filho
            delete remover;
            this->num_itens--;

        // CASO 4 - Nó tem 2 filhos :'(
        } else {
            NoEstoque *sucessor = no->dir;
            // Encontrando nó com o par sucessor ao par removido
            while(sucessor->esq) sucessor = sucessor->esq;

            no->par = sucessor->par; // Substituindo par atual pelo seu sucessor
            no->dir = this->remover_rec(no->dir, no->par); // Removendo par duplicado
            this->atualizar_altura(no);

            if(this->balanceamento(no) == -2) // Garantindo balanceamento da árvore
                no = (this->balanceamento(no->esq) <= 0) ? this->caso_EE(no) : this->caso_ED(no);
        }
    }
    return no;
}
 
int BuscadorEstoque::get_num_itens() const { 
    return this->num_itens; 
}

void BuscadorEstoque::buscar(int qtd_min, int qtd_max, ListaArranjo<int>* lista_ids) const {
    lista_ids->limpar();
    this->buscar_rec(this->raiz, qtd_min, qtd_max, lista_ids);              
}

// Percorre in-ordem e insere ids dos produtos com quantidades na faixa [min, max] desejada
// OBS: considera que podem haver quantidades repetidas
void BuscadorEstoque::buscar_rec(NoEstoque *no, const int &qtd_min, const int &qtd_max, ListaArranjo<int>* lista_ids) const {
    if(!no)
        return;
    
    if(no->par.qtd >= qtd_min) 
        this->buscar_rec(no->esq, qtd_min, qtd_max, lista_ids); // Percorre os nós à esquerda da árvore até achar o primeiro nó menor que o min
    
    if(no->par.qtd >= qtd_min && no->par.qtd <= qtd_max)
        lista_ids->inserir(no->par.id_produto); // Insere ids dos produtos que estão na faixa
    
    if(no->par.qtd <= qtd_max)
        this->buscar_rec(no->dir, qtd_min, qtd_max, lista_ids); // Percorre os nós à direita da árvore até achar o primeiro nó maior que o max
}

// Processa reposição atualizando o nó prévio do produto na árvore com sua nova quantidade
void BuscadorEstoque::repor(int id_produto, int qtd_atual, int qtd_reposicao) {
    try {
        this->remover(id_produto, qtd_atual);
        this->inserir(id_produto, qtd_reposicao + qtd_atual);
    } catch(std::logic_error &e) {
        std::cerr << "Registro de reposicao de estoque (id_produto= " << id_produto << ", qtd_atual=" << qtd_atual << ", " << "qtd_reposicao=" << qtd_reposicao << ") falhou em BuscadorEstoque." << std::endl;
        throw e;
    }
}

// Processa venda atualizando o nó prévio do produto na árvore com sua nova quantidade
void BuscadorEstoque::vender(int id_produto, int qtd_atual, int qtd_venda) {
    try {
    this->remover(id_produto, qtd_atual);
    this->inserir(id_produto, qtd_atual - qtd_venda);
    } catch(std::logic_error &e) {
        std::cerr << "Registro de venda (id_produto= " << id_produto << ", qtd_atual=" << qtd_atual << ", " << "qtd_venda=" << qtd_venda << ") falhou em BuscadorEstoque." << std::endl;
        throw e;
    }
}

// void BuscadorEstoque::imprimir_rec(NoEstoque *no, int &i) const {
//     if(!no)
//         return;
    
//     this->imprimir_rec(no->esq, i);

//     std::cout << "par " << ++i << " - produto " << no->par.id_produto << "  - quantidade " << no->par.qtd ;
//     std::cout << "\n";

//     this->imprimir_rec(no->dir, i);
// }

// void BuscadorEstoque::imprimir() const {
//     int i = 0;
//     std::cout << "\nimprimindo arvore de busca de estoque \n";
//     this->imprimir_rec(this->raiz, i);
//     std::cout << "\n";
// }