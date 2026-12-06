#include "Carteira.hpp"
#include <cassert>

Carteira::Carteira() {}

Carteira::~Carteira() {}

// Percorre a carteira recursivamente, calculando e inserindo a pontuação de cada ação no ranking_local
void Carteira::adiciona_pontuacao_rec(No<Acao*> *no, Ranking *ranking_local, const int &num_metricas, int metricas[], double pesos[]) const {
    if(!no) return;

    this->adiciona_pontuacao_rec(no->esq, ranking_local, num_metricas, metricas, pesos);

    if(no->item->atingiu_janela_cotacoes()) { // Caso a ação tenha sido cotada o número mínimo de vezes (e, portanto, tenha sido avaliada nos rankings globais)
        double pontuacao = 0, aux;
        for(int i = 0; i < num_metricas; i++) {
            aux = no->item->get_pontuacao(metricas[i]);
            assert(aux != INVALIDO);
            pontuacao += aux * pesos[i];
        }
        ranking_local->inserir(AcaoPontuacao(no->item->get_id(), pontuacao)); // Criando pontuação com o id local
    } else { // Caso contrário, ação será desconsiderada na consulta
        std::cerr << "Pontuacao da acao de id " << no->item->get_id() << " nao pode ser obtida pois ela nao atingiu o minimo de cotacoes necessarias." << std::endl;
        std::cerr << "Desconsiderando acao " << no->item->get_id() << " na ordenacao local." << std::endl;
    }

    this->adiciona_pontuacao_rec(no->dir, ranking_local, num_metricas, metricas, pesos);
}

void Carteira::consulta(int id_consulta, int janela_exibicao, int num_metricas, int metricas[], double pesos[]) const {
    Ranking *ranking_local = new Ranking(LOCAL); // Alocando ranking para ordenação local induzida pela consulta
    this->adiciona_pontuacao_rec(this->raiz, ranking_local, num_metricas, metricas, pesos); // Preenchendo ranking com as pontuações
    ranking_local->imprimir_resultados(id_consulta, janela_exibicao); // Imprimindo resultados da ordenação
    delete ranking_local; 
}