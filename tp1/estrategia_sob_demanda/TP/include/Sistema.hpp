// Arquivo: Sistema.hpp
// Conteudo: Definicao do TAD Sistema

#ifndef SISTEMA_H
#define SISTEMA_H

#include "Acao.hpp"
#include "Cliente.hpp"
#include "Ranking.hpp"

// Classe para gerenciar o sistema de análise dinâmica das carteiras de ações
class Sistema {
    private:
        //========== ESTRÁTÉGIA SOB DEMANDA DE ORDENAÇÃO ==========//
        bool atualizado = true; 
        //======================================================//
        Acao *acoes = nullptr;
        Cliente *clientes = nullptr;

        // Vetor de ranking's de ações (seus id's e valores) em cada métrica
        Ranking *metricas[4] = { nullptr, nullptr, nullptr, nullptr };

        // Descrição: mapeia o nome da métrica para a sua chave (constante numérica) correspondente
        // Parâmetro: nome da métrica
        int get_chave_metrica(std::string nome_metrica) const;

        // Descrição: executa ações relacionadas a uma nova compra
        void processar_compra();

        // Descrição: executa ações relacionadas a uma nova venda
        void processar_venda();

        // Descrição: executa ações relacionadas a uma nova consulta
        void processar_consulta();

        // Descrição: executa ações relacionadas a uma nova cotação
        void processar_cotacao();

        // Descrição: verifica se o id de Acao recebido é válido, lançando exceções se necessário
        void validar_id_acao(const int &id_acao);

        // Descrição: verifica se o id de Cliente recebido é válido, lançando exceções se necessário
        void validar_id_cliente(const int &id_cliente);

        // Descrição: atualiza a pontuação de todas as ações no sistema para cada métrica suportada
        void atualizar_pontuacoes_acoes();

        // Descrição: recalcula valor da ação em cada métrica suportada pelo sistema e atualiza ordenação dos rankings
        // Parâmetro: id da ação a ser atualizada
        void atualizar_acao_sistema(int id_acao);

        //========== ESTRÁTÉGIA SOB DEMANDA DE ORDENAÇÃO ==========//

        // Descrição: atualiza ordenação das ações nas métricas globais e registra pontuações
        void atualizar_sistema();

        //======================================================//
    public:
        Sistema();
        ~Sistema();
        int reconstrucoes = 0;

        // Descrição: processa as entradas recebidas pelo usuário na formatação especificada
        void processar_entrada(char entrada);
};

#endif