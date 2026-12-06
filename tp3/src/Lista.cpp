#include "Lista.hpp"
#include "Registro.hpp"
#include "ListaArranjo.hpp"

template <typename Item> class ListaArranjo;

// OBS: Considera lista de listas ordenada por tamanho das listas
// OBS2: Considera que as listas em si também tem itens ordenados
template <typename Item>
Lista<Item>* Lista<Item>::intersecao_multipla(const Lista<const Lista<Item>*> *listas) {
    int num_listas = listas->get_num_itens();

    if(num_listas < 2) 
        throw std::logic_error("Interseção múltipla somente deve ser usada para duas ou mais listas.");

    if(listas->get_item(0)->vazia()) // Menor lista não contém itens
        return new Lista<Item>(1); // Retorna lista fazia

    // Criando lista auxiliar para armazenar a interseção
    // Lista resultante será no máximo do tamanho da menor lista
    Lista<Item> *aux1 = new Lista<Item>(listas->get_item(0)->num_itens);
    Lista<Item>::intersecao(listas->get_item(0), listas->get_item(1), aux1);

    if(num_listas == 2 || aux1->vazia()) { // Caso não seja mais necessário fazer outras intersecoes
        return aux1;
    } else { 
        // Processando interseções múltiplas
        // Criando lista auxiliar para registrar as próximas interseções
        Lista<Item> *aux2 = new Lista<Item>(aux1->num_itens);

        // Ralizando interseções consecutivas
        for(int i = 2; i < num_listas; i++) {
            // Intercalando resultados entre as listas
            if(i%2==0)
                Lista<Item>::intersecao(aux1, listas->get_item(i), aux2);
            else
                Lista<Item>::intersecao(aux2, listas->get_item(i), aux1);
        }
        if(num_listas%2==1) {
            delete aux1;
            return aux2;
        }
        delete aux2;
        return aux1;
    }
}

// Interseção presumindo listas L1 e L2 ordenadas!!
template <typename Item>
void Lista<Item>::intersecao(const Lista<Item> *L1, const Lista<Item> *L2, Lista<Item> *resultado) {
    if(L1 && L2 && resultado) {
        int i = 0, j = 0, k = 0;
        while(i < L1->num_itens && j < L2->num_itens) {
            if(L1->v[i] < L2->v[j])
                i++;
            else if(L2->v[j] < L1->v[i])
                j++;
            else {
                resultado->v[k] = L1->v[i];
                k++;
                i++; 
                j++;
            }
        }
        resultado->num_itens = k;
    } else {
        throw std::invalid_argument("Listas de entrada para intersecao nao foram alocadas.");
    }
}

template <typename Item>
Lista<Item>::Lista(int capacidade) {
    this->v.alocar(capacidade);
}

template <typename Item>
Lista<Item>::~Lista() {
    this->v.liberar();
}

template <typename Item>
int Lista<Item>::get_num_itens() const {
    return this->num_itens;
}

template <typename Item>
void Lista<Item>::limpar() {
    this->num_itens = 0;
}

template <typename Item>
bool Lista<Item>::vazia() const {
    return this->num_itens == 0;
}

template <typename Item>
Item Lista<Item>::get_item(int posicao) const {
    return this->v[posicao];
}

template <typename Item>
const Item* Lista<Item>::get() const {
    return this->v.get();
}

template <typename Item>
void Lista<Item>::imprimir(std::string tipo_item) const {
    if(this->vazia())
        return;

    int i;
    for(i = 0; i < this->num_itens - 1; i++) 
        std::cout << tipo_item << "_" << i+1 << " " << this->v[i] << " ";
    std::cout << tipo_item << "_" << i+1 << " " << this->v[i];
}

template class Lista<int>;
template class Lista<Registro<int, int>>;
template class Lista<const Lista<int>*>;
template class Lista<Lista<Lista<int> const*> const*>;