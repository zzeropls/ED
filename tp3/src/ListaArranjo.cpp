#include "ListaArranjo.hpp"
#include <iostream>
#include <cassert>

template <typename Item>
ListaArranjo<Item>::ListaArranjo(int capacidade) : Lista<Item>(capacidade) {
}

template <typename Item>
ListaArranjo<Item>::~ListaArranjo() {
// Memória é liberada no destrutor de Lista<Item> !!
}

// Algoritmo de união por intercalação múltipla, coonsiderando que as listas são ordenadas
template <typename Item>
Lista<Item>* ListaArranjo<Item>::uniao_multipla(const Lista<const Lista<Item>*> *listas) {
    int num_listas = listas->get_num_itens();
    if(num_listas < 2) 
        throw std::logic_error("União múltipla somente deve ser usada para duas ou mais listas.");

    // Criando listas auxiliares para achar os limites entre as intercalações
    ListaArranjo<int> *tamanhos_ler = new ListaArranjo<int>(num_listas);
    ListaArranjo<int> *tamanhos_escrever = new ListaArranjo<int>(num_listas);

    int soma = 0;
    for(int i = 0; i < num_listas; i++) {
        if(!listas->get_item(i)) {
            delete tamanhos_escrever;
            delete tamanhos_ler;
            throw std::logic_error("Erro! Lista recebida na uniao multipla nao foi alocada.");
        }
        int tam = listas->get_item(i)->get_num_itens();
        soma += tam;
        tamanhos_ler->inserir(tam);
    }

    if(soma == 0) { // Todas as listas são vazias 
        delete tamanhos_ler;
        delete tamanhos_escrever;
        return nullptr;
    }
        
    // Criando lista auxiliar para armazenar as intercalações "par a par" das listas
    // Tamanho do resultado será, no pior caso, a soma dos tamanhos das listas (caso as listas sejam disjuntas)
    // (OBS: no caso das listas de ids, ocorre exatamente esse cenário de disjunção
    ListaArranjo<Item> *intercalacao_ler = new ListaArranjo<Item>(soma);
    ListaArranjo<Item> *intercalacao_escrever = new ListaArranjo<Item>(soma);

    for(int i = 0; i < num_listas; i++) { // Copiando todas as listas na lista intercalacao_ler
        int tam = listas->get_item(i)->get_num_itens();
        for(int j = 0; j < tam; j++) 
            intercalacao_ler->inserir(listas->get_item(i)->get_item(j));
    }
    int num_listas_restantes = num_listas;
    while(1) {
        int esq = 0;
        int num_unioes = 0;
        assert(num_listas_restantes == tamanhos_ler->get_num_itens());
        for(int k = 0; k < num_listas_restantes - 1; k += 2) { 
            // Selecionando extremos das listas par a par
            int meio = esq + tamanhos_ler->get_item(k);
            int dir = meio + tamanhos_ler->get_item(k+1);

            // Intercalação comum como a mergesort
            int num_elementos_uniao = 0;
            int i = esq, j = meio;
            while(i < meio && j < dir) { 
                if(intercalacao_ler->get_item(i) < intercalacao_ler->get_item(j)) 
                {
                    intercalacao_escrever->inserir(intercalacao_ler->get_item(i));
                    i++;
                    num_elementos_uniao++;
                } 
                else if(intercalacao_ler->get_item(j) < intercalacao_ler->get_item(i)) 
                {
                    intercalacao_escrever->inserir(intercalacao_ler->get_item(j));
                    j++;
                    num_elementos_uniao++;
                }
                else // OBS: Esse caso não deve ocorrer nos ids, mas mantive inserção do elemento igual por completude
                {
                    std::cerr << "ALERTA: elemento " << intercalacao_ler->get_item(i) << " repetido na uniao das listas\n";
                    intercalacao_escrever->inserir(intercalacao_ler->get_item(i));
                    i++;
                    j++;
                    num_elementos_uniao++;
                }
            }
            while(i < meio) {
                intercalacao_escrever->inserir(intercalacao_ler->get_item(i));
                i++;
                num_elementos_uniao++;
            }
            while(j < dir) {
                intercalacao_escrever->inserir(intercalacao_ler->get_item(j));
                j++;
                num_elementos_uniao++;
            }   
            tamanhos_escrever->inserir(num_elementos_uniao);
            esq = dir;
            num_unioes++;
        }
        if(num_listas_restantes%2==1) { // Se sobrou uma lista sem ser unida
            int tam_ultima = tamanhos_ler->get_item(num_listas_restantes-1);
            tamanhos_escrever->inserir(tam_ultima);
            for(int i = 0; i < tam_ultima; i++) // Copiando ultima lista
                intercalacao_escrever->inserir(intercalacao_ler->get_item(esq+i));
        }

        num_listas_restantes -= num_unioes;
        // Alternando listas de escrita e leitura
        if(num_listas_restantes > 1) {
            auto aux1 = intercalacao_ler;
            intercalacao_ler = intercalacao_escrever; 
            intercalacao_escrever = aux1;
            intercalacao_escrever->limpar();

            auto aux2 = tamanhos_ler;
            tamanhos_ler = tamanhos_escrever;
            tamanhos_escrever = aux2;
            tamanhos_escrever->limpar();
        }
        // OBS: O throw no início dessa função garante que o valor inicial
        // de num_listas_restantes é sempre > 2, então a condição (num_listas_restantes == 1)
        // vai sempre ser atendida em alguma iteração
        else {
            break;
        }
    }
    delete intercalacao_ler;
    delete tamanhos_ler;
    delete tamanhos_escrever;
    return intercalacao_escrever;
}

template <typename Item>
void ListaArranjo<Item>::inserir(Item item) {
    if(this->v.get_capacidade() == this->num_itens)
        this->v.aumentar_capacidade();
    
    this->v[this->num_itens++] = item;
}

template class ListaArranjo<int>;
template class ListaArranjo<const Lista<int>*>;