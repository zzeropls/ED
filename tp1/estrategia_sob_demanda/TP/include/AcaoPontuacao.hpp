// Arquivo: AcaoPontuacao.hpp
// Conteudo: Definicao do TAD AcaoPontuacao

#ifndef PONTUACAO_H
#define PONTUACAO_H

// Classe para representar um par de ação (pelo id) e sua pontuação / valor
class AcaoPontuacao {
    private:
        int id_acao;
        double pontuacao;
    public:
        AcaoPontuacao(int id_acao, double pontuacao);
        AcaoPontuacao();

        void set_pontuacao(double pontuacao);
        double get_pontuacao() const;
        int get_id_acao() const;

        // Descrição: compara ações com base na pontuação em dada métrica, tendo o id em ordem crescente como critério de desempate
        bool operator < (const AcaoPontuacao &p) const;
};
#endif