// Arquivo: Lista.hpp
// Conteudo: Definicao do TAD Lista

#ifndef LISTA_H
#define LISTA_H

#define ITEM_NULO -1999

template <typename TipoItem> class Lista;

// Descrição: classe auxiliar para compor uma lista escadeada
template <typename TipoItem>
class NoLista {
    private:
        TipoItem item = ITEM_NULO;
        NoLista* prox = nullptr;
    public:
        NoLista(TipoItem item);
        const NoLista* get_prox() const;
        TipoItem get_item() const;

    friend class Lista<TipoItem>;
};

// Descrição: lista encadeada ordenada genérica de itens DISTINTOS
template <typename TipoItem>
class Lista {
    private:
        int tamanho = 0;
        NoLista<TipoItem> *inicio = nullptr;
    public:
        Lista();
        ~Lista();
        int get_tamanho() const;
        const NoLista<TipoItem>* get_inicio() const;

        // Descrição: insere item mantendo ordenação crescente da lista (para itens distintos)
        void inserir(TipoItem item);

        void remover(TipoItem item);
        bool existe_item(TipoItem item) const;
        bool is_vazia() const;
};

template class NoLista<int>;
template class Lista<int>;

#endif