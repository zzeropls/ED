#include "ListaOrdenada.hpp"
#include "Registro.hpp"

template <typename Item>
ListaOrdenada<Item>::ListaOrdenada(int capacidade) : Lista<Item>(capacidade) {
    // // std::cout << "[DEBUG] ListaOrdenada com capacidade" << capacidade << "criada\n";
}

template <typename Item>
ListaOrdenada<Item>::~ListaOrdenada() {

    // // std::cout << "[DEBUG] ListaOrdenada deletada -----\n";
    //this->imprimir();
}

template <typename Item>
void ListaOrdenada<Item>::inserir(Item item) {
    // // std::cout << "[DEBUG] ListaOrdenada inserindo item " << item << "\n";
    if(this->v.get_capacidade() == this->num_itens)
        this->v.aumentar_capacidade();
    // // std::cout << "[DEBUG] ListaOrdenada antes:\n ";
    // this->imprimir();
    int i = this->num_itens;
    while(i > 0 && item < this->v[i-1]) {
        this->v[i] = this->v[i-1];
        i--;
    }
    this->v[i] = item;
    this->num_itens++;
    // // std::cout << "[DEBUG] ListaOrdenada depois:\n ";
    // this->imprimir();
}

template <>
void ListaOrdenada<const Lista<int>*>::inserir(const Lista<int>* L) {
    if(this->v.get_capacidade() == this->num_itens)
        this->v.aumentar_capacidade();
    
    // // std::cout << "[DEBUG] ListaOrdenada de listas: => inserindo ordenado ";
    int i = this->num_itens;
    while(i > 0 && L->get_num_itens() < this->v[i-1]->get_num_itens()) {
        this->v[i] = this->v[i-1];
        i--;
    }
    this->v[i] = L;
    this->num_itens++;
}

template <typename Item>
int ListaOrdenada<Item>::localizar_item(const Item &item) const {
    int esq = 0;
    int dir = this->num_itens - 1;
    while(esq <= dir) {
        int i = esq + (dir - esq) / 2;
        if(item < this->v[i]) 
            dir = i - 1;
        else if (this->v[i] < item)
            esq = i + 1;
        else
            return i;
    }
    return NAO_ENCONTRADO;
}

template <>
int ListaOrdenada<const Lista<int>*>::localizar_item(const Lista<int>* const &L) const {
    int esq = 0;
    int dir = this->num_itens - 1;
    while(esq <= dir) {
        int i = esq + (dir - esq) / 2;
        if(L->get_num_itens() < this->v[i]->get_num_itens()) 
            dir = i - 1;
        else if (this->v[i]->get_num_itens() < L->get_num_itens())
            esq = i + 1;
        else
            return i;
    }
    return NAO_ENCONTRADO;
}

template<>
void ListaOrdenada<Registro<int, int>>::inserir_ou_incrementar(int id, int qtd) {
    // std::cout << "[DEBUG] inserir ou incrementar id=" << id << " qtd=" << qtd;
    // std::cout << "[DEBUG] ListaOrdenada antess:\n ";
    //this->imprimir();

    int i = this->localizar_item(Registro<int, int>(id, qtd));
    if(i == NAO_ENCONTRADO)
        this->inserir(Registro<int, int>(id, qtd));
    else
        this->v[i].valor += qtd;

    // std::cout << "[DEBUG] ListaOrdenada depois:\n ";
    //this->imprimir();
}

template <typename Item>
bool ListaOrdenada<Item>::existe_item(Item item) const {
    return this->localizar_item(item) != NAO_ENCONTRADO;
}

template class ListaOrdenada<int>;
template class ListaOrdenada<Registro<int, int>>;
template class ListaOrdenada<Lista<int> const*>;