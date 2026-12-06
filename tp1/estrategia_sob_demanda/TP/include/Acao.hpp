// Arquivo: Acao.hpp
// Conteudo: Definicao do TAD Acao

#ifndef ACAO_H
#define ACAO_H

#include "Registro.hpp"
#include <climits>

// Constante simbólica para representar entradas numéricas inválidas
#define INVALIDO INT_MIN

// Constantes simbólicas ("chaves") para representar numericamente as métricas conhecidas
#define RET 0
#define AVGRET 1
#define STAB 2
#define CONS 3

// Classe para representar as ações do Sistema
class Acao {
    private:
        static int num_acoes;
        static int janela_cotacoes; // Define quantas cotações serão consideradas para o cálculo das métricas
        int id;

        //========== ESTRÁTÉGIA SOB DEMANDA DE ORDENAÇÃO ==========//
        bool atualizada = false;
        //======================================================//

        // Registro dos valores das cotações da ação ao longo do tempo
        Registro<double> *cotacoes = nullptr;
        // Pontuações da ação em cada métrica (total de ações - posição no ranking)
        int pontuacoes_metricas[4] = { INVALIDO, INVALIDO, INVALIDO, INVALIDO }; 
        // Valores da ação em cada métrica
        double valores_metricas[4] = { INVALIDO, INVALIDO, INVALIDO, INVALIDO }; 

        // Descrição: calcula e armazena valor da ação na métrica RET
        void atualizar_RET();

        // Descrição: calcula e armazena valor da ação nas métricas AVGRET e CONS
        void atualizar_AVGRET_CONS();

        // Descrição: calcula e armazena valor da ação na métrica STAB
        void atualizar_STAB();

        // Descrição: calcula e retorna valor do retorno elementar i
        double retorno_elementar(int i);
    public:
        Acao();
        ~Acao();
        
        int get_id() const;
        double get_valor(int metrica) const;
        void set_valor(int metrica, double valor);
        int get_pontuacao(int metrica) const;
        void set_pontuacao(int metrica, int pontuacao);
        static int get_num_acoes();
        static void set_janela_cotacoes(unsigned int janela_cotacoes);

        // Descrição: atualiza valor da ação em cada métrica suportada pelo sistema
        // Parâmetros: booleanos indicando se o sistema suporta ou não as métricas RET, AVGRET, STAB e CONS respectivamente
        void atualizar_valores_metricas(bool suporta_RET, bool suporta_AVGRET, bool suporta_STAB, bool suporta_CONS);

        // Descrição: registra nova cotação da ação
        // Parâmetro: preço atual da ação   
        void adicionar_cotacao(const double &preco);

        // Descrição: informa se a ação já foi avaliada (teve seu valor calculado alguma vez) na métrica recebida
        // Parâmetro: chave da métrica (de 0 a 3)
        bool foi_avaliada(int metrica) const;

        // Descrição: informa se a ação já foi cotada pelo menos "janela_cotacoes" vezes
        bool atingiu_janela_cotacoes() const;

        // Descrição: informa se a ação está atualizada, ou seja, seus valores nas métricas armazenados estão atualizados
        bool is_atualizada() const;
};

#endif