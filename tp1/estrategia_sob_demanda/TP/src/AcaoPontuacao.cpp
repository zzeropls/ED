#include "AcaoPontuacao.hpp"

AcaoPontuacao::AcaoPontuacao(int id_acao, double pontuacao) {
    this->id_acao = id_acao;
    this->pontuacao = pontuacao;
} 

AcaoPontuacao::AcaoPontuacao() {} 

void AcaoPontuacao::set_pontuacao(double pontuacao) { this->pontuacao = pontuacao; }

int AcaoPontuacao::get_id_acao() const { return this->id_acao; }

double AcaoPontuacao::get_pontuacao() const { return this->pontuacao; }

// Definindo forma de comparar dois pares de ação e pontuação conforme descrito nos requisitos
bool AcaoPontuacao::operator < (const AcaoPontuacao &p) const {
    if(this->pontuacao < p.get_pontuacao()) // Se o valor da ação naquela métrica é menor
        return true; // Então a ação é menor que a outra
    if(this->pontuacao == p.get_pontuacao()) // Se os valores são iguais
        return this->id_acao > p.get_id_acao(); // Desempate via precedência de id
    
    return false;
}