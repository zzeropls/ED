// Arquivo: Fila.hpp
// Conteudo: Definicao dos TAD's Fila e NoFila

#ifndef FILA_H
#define FILA_H

template <typename TipoItem> class Fila;

// Descrição: Classe auxiliar para compor uma Fila 
template <typename TipoItem>
class NoFila {
    private:
        TipoItem item;
        NoFila* prox = nullptr;
    public:
        NoFila(TipoItem item);
    friend class Fila<TipoItem>;
};

// Descrição: Fila via lista encadeada 
template <typename TipoItem>
class Fila {
    private:
        NoFila<TipoItem> *inicio = nullptr;
        NoFila<TipoItem> *final = nullptr; 
    public:
        Fila();
        ~Fila();

        // Descrição: insere novo item no final da fila
        void inserir(TipoItem item);

        // Descrição: remove e retorna o primeiro da fila 
        TipoItem remover();

        bool nao_esta_vazia() const;
};

template class NoFila<int>;
template class Fila<int>;

#endif