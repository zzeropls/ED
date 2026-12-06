#include "Acao.hpp"
#include <cmath>
#include <cassert>
#include <iostream>

int Acao::num_acoes = 0;

int Acao::get_num_acoes() { return Acao::num_acoes; }

int Acao::janela_cotacoes = 0;

void Acao::set_janela_cotacoes(unsigned int janela_cotacoes) { 
    Acao::janela_cotacoes = janela_cotacoes; 
} 

Acao::Acao() { 
    this->id = Acao::num_acoes++; // Inicializando id da ação de forma correta
    this->cotacoes = new Registro<double>(Acao::janela_cotacoes); // Alocando novo Registro
}

Acao::~Acao() { 
    delete this->cotacoes;
}

int Acao::get_id() const { return this->id; }

double Acao::get_valor(int metrica) const { 
    return this->valores_metricas[metrica]; 
}

void Acao::set_valor(int metrica, double valor) { 
    this->valores_metricas[metrica] = valor; 
}

int Acao::get_pontuacao(int metrica) const { 
    return this->pontuacoes_metricas[metrica]; 
}

void Acao::set_pontuacao(int metrica, int pontuacao) { 
    this->pontuacoes_metricas[metrica] = pontuacao; 
}

//========== ESTRÁTÉGIA SOB DEMANDA DE ORDENAÇÃO ==========//

void Acao::adicionar_cotacao(const double &preco) {
    this->cotacoes->inserir(preco); // Registrando nova cotação
    this->atualizada = false;
}

bool Acao::is_atualizada() const {
    return this->atualizada;
}

//======================================================//

// Indica se a ação já foi avaliada nas métricas do sistema (ou seja, sua pontuação foi registrada)
bool Acao::foi_avaliada(int metrica) const {
    return this->pontuacoes_metricas[metrica] != INVALIDO;
}

// Indica se a ação possui janela_cotacoes registros de cotação
bool Acao::atingiu_janela_cotacoes() const {
    return this->cotacoes->get_num_itens() == Acao::janela_cotacoes;
}

void Acao::atualizar_RET() {
    this->valores_metricas[RET] = (this->cotacoes->mais_recente() / this->cotacoes->get_item(0)) - 1.0;
}

// Obtendo retorno elementar com base na lógica de acesso da estrutura Registro
double Acao::retorno_elementar(int i) {
    return (this->cotacoes->get_item(i) / this->cotacoes->get_item(i-1)) - 1.0;
} 

// Calculando AVGRET e CONS simultaneamente
void Acao::atualizar_AVGRET_CONS() {
    double soma_retornos = 0, soma_funcao_indicadora = 0, r;
    double w = this->cotacoes->get_num_itens();
    for(int i = 1; i < w; i++) {
        r = retorno_elementar(i);
        soma_retornos += r;
        soma_funcao_indicadora += (r > 0.0) ? 1.0 : 0.0;
    }
    this->valores_metricas[AVGRET] = soma_retornos / (w - 1.0);
    this->valores_metricas[CONS] = soma_funcao_indicadora / (w - 1.0);
}

void Acao::atualizar_STAB() {
    double soma = 0, vol, w = this->cotacoes->get_num_itens();
    for(int i = 1; i < w; i++) 
        soma += pow((retorno_elementar(i) - this->valores_metricas[AVGRET]), 2);
    
    soma /= w - 1.0;
    vol = sqrt(soma);
    this->valores_metricas[STAB] = 1.0 / (1.0 + vol);
}

void Acao::atualizar_valores_metricas(bool suporta_RET, bool suporta_AVGRET, bool suporta_STAB, bool suporta_CONS) {
    // Atualizando valor de RET caso ela seja suportada pelo sistema
    if(suporta_RET) this->atualizar_RET();

    // Atualizando valor de AVGRET caso ela seja suportada pelo sistema
    // Atualizando valor de CONS caso ela seja suportada pelo sistema
    // OBS 1: também atualizamos mesmo que não seja suportada, desde que STAB seja, pois STAB utiliza AVGRET em seu cálculo
    // OBS 2: atualizamos AVGRET e CONS juntos pois podem ser calculados no mesmo looping
    if(suporta_STAB || suporta_AVGRET || suporta_CONS) this->atualizar_AVGRET_CONS();

    // Atualizando valor de STAB caso ela seja suportada pelo sistema 
    if(suporta_STAB) this->atualizar_STAB();

    //========== ESTRÁTÉGIA SOB DEMANDA DE ORDENAÇÃO ==========//

    this->atualizada = true;
    
    //======================================================//
}