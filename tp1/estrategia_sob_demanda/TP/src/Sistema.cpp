#include "Sistema.hpp"
#include <iostream>
#include <cassert>

int Sistema::get_chave_metrica(std::string nome_metrica) const {
    if(nome_metrica == "RET")
        return RET;
    if(nome_metrica == "AVGRET")
        return AVGRET;
    if(nome_metrica == "STAB")
        return STAB;
    if(nome_metrica == "CONS")
        return CONS;
    
    return INVALIDO;
}

Sistema::Sistema() {
    std::string entrada;
    // Aguarda o comando correto para inicialização do sistema
    do std::cin >> entrada; while (entrada != "M");

    unsigned int w;
    std::cin >>  w;
    Acao::set_janela_cotacoes(w);

    // Inicializando rankings das métricas indicadas
    // Entradas não especificadas ou em ordem inesperada não produzirão efeito
    // Entradas de métricas repetidas não produzirão efeito
    int chave;
    while(std::cin >> entrada) {
        if(entrada == "A") // Parada ao reconhecer a linha de inicialização de uma ação
            break;

        chave = this->get_chave_metrica(entrada);
        if(chave != INVALIDO) 
            this->metricas[chave] = new Ranking(chave); // Inicializando metrica especificada
    }

    int n = 1, id;
    // Obtendo numero de acoes
    while(std::cin >> id >> entrada) {
        if(id != n-1) 
            std::cerr << "Id recebido " << id << " possui valor inesperado. Inicializando acao com id correto: " << n-1 << "." << std::endl;

        if(entrada == "A") n++; // Contando acoes
        else if(entrada == "U") break; // Procurando comando de inicialização de clientes

        /* 
        OBS: o valor do id lido é ignorado pois os id's serão inicializados 
        corretamente automaticamente pelo construtor de Acao 
        */
    }  
    this->acoes = new Acao[n];

    n = 0;
    // Obtendo numero de clientes
    do { 
        std::cin >> id >> entrada;
        if(id != n) // Se o id não segue as especificações
            std::cerr << "Id recebido " << id << " possui valor inesperado. Inicializando acao com id correto: " << n << "." << std::endl;

        n++; // Contando clientes
        /* 
        OBS: o valor do id lido é ignorado pois os id's serão inicializados 
        corretamente automaticamente pelo construtor de Cliente 
        */
    } while(entrada == "U");
    this->clientes = new Cliente[n];

    // Processando ultima entrada lida
    this->processar_entrada(entrada[0]); 
}

Sistema::~Sistema() {
    delete[] this->acoes;
    delete[] this->clientes;
    for(int i = 0; i < 4; i++)
        if(metricas[i]) delete metricas[i];
}

void Sistema::validar_id_acao(const int &id_acao) {
    if(id_acao >= Acao::get_num_acoes() || id_acao < 0)
        throw std::out_of_range("Identificador de acao " + std::to_string(id_acao) + " invalido.");
}

void Sistema::validar_id_cliente(const int &id_cliente) {
    if(id_cliente >= Cliente::get_num_clientes() || id_cliente < 0)
        throw std::out_of_range("Identificador de cliente " + std::to_string(id_cliente) + " invalido.");
}

void Sistema::processar_entrada(char entrada) { 
    try {
        switch (entrada)
        {
        case 'P': // Operação detectada: adicionar cotação a uma ação
            this->processar_cotacao();
            break;
        case 'B': // Operação detectada: realizar compra
            this->processar_compra();
            break;
        case 'V': // Operação detectada: realizar venda
            this->processar_venda();
            break;
        case 'Q': // Operação detectada: realizar consulta
            this->processar_consulta();
            break;
        default:
            break;
        }
    } catch(std::out_of_range &e) {
        std::cerr << "Erro em Sistema::processar_entrada(" << entrada << "). " << std::endl;
        std::cerr << "\tProblema detectado nas entradas: " << e.what() << std::endl;
        std::cerr << "\tComando \"" << entrada << "\" ignorado." << std::endl;
    } catch(std::logic_error &e) {
        std::cerr << "Erro em Sistema::processar_entrada(" << entrada << "). " << std::endl;
        std::cerr << "\tProblema detectado no sistema: " << e.what() << std::endl;
        std::cerr << "\tComando \"" << entrada << "\" ignorado." << std::endl;
    } catch(std::exception &e) {
        std::cerr << "Erro em Sistema::processar_entrada(" << entrada << "). " << std::endl;
        std::cerr << "\tProblema detectado: " << e.what() << std::endl;
        std::cerr << "\tComando \"" << entrada << "\" ignorado." << std::endl;
    }
}

void Sistema::processar_compra() {
    int id_cliente, id_acao;
    std::cin >> id_cliente >> id_acao;
    this->validar_id_cliente(id_cliente);
    this->validar_id_acao(id_acao);

    this->clientes[id_cliente].comprar(&this->acoes[id_acao]);
}

void Sistema::processar_venda() {
    int id_cliente, id_acao;
    std::cin >> id_cliente >> id_acao;
    this->validar_id_cliente(id_cliente);
    this->validar_id_acao(id_acao);

    this->clientes[id_cliente].vender(&this->acoes[id_acao]);
}

