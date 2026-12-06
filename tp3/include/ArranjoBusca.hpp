// Arquivo: ArranjoBusca.hpp
// Conteudo: Definicao do TAD ArranjoBusca

#ifndef LISTA_BUSCA_H
#define LISTA_BUSCA_H

#include "IndiceInvertido.hpp"
#include "Registro.hpp"
#include "ValoresNulos.hpp"

template <typename Chave, typename Valor> class Registro;

// Classe para busca binária em ListaOrdenada
template <typename Chave>
class ArranjoBusca : public IndiceInvertido<Chave> {
    private:
        int capacidade;
        Vetor<Registro<Chave, ListaArranjo<int>*>> v;
        int localizar_chave(const Chave &chave) const;
        void posicionar(Chave chave, int id);   
    public:
        ArranjoBusca(int capacidade_arranjo_busca, int capacidade_listas_ids);
        ~ArranjoBusca();
        // Descrição: insere item mantendo ordenação crescente da lista (para itens distintos)
        //Valor& buscar_ref(Chave chave) override;
        void inserir(Chave chave, int id) override;
        ListaArranjo<int>* buscar(Chave chave) const override;
        void buscar(Chave min, Chave max, ListaArranjo<const Lista<int>*>* listas) const override;
        //bool existe_chave(Chave chave) const override;
};


#endif