#ifndef REGISTRO_H
#define REGISTRO_H

#include <string>
#include "ArranjoBusca.hpp"
#include "ListaOrdenada.hpp"

template <typename Chave> class ArranjoBusca;
template <typename Chave, typename Valor> class Registro;
template <typename Item> class ListaOrdenada;

template <typename Chave, typename Valor> std::ostream& operator<< (std::ostream& os, const Registro<Chave, Valor> &r);

template <typename Chave, typename Valor>
class Registro {
    private:
        Chave chave;
        Valor valor;
    public:
        Registro();
        // Registro(Chave chave);
        Registro(Chave chave, Valor valor);
        static Valor valor_nulo();
        Chave get_chave() const;
        Valor get_valor() const;
        void set_valor(Valor valor);
        //void incrementar(Valor valor);
        void imprimir() const;
        bool operator< (const Registro &r) const;

        friend std::ostream& operator<< <Chave, Valor> (std::ostream& os, const Registro<Chave, Valor> &r);
        friend class ArranjoBusca<Chave>;
        friend class ListaOrdenada<Registro<int, int>>;
};

#endif