void Sistema::processar_cotacao() {
    int id_acao;
    double preco;

    std::cin >> id_acao >> preco;
    this->validar_id_acao(id_acao);

    this->acoes[id_acao].adicionar_cotacao(preco);

    //========== ESTRÁTÉGIA SOB DEMANDA DE ORDENAÇÃO ==========//

    this->atualizado = false; // Registrando sistema desatualizado

    //======================================================//
}

void Sistema::atualizar_pontuacoes_acoes() {
    for(int metrica = 0; metrica < 4; metrica++) 
        if(this->metricas[metrica]) 
            this->metricas[metrica]->atualizar_pontuacoes(this->acoes); // Salvando pontuações na métrica do ranking em cada ação internamente
}

void Sistema::atualizar_acao_sistema(int id_acao) {
    double valores_antigos[4], valor_novo;
    // Armazenando valores antigos da ação em cada métrica
    for(int metrica = 0; metrica < 4; metrica++)
        valores_antigos[metrica] = this->acoes[id_acao].get_valor(metrica);

    // Atualizando valores das ações em cada métrica suportada pelo sistema (e armazenando internamente na Acao)
    this->acoes[id_acao].atualizar_valores_metricas(this->metricas[RET], 
                                                    this->metricas[AVGRET],
                                                    this->metricas[STAB],
                                                    this->metricas[CONS]); 
    
    // Reinserindo ação no ranking
    for(int metrica = 0; metrica < 4; metrica++) { // Para cada métrica no sistema
        if(this->metricas[metrica]) { // Se a métrica for suportada pelo sistema
            if(this->acoes[id_acao].foi_avaliada(metrica)) { // Caso ela já esteja avaliada naquela métrica (ou seja, está inclusa no ranking)
                assert(valores_antigos[metrica] != INVALIDO); 
                // Removendo informação desatualizada do ranking
                this->metricas[metrica]->remover(AcaoPontuacao(id_acao, valores_antigos[metrica])); 
            }
            valor_novo = this->acoes[id_acao].get_valor(metrica); // Obtendo valor atual
            assert(valor_novo != INVALIDO);
            this->metricas[metrica]->inserir(AcaoPontuacao(id_acao, valor_novo)); // Atualizando ranking
        }
    }
}

//========== ESTRÁTÉGIA SOB DEMANDA DE ORDENAÇÃO ==========//

void Sistema::atualizar_sistema() {
    if (this->atualizado) return; // Retornando caso nenhuma cotação tenha sido feita desde a última consulta (ou do início do programa)

    for(int id_acao = 0; id_acao < Acao::get_num_acoes(); id_acao++) // Para cada ação
        if(!this->acoes[id_acao].is_atualizada()) // Caso esteja desatualizada (nova cotação feita desde o último cálculo do valor das métricas)
            this->atualizar_acao_sistema(id_acao); // Atualiza ação nos rankings globais e registra novo valor da ação em cada métrica
    
    this->atualizar_pontuacoes_acoes(); // Armazenando (nas ações) a pontuação de cada ação em cada métrica 
    this->atualizado = true; // Registrando sistema atualizado
}

//======================================================//

void Sistema::processar_consulta() {
    int id_consulta, id_cliente, janela_exibicao, num_metricas;
    std::cin >> id_consulta >> id_cliente >> janela_exibicao >> num_metricas;
    this->validar_id_cliente(id_cliente);

    if(num_metricas > 4 || num_metricas < 0)
        throw std::out_of_range("Numero de metricas " + std::to_string(num_metricas) + " informado invalido.");

    //========== ESTRÁTÉGIA SOB DEMANDA DE ORDENAÇÃO ==========//
    
    this->atualizar_sistema(); // Atualizando sistema a cada consulta
    
    //======================================================//

    int *metricas_locais = new int[num_metricas]; // Vetor para armazenas as métricas usadas (codificadas em inteiros)
    double *pesos = new double[num_metricas]; // Pesos associados às métricas locais
    std::string nome_metrica;
    int chave_metrica;
    try {
        for(int i = 0; i < num_metricas; i++) {
            std::cin >> nome_metrica;
            chave_metrica = this->get_chave_metrica(nome_metrica);

            if(chave_metrica == INVALIDO)
                throw std::out_of_range("Metrica informada " + nome_metrica + " desconhecida pelo sistema.");
            else if(!this->metricas[chave_metrica]) // Caso a métrica não tenha sido informada na inicialização de Sistema
                throw std::out_of_range("Metrica informada " + nome_metrica + " nao suportada pelo sistema.");
            else if(this->metricas[chave_metrica]->get_num_itens() == 0)
                throw std::logic_error("Nenhuma acao do sistema foi cotada na metrica " + nome_metrica + ".");

            metricas_locais[i] = chave_metrica; // Adicionando metrica ao vetor de metricas locais a serem usadas na consulta
            std::cin >> pesos[i]; // Adicionando peso associado
        }

        this->clientes[id_cliente].get_carteira()->consulta(id_consulta, janela_exibicao, num_metricas, metricas_locais, pesos);
    
    // Garantindo que não ocorrerá vazamento de memória em caso de exceção
    } catch(std::out_of_range &e) {
        delete[] metricas_locais;
        delete[] pesos;
        throw e;
    } catch(std::logic_error &e) {
        delete[] metricas_locais;
        delete[] pesos;
        throw e;
    } catch(std::exception &e) {
        delete[] metricas_locais;
        delete[] pesos;
        throw e;
    }
    
    delete[] metricas_locais;
    delete[] pesos;
}