// Arquivo: Vetor.hpp
// Conteudo: Definicao do TAD Vetor

#ifndef VETOR_H
#define VETOR_H

template <typename Item>
class Vetor {
    private:
        int capacidade = 0;
        Item *v;
    public:
        Vetor();
        ~Vetor();
        Vetor(int capacidade);
        int get_capacidade() const;
        bool nulo() const;
        void aumentar_capacidade();
        void alocar(int capacidade);
        void liberar();
        Item* get();
        const Item* get() const;
        Item& get(int i);
        Item& operator[] (int i);
        const Item& operator[] (int i) const;
};

#endif