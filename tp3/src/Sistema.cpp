#include "Sistema.hpp"
#include <sstream>
#include <fstream>
#include <cassert>
#include <iostream>
#include <cmath>

//std::chrono::nanoseconds Sistema::duracao_p() { return this->_duracao_p; }
//int Sistema::np() { return this->_np; }

bool Sistema::produto_valido(int id) const {
    return id >=0 && id < Produto::total_produtos(); 
}

bool Sistema::usuario_valido(int id) const {
    return id >=0 && id < Usuario::total_usuarios(); 
}

bool Sistema::reposicao_valida(int id) const {
    return id >=0 && id < Reposicao::total_reposicoes(); 
}

bool Sistema::compra_valida(int id) const {
    return id >=0 && id < Compra::total_compras(); 
}

Sistema::Sistema(std::string tipo_indices_invertidos) {
    Produto::set_capacidade_historico_compras(30);
    Produto::set_capacidade_historico_reposicoes(15);
    Produto::set_capacidade_historico_compradores(20);

    Usuario::set_capacidade_historico_compras(20);
    Usuario::set_capacidade_historico_produtos(15);

    this->usuarios.alocar(100);
    this->compras.alocar(100);
    this->produtos.alocar(100);
    this->reposicoes.alocar(100);

    // Inicializando os indices invertidos conforme o modo de armazenamento a ser testado
    // Definindo as capacidades iniciais de cada um conforme as especificidades de cada atributo
    // (ou seja, o número esperado de colisões de atributos dos itens do sistema)
    if(tipo_indices_invertidos == "arvore") 
    {
        this->buscador_usuario_nome = new ArvoreBusca<std::string>(10);
        this->buscador_usuario_cidade = new ArvoreBusca<std::string>(30);
        this->buscador_usuario_estado = new ArvoreBusca<std::string>(50);
        this->buscador_usuario_nacionalidade = new ArvoreBusca<std::string>(80);
        this->buscador_usuario_idade = new ArvoreBusca<int>(10);
    
        this->buscador_produto_nome = new ArvoreBusca<std::string>(3);
        this->buscador_produto_categoria = new ArvoreBusca<std::string>(30);
        this->buscador_produto_marca = new ArvoreBusca<std::string>(10);
        this->buscador_produto_condicao = new ArvoreBusca<std::string>(30);
        this->buscador_produto_preco = new ArvoreBusca<float>(10);
    } 
    else if (tipo_indices_invertidos == "arranjo") 
    {
        this->buscador_usuario_nome = new ArranjoBusca<std::string>(100, 3);
        this->buscador_usuario_cidade = new ArranjoBusca<std::string>(50, 30);
        this->buscador_usuario_estado = new ArranjoBusca<std::string>(50, 50);
        this->buscador_usuario_nacionalidade = new ArranjoBusca<std::string>(50, 80);
        this->buscador_usuario_idade = new ArranjoBusca<int>(50, 10);

        this->buscador_produto_nome = new ArranjoBusca<std::string>(100, 3);
        this->buscador_produto_categoria = new ArranjoBusca<std::string>(50, 30);
        this->buscador_produto_marca = new ArranjoBusca<std::string>(50, 10);
        this->buscador_produto_condicao = new ArranjoBusca<std::string>(50, 30);
        this->buscador_produto_preco = new ArranjoBusca<float>(30, 10);
    } 
    else 
    {
        this->usuarios.liberar();
        this->compras.liberar();
        this->produtos.liberar();
        this->reposicoes.liberar();
        throw std::out_of_range("ERRO EM CONSTRUTOR DE SISTEMA!");
    }

    // Estrutura dinâmica, então não é necessário inserir a capacidade
    this->buscador_estoque = new BuscadorEstoque;
}

Sistema::~Sistema() {
    for(int i = 0; i < Usuario::total_usuarios(); i++)
        this->usuarios[i].liberar();

    for(int i = 0; i < Compra::total_compras(); i++)
        this->compras[i].liberar();

    for(int i = 0; i < Produto::total_produtos(); i++)
        this->produtos[i].liberar();

    for(int i = 0; i < Reposicao::total_reposicoes(); i++)
        this->reposicoes[i].liberar();

    this->usuarios.liberar();
    this->compras.liberar();
    this->produtos.liberar();
    this->reposicoes.liberar();

    delete this->buscador_usuario_nome;
    delete this->buscador_usuario_cidade;
    delete this->buscador_usuario_estado;
    delete this->buscador_usuario_nacionalidade;
    delete this->buscador_usuario_idade;
    delete this->buscador_produto_nome;
    delete this->buscador_produto_preco;
    delete this->buscador_produto_categoria;
    delete this->buscador_produto_marca;
    delete this->buscador_produto_condicao;
    delete this->buscador_estoque;
}

void Sistema::processar_entrada(char entrada) {
    try {
        switch (entrada) {
            case 'U':
                this->registrar_usuario();
                break;
            case 'P':
                this->registrar_produto();
                break;
            case 'R':
                this->registrar_reposicao();
                break;
            case 'C':
                this->registrar_compra();
                break;
            case 'L':
                this->consulta();
                break;
            default:
                throw std::out_of_range("Entrada desconhecida.");
        }
    } catch(std::out_of_range &e) {
        std::cerr << "ERRO AO PROCESSAR ENTRADA \'" << entrada << "\'." << std::endl;
        std::cerr << "Erro de cobertura de entrada: " << e.what() << "." << std::endl;
        std::cerr << "Comando ignorado...." << std::endl;
    } catch(std::invalid_argument &e) {
        std::cerr << "ERRO AO PROCESSAR ENTRADA \'" << entrada << "\'." << std::endl;
        std::cerr << "Erro de entrada invalida: " << e.what() << "." << std::endl;
        std::cerr << "Comando ignorado...." << std::endl;
    } catch(std::logic_error &e) {
        std::cerr << "ERRO AO PROCESSAR ENTRADA \'" << entrada << "\'." << std::endl;
        std::cerr << "Erro de logica: " << e.what() << "." << std::endl;
        std::cerr << "Comando ignorado...." << std::endl;
    }
}

void Sistema::registrar_usuario() {
    std::string nome, cidade, estado, nacionalidade;
    int idade;
    std::cin >> nome >> idade >> cidade >> estado >> nacionalidade;


    if(Usuario::total_usuarios() == this->usuarios.get_capacidade())
        this->usuarios.aumentar_capacidade();
    
    // Registrando informações no vetor de usuários
    int id = this->usuarios[Usuario::total_usuarios()].registrar(nome, idade, cidade, estado, nacionalidade);

    // Registrando informações nos índices invertidos
    this->buscador_usuario_nome->inserir(nome, id);
    this->buscador_usuario_idade->inserir(idade, id);
    this->buscador_usuario_cidade->inserir(cidade, id);
    this->buscador_usuario_estado->inserir(estado, id);
    this->buscador_usuario_nacionalidade->inserir(nacionalidade, id);

    std::cout << "U " << id;
}

void Sistema::registrar_produto() {
    std::string nome, categoria, marca, condicao;
    float preco;
    int qtd;
    std::cin >> nome >> preco >> qtd >> categoria >> marca >> condicao;


    if(Produto::total_produtos() == this->produtos.get_capacidade())
        this->produtos.aumentar_capacidade();
    
    // Registrando informações no vetor de produtos
    int id = this->produtos[Produto::total_produtos()].registrar(nome, preco, qtd, marca, categoria, condicao);

    // Registrando informações nos buscadores
    this->buscador_produto_nome->inserir(nome, id);
    this->buscador_produto_preco->inserir(preco, id);
    this->buscador_produto_marca->inserir(marca, id);
    this->buscador_produto_categoria->inserir(categoria, id);
    this->buscador_produto_condicao->inserir(condicao, id);
    this->buscador_estoque->inserir(id, qtd);

    std::cout << "P " << id;
}

void Sistema::registrar_reposicao() {
    std::string entrada;
    getline(std::cin, entrada);
    std::stringstream ss(entrada);

    int timestamp, id_produto, qtd;
    ss >> timestamp;

    // Criando lista auxiliar para processar e gerar ordenação por id dos produtos lidos
    int capacidade_lista = std::min(Produto::total_produtos(), 20);
    ListaOrdenada<Registro<int, int>> *lista_produtos = new ListaOrdenada<Registro<int, int>>(capacidade_lista);
    while(ss >> id_produto) {
        ss >> qtd;
        lista_produtos->inserir(Registro<int, int>(id_produto, qtd));
    }
    if(lista_produtos->vazia()) {
        delete lista_produtos;
        throw std::logic_error("Nenhum produto foi incluso na reposicao.");
    }
    
    if(Reposicao::total_reposicoes() == this->reposicoes.get_capacidade())
        this->reposicoes.aumentar_capacidade();
    
    // Registrando nova reposicao 
    int id_reposicao = this->reposicoes[Reposicao::total_reposicoes()].registrar(timestamp, lista_produtos);

    // Atualizando sistema
    for(int i = 0; i < lista_produtos->get_num_itens(); i++) {
        int id_produto = lista_produtos->get_item(i).get_chave();
        int qtd_reposicao = lista_produtos->get_item(i).get_valor();
        int qtd_atual = this->produtos[id_produto].get_qtd_disponivel();


        // Atualizando ordenação do estoque
        this->buscador_estoque->repor(id_produto, qtd_atual, qtd_reposicao);
        assert(this->buscador_estoque->get_num_itens() == Produto::total_produtos());
        // Atualizando historico de reposicoes dos produtos
        this->produtos[id_produto].repor(id_reposicao, qtd_reposicao);
    }

    delete lista_produtos;
    std::cout << "R " << id_reposicao;
}

void Sistema::registrar_compra() {
    std::string entrada;
    getline(std::cin, entrada);
    std::stringstream ss(entrada);

    int timestamp, id_usuario, id_produto, qtd_demandada;
    ss >> timestamp >> id_usuario;

    // Criando lista auxiliar para processar e gerar ordenação por id dos produtos lidos
    int capacidade_lista = std::min(Produto::total_produtos(), 20);
    ListaOrdenada<Registro<int, int>> *lista_produtos = new ListaOrdenada<Registro<int, int>>(capacidade_lista);
    while(ss >> id_produto) {
        ss >> qtd_demandada;
        // Verificando validade da compra para cada produto
        if(this->produtos[id_produto].tem_estoque(qtd_demandada)) {
            lista_produtos->inserir(Registro<int, int>(id_produto, qtd_demandada));
        } else {
            delete lista_produtos;
            std::cout << "C INV";
            return;
        }
    }
    if(lista_produtos->vazia()) {
        delete lista_produtos;
        throw std::logic_error("Nenhum produto foi incluso na compra.");
    }

    if(Compra::total_compras() == this->compras.get_capacidade())
        this->compras.aumentar_capacidade();
    
    // Registrando nova compra e atualizando historico de compras dos produtos
    int id_compra = this->compras[Compra::total_compras()].registrar(id_usuario, timestamp, lista_produtos);

    // Atualizando sistema
    for(int i = 0; i < lista_produtos->get_num_itens(); i++) {
        int id_produto = lista_produtos->get_item(i).get_chave();
        int qtd_venda = lista_produtos->get_item(i).get_valor();
        int qtd_atual = this->produtos[id_produto].get_qtd_disponivel();

        // Atualizando ordenação do estoque
        this->buscador_estoque->vender(id_produto, qtd_atual, qtd_venda);
        assert(this->buscador_estoque->get_num_itens() == Produto::total_produtos());
        // Atualizando historicos de vendas do produto
        this->produtos[id_produto].vender(id_compra, id_usuario, qtd_venda);
        this->usuarios[id_usuario].atualizar_historico_produtos(id_produto, qtd_venda);
    }

    this->usuarios[id_usuario].atualizar_historico_compras(id_compra);

    delete lista_produtos;
    std::cout << "C " << id_compra;
}

void Sistema::consulta() const {
    char entrada;
    std::cin >> entrada;
    switch (entrada) {
        case 'U': 
            this->consulta_usuario();
            break;
        case 'P': 
            this->consulta_produto();
            break;
        case 'R': 
            this->consulta_reposicao();
            break;
        case 'C': 
            this->consulta_compra();
            break;
        default:
            throw std::out_of_range("Tipo de consulta desconhecida: L" + entrada);
            break;
    }
}

// ================== CONSULTA DE USUARIO ==================== //

const Lista<int>* Sistema::filtrar_usuarios(std::string atributo, std::stringstream &ss, bool &alocou_lista) const {
    if(atributo == "nome") 
    {
        std::string nome;
        ss >> nome;
        return this->buscador_usuario_nome->buscar(nome);
    } 
    else if(atributo == "cidade") 
    {
        std::string cidade;
        ss >> cidade;
        return this->buscador_usuario_cidade->buscar(cidade);
    } 
    else if(atributo == "estado") 
    {
        std::string estado;
        ss >> estado;
        return this->buscador_usuario_estado->buscar(estado);
    } 
    else if(atributo == "nacionalidade") 
    {
        std::string nacionalidade;
        ss >> nacionalidade;
        return this->buscador_usuario_nacionalidade->buscar(nacionalidade);
    } 
    else if(atributo == "idade") 
    {
        int idade_min, idade_max;
        ss >> idade_min;
        std::streampos checkpoint_do_ss = ss.tellg();
        if(ss >> idade_max) {
            if(idade_min == idade_max)
                return this->buscador_usuario_idade->buscar(idade_min);
            
            // Criando lista para coletar as listas de indices 
            int cap_inicial = std::min(this->buscador_usuario_idade->get_num_chaves(), 20);
            ListaArranjo<const Lista<int>*>* listas_ids = new ListaArranjo<const Lista<int>*>(cap_inicial);

            // Coletando as listas de ids dos usuarios dentro da faixa de idade esperada
            this->buscador_usuario_idade->buscar(idade_min, idade_max, listas_ids); 
 
            if(listas_ids->get_num_itens() == 0) { // Nenhuma chave está na faixa desejada
                delete listas_ids;
                return nullptr;
            }
            if(listas_ids->get_num_itens() == 1) { // Se apenas uma chave está na faixa desejada
                auto l = listas_ids->get_item(0); // União é desnecessária
                delete listas_ids;
                return l;
            }

            // Realizando a união múltipla das listas
            const Lista<int> *uniao = ListaArranjo<int>::uniao_multipla(listas_ids);
            delete listas_ids;
            alocou_lista = true;
            return uniao;
        } else {
            ss.clear();
            ss.seekg(checkpoint_do_ss); // Restaurando fluxo da entrada de dados
            return this->buscador_usuario_idade->buscar(idade_min);
        }
    }
    else if (atributo == "id") 
    {
        int id;
        ss >> id;
        if(this->usuario_valido(id)) { // Verifica validade do id
            ListaArranjo<int> *lista_id = new ListaArranjo<int>(1);
            lista_id->inserir(id);
            alocou_lista = true;
            return lista_id;
        }
        return nullptr; // Retornando nulo já que a chave é inválida
    } 
    else 
    {
        std::cerr << "ALERTA: Atributo " << atributo << " desconhecido.\n";
        return nullptr;
    }
}

void Sistema::imprimir_consulta_usuario(const Lista<int> *resultado) const {
    if(resultado->vazia()) {
        std::cout << "LU VAZIO";
    } else {
        std::cout << "LU resultado_1 ";
        this->usuarios[resultado->get_item(0)].imprimir();
        for(int i = 1; i < resultado->get_num_itens(); i++) {
            std::cout << "\nLU resultado_" << i+1 << " ";
            this->usuarios[resultado->get_item(i)].imprimir();
        }
    }
}

void Sistema::consulta_usuario() const {
    std::string entrada;
    getline(std::cin, entrada);
    std::stringstream ss(entrada);
    
    if(Usuario::total_usuarios() == 0) {
        std::cout << "LU VAZIO";
        return;
    }

    // Lista para armazenar os conjuntos de usuarios que satisfazem cada filtro individualmente
    // OBS: Ordenação das listas será por tamanho, então poderemos otimizar a sequencia de interseções
    ListaOrdenada<const Lista<int>*> *listas_ids = new ListaOrdenada<const Lista<int>*>(6);
    // Lista auxiliar para registro de memória alocada
    ListaArranjo<const Lista<int>*> *listas_alocadas = new ListaArranjo<const Lista<int>*>(2);

    std::string atributo;
    while(ss >> atributo) {
        bool alocou_lista = false;
        const Lista<int> *ids = this->filtrar_usuarios(atributo, ss, alocou_lista);
        
        if(alocou_lista) 
            listas_alocadas->inserir(ids);

        if(!ids) { // Valor do atributo não foi encontrado em alguma estrutura de pesquisa
            std::cout << "LU VAZIO";
            for(int i = 0; i < listas_alocadas->get_num_itens(); i++) 
                delete listas_alocadas->get_item(i);
            delete listas_alocadas;
            delete listas_ids;
            return;
        }
        listas_ids->inserir(ids);
    }

    if(listas_ids->vazia()) { // Nenhum filtro foi selecionado na consulta
        std::cout << "LU VAZIO";
        delete listas_alocadas;
        delete listas_ids;
        return;
    }
    
    // Unindo filtros (através da interseção das listas)
    if(listas_ids->get_num_itens() == 1) { // Apenas um filtro selecionado
        this->imprimir_consulta_usuario(listas_ids->get_item(0)); // Insersecao é trivial
    } else {
        const Lista<int>* resultado = Lista<int>::intersecao_multipla(listas_ids);
        this->imprimir_consulta_usuario(resultado);
        delete resultado;
    }

    for(int i = 0; i < listas_alocadas->get_num_itens(); i++)
        delete listas_alocadas->get_item(i);

    delete listas_alocadas;
    delete listas_ids;
}

// ================== CONSULTA DE PRODUTO ==================== //

const Lista<int>* Sistema::filtrar_produtos(std::string atributo, std::stringstream &ss, bool &alocou_lista) const {
    if(atributo == "nome") 
    {
        std::string nome;
        ss >> nome;
        return this->buscador_produto_nome->buscar(nome);
    } 
    else if(atributo == "marca") 
    {
        std::string marca;
        ss >> marca;
        return this->buscador_produto_marca->buscar(marca);
    } 
    else if(atributo == "categoria") 
    {
        std::string categoria;
        ss >> categoria;
        return this->buscador_produto_categoria->buscar(categoria);
    } 
    else if(atributo == "condicao") 
    {
        std::string condicao;
        ss >> condicao;
        return this->buscador_produto_condicao->buscar(condicao);
    } 
    else if(atributo == "preco") 
    {
        float preco_min, preco_max;
        ss >> preco_min;
        // Salvando último ponto do fluxo de dados para manter a sequencialidade do processo de leitura
        std::streampos checkpoint_do_ss = ss.tellg(); 
        if(ss >> preco_max) {
            if(preco_min == preco_max)
                return this->buscador_produto_preco->buscar(preco_min);

            // Criando lista para coletar as listas de indices 
            // Capacidade escolhida para otimização de uso de memória
            int cap_inicial = std::min(this->buscador_produto_preco->get_num_chaves(), 20);
            ListaArranjo<const Lista<int>*>* listas_ids = new ListaArranjo<const Lista<int>*>(cap_inicial);

            // Coletando as listas de ids dos usuarios dentro da faixa de preço esperada
            this->buscador_produto_preco->buscar(preco_min, preco_max, listas_ids); 
            
            if(listas_ids->get_num_itens() == 0) { // Nenhuma chave está na faixa desejada
                delete listas_ids;
                return nullptr;
            }
            if(listas_ids->get_num_itens() == 1) { // Se apenas uma chave está na faixa desejada
                auto l = listas_ids->get_item(0); // União é desnecessária
                delete listas_ids;
                return l;
            }

            // Realizando a união múltipla das listas
            Lista<int> *uniao = ListaArranjo<int>::uniao_multipla(listas_ids);
            delete listas_ids;
            alocou_lista = true;
            return uniao;
        } else {
            ss.clear();
            ss.seekg(checkpoint_do_ss); // Restaurando fluxo da entrada de dados
            return this->buscador_produto_preco->buscar(preco_min);
        }
    } 
    else if (atributo == "qtd") 
    {
        // Criando lista para coletar os indices 
        // Capacidade escolhida para otimização de uso de memória
        int cap_inicial = std::min(Produto::total_produtos(), 20);
        ListaArranjo<int> *lista_ids = new ListaArranjo<int>(cap_inicial);
        
        int qtd_min, qtd_max;
        ss >> qtd_min;
        std::streampos checkpoint_do_ss = ss.tellg();
        if(!(ss >> qtd_max)) { // Valor seguinte não é numérico
            qtd_max = qtd_min;
            ss.clear();
            ss.seekg(checkpoint_do_ss); // Restaurando fluxo da entrada de dados
        }
        // Coletando os ids dos produtos dentro da faixa de quantidade em estoque esperada
        if(qtd_min <= qtd_max)
            this->buscador_estoque->buscar(qtd_min, qtd_max, lista_ids); 
        else {
            std::cerr << "ALERTA: qtd minima " << qtd_min << " > " << " qtd maxima " << qtd_max << ".\n";
            throw std::invalid_argument("Valores minimos e maximos invalidos busca em BuscadorEstoque.");
        }  
        alocou_lista = true;
        return lista_ids;
    }
    else if (atributo == "id") 
    {
        int id;
        ss >> id;
        if(this->produto_valido(id)) { // Verifica validade do id
            ListaArranjo<int> *lista_id = new ListaArranjo<int>(1);
            lista_id->inserir(id);
            alocou_lista = true;
            return lista_id;
        }
        return nullptr; // Retornando nulo já que a chave é inválida
    } 
    else 
    {
        std::cerr << "ALERTA: Atributo [" << atributo << "] desconhecido.\n";
        return nullptr;
    }
}

void Sistema::imprimir_consulta_produto(const Lista<int> *resultado) const {
    if(resultado->vazia()) {
        std::cout << "LP VAZIO";
    } else {
        std::cout << "LP resultado_1 ";
        this->produtos[resultado->get_item(0)].imprimir();
        for(int i = 1; i < resultado->get_num_itens(); i++) {
            std::cout << "\nLP resultado_" << i+1 << " ";
            this->produtos[resultado->get_item(i)].imprimir();
        }
    }
}

void Sistema::consulta_produto() const {
    std::string entrada;
    getline(std::cin, entrada);
    std::stringstream ss(entrada);
    
    if(Produto::total_produtos() == 0) {
        std::cout << "LP VAZIO";
        return;
    }

    // Lista para armazenar os conjuntos de produtos que satisfazem cada filtro individualmente
    // OBS: Ordenação das listas será por tamanho, então poderemos otimizar a sequencia de interseções
    ListaOrdenada<const Lista<int>*> *listas_ids = new ListaOrdenada<const Lista<int>*>(6);
    // Lista auxiliar para registro de memória alocada
    ListaArranjo<const Lista<int>*> *listas_alocadas = new ListaArranjo<const Lista<int>*>(3);

    std::string atributo;
    while(ss >> atributo) {
        bool alocou_lista = false;
        const Lista<int> *ids = this->filtrar_produtos(atributo, ss, alocou_lista);
        
        if(alocou_lista) 
            listas_alocadas->inserir(ids);

        if(!ids) { // Valor do atributo não foi encontrado em alguma estrutura de pesquisa
            std::cout << "LP VAZIO";
            for(int i = 0; i < listas_alocadas->get_num_itens(); i++) 
                delete listas_alocadas->get_item(i);
            delete listas_alocadas;
            delete listas_ids;
            return;
        }
        listas_ids->inserir(ids);
    }

    if(listas_ids->vazia()) { // Nenhum filtro foi selecionado na consulta
        std::cout << "LP VAZIO";
        delete listas_alocadas;
        delete listas_ids;
        return;
    }
    
    // Unindo filtros (através da interseção das listas)
    if(listas_ids->get_num_itens() == 1) { // Apenas um filtro selecionado
        this->imprimir_consulta_produto(listas_ids->get_item(0)); // Interseção é trivial
    } else {
        Lista<int>* resultado = Lista<int>::intersecao_multipla(listas_ids);
        this->imprimir_consulta_produto(resultado);
        delete resultado;
    }
    
    for(int i = 0; i < listas_alocadas->get_num_itens(); i++)
        delete listas_alocadas->get_item(i);

    delete listas_alocadas;
    delete listas_ids;
}

// ================== CONSULTA DE REPOSICAO ==================== //

// Busca binária presumindo inserção de reposições em ordem cronológica
const Lista<int>* Sistema::buscar_reposicoes_por_timestamp(int t_min, int t_max) const {
    int n = Reposicao::total_reposicoes();
    if(n == 0) return new ListaArranjo<int>(1);

    int esq = 0;
    int dir = n - 1;
    int pos = n;

    while(esq <= dir) {
        int meio = esq + (dir - esq) / 2;
        int ts = this->reposicoes[meio].get_timestamp();
        if(ts < t_min) {
            esq = meio + 1;
        } else {
            pos = meio;
            dir = meio - 1;
        }
    }
    // Obtendo a quantidade exata de reposições na faixa válida de valores de tempo
    int inicio = pos;
    while(inicio < n && this->reposicoes[inicio].get_timestamp() < t_min)
        inicio++;

    int fim = inicio;
    while(fim < n && this->reposicoes[fim].get_timestamp() <= t_max)
        fim++;

    // Lista criada com tamanho otimizado
    ListaArranjo<int>* ids = new ListaArranjo<int>(std::max(1, fim - inicio));
    for(int id = inicio; id < fim; id++)
        ids->inserir(id);

    return ids;
}

const Lista<int>* Sistema::filtrar_reposicoes(std::string atributo, std::stringstream &ss, bool &alocou_lista) const {
    if(atributo == "id") 
    {
        int id;
        ss >> id;
        if(this->reposicao_valida(id)) { // Verifica validade do id
            ListaArranjo<int> *lista_id = new ListaArranjo<int>(1);
            lista_id->inserir(id);
            alocou_lista = true;
            return lista_id;
        }
        return nullptr; // Retornando nulo já que a chave é inválida
    } 
    else if(atributo == "timestamp") 
    {
        int t_min, t_max;
        ss >> t_min;
        std::streampos checkpoint_do_ss = ss.tellg();
        if(!(ss >> t_max)) { // Valor seguinte não é numérico
            t_max = t_min;
            ss.clear();
            ss.seekg(checkpoint_do_ss); // Restaurando fluxo da entrada de dados
        }
        if(t_min > t_max) {
            std::cerr << "ALERTA: timestamp minimo " << t_min << " > " << " timestamp maximo " << t_max << ".\n";
            throw std::invalid_argument("Valores minimos e maximos invalidos busca de compra por timestamp.");
        }  
        alocou_lista = true;
        return this->buscar_reposicoes_por_timestamp(t_min, t_max);
    } 
    else if(atributo == "id_produto") 
    {
        int id_produto;
        ss >> id_produto;
        if(this->produto_valido(id_produto)) {
            return this->produtos[id_produto].get_historico_reposicoes();
        }
        return nullptr;
    } 
    else 
    {
        std::cerr << "ALERTA: Atributo " << atributo << " desconhecido.\n";
        return nullptr;
    }
}

void Sistema::imprimir_consulta_reposicao(const Lista<int> *resultado) const {
    if(resultado->vazia()) {
        std::cout << "LR VAZIO";
    } else {
        std::cout << "LR resultado_1 ";
        this->reposicoes[resultado->get_item(0)].imprimir();
        for(int i = 1; i < resultado->get_num_itens(); i++) {
            std::cout << "\nLR resultado_" << i+1 << " ";
            this->reposicoes[resultado->get_item(i)].imprimir();
        }
    }
}

void Sistema::consulta_reposicao() const {
    std::string entrada;
    getline(std::cin, entrada);
    std::stringstream ss(entrada);
    
    if(Reposicao::total_reposicoes() == 0) {
        std::cout << "LR VAZIO";
        return;
    }

    // Lista para armazenar os conjuntos de reposicoes que satisfazem cada filtro individualmente
    // OBS: Ordenação das listas será por tamanho, então poderemos otimizar a sequencia de interseções
    ListaOrdenada<const Lista<int>*> *listas_ids = new ListaOrdenada<const Lista<int>*>(6);
    // Lista auxiliar para registro de memória alocada
    ListaArranjo<const Lista<int>*> *listas_alocadas = new ListaArranjo<const Lista<int>*>(2);

    std::string atributo;
    while(ss >> atributo) {
        bool alocou_lista = false;
        const Lista<int> *ids = this->filtrar_reposicoes(atributo, ss, alocou_lista);
        
        if(alocou_lista) 
            listas_alocadas->inserir(ids);

        if(!ids) { // Valor do atributo não foi encontrado em alguma estrutura de pesquisa
            std::cout << "LR VAZIO";
            for(int i = 0; i < listas_alocadas->get_num_itens(); i++) 
                delete listas_alocadas->get_item(i);
            delete listas_alocadas;
            delete listas_ids;
            return;
        }
        listas_ids->inserir(ids);
    }

    if(listas_ids->vazia()) { // Nenhum filtro foi selecionado na consulta
        std::cout << "LR VAZIO";
        delete listas_alocadas;
        delete listas_ids;
        return;
    }
    
    // Unindo filtros (através da interseção das listas)
    if(listas_ids->get_num_itens() == 1) { // Apenas um filtro selecionado
        this->imprimir_consulta_reposicao(listas_ids->get_item(0)); // Interseção é trivial
    } else {
        Lista<int>* resultado = Lista<int>::intersecao_multipla(listas_ids);
        this->imprimir_consulta_reposicao(resultado);
        delete resultado;
    }
    
    for(int i = 0; i < listas_alocadas->get_num_itens(); i++)
        delete listas_alocadas->get_item(i);

    delete listas_alocadas;
    delete listas_ids;
}

// =================== CONSULTA DE COMPRA ==================== //

// Busca binária presumindo inserção de compras em ordem cronológica
const Lista<int>* Sistema::buscar_compras_por_timestamp(int t_min, int t_max) const {
    int n = Compra::total_compras();
    if(n == 0) // Se não há registro de reposições
        return new Lista<int>(1); // Retornando lista vazia

    int esq = 0;
    int dir = n - 1;
    int pos = n;

    while(esq <= dir) {
        int meio = esq + (dir - esq) / 2;
        int ts = this->compras[meio].get_timestamp();
        if(ts < t_min) {
            esq = meio + 1;
        } else {
            pos = meio;
            dir = meio - 1;
        }
    }

    // Obtendo tamanho exato da lista de ids que estão na faixa desejada
    int inicio = pos;
    while(inicio < n && this->compras[inicio].get_timestamp() < t_min)
        inicio++;

    int fim = inicio;
    while(fim < n && this->compras[fim].get_timestamp() <= t_max)
        fim++;

    // Encontrando tempos na faixa [t_min, t_max] desejada 
    ListaArranjo<int>* ids = new ListaArranjo<int>(std::max(1, fim - inicio));
    for(int id = inicio; id < fim; id++)
        ids->inserir(id);

    return ids;
}

const Lista<int>* Sistema::filtrar_compras(std::string atributo, std::stringstream &ss, bool &alocou_lista) const {
    if(atributo == "id") 
    {
        int id;
        ss >> id;
        if(this->compra_valida(id)) { // Verifica validade do id
            ListaArranjo<int> *lista_id = new ListaArranjo<int>(1);
            lista_id->inserir(id);
            alocou_lista = true;
            return lista_id;
        }
        return nullptr; // Retornando nulo já que a chave é inválida
    } 
    else if(atributo == "timestamp") 
    {
        int t_min, t_max;
        ss >> t_min;
        std::streampos checkpoint_do_ss = ss.tellg();
        if(!(ss >> t_max)) { // Valor seguinte não é numérico
            t_max = t_min;
            ss.clear();
            ss.seekg(checkpoint_do_ss); // Restaurando fluxo da entrada de dados
        }
        if(t_min > t_max) {
            std::cerr << "ALERTA: timestamp minimo " << t_min << " > " << " timestamp maximo " << t_max << ".\n";
            throw std::invalid_argument("Valores minimos e maximos invalidos busca de compra por timestamp.");
        }  
        alocou_lista = true;
        return this->buscar_compras_por_timestamp(t_min, t_max);
    } 
    else if(atributo == "id_produto") 
    {
        int id_produto;
        ss >> id_produto;
        if(this->produto_valido(id_produto)) {
            return this->produtos[id_produto].get_historico_compras();
        }
        return nullptr;
    } 
    else if(atributo == "id_usuario") 
    {
        int id_usuario;
        ss >> id_usuario;
        if(this->usuario_valido(id_usuario)) {
            return this->usuarios[id_usuario].get_historico_compras();
        }
        return nullptr;   
    } 
    else 
    {
        std::cerr << "ALERTA: Atributo " << atributo << " desconhecido.\n";
        return nullptr;
    }
}

void Sistema::imprimir_consulta_compra(const Lista<int> *resultado) const {
    if(resultado->vazia()) {
        std::cout << "LC VAZIO";
    } else {
        std::cout << "LC resultado_1 ";
        this->compras[resultado->get_item(0)].imprimir();
        for(int i = 1; i < resultado->get_num_itens(); i++) {
            std::cout << "\nLC resultado_" << i+1 << " ";
            this->compras[resultado->get_item(i)].imprimir();
        }
    }
}

void Sistema::consulta_compra() const {
    std::string entrada;
    getline(std::cin, entrada);
    std::stringstream ss(entrada);

    if(Compra::total_compras() == 0) {
        std::cout << "LC VAZIO";
        return;
    }

    // Lista para armazenar os conjuntos de reposicoes que satisfazem cada filtro individualmente
    // OBS: Ordenação das listas será por tamanho, então poderemos otimizar a sequencia de interseções
    ListaOrdenada<const Lista<int>*> *listas_ids = new ListaOrdenada<const Lista<int>*>(6);
    // Lista auxiliar para registro de memória alocada
    ListaArranjo<const Lista<int>*> *listas_alocadas = new ListaArranjo<const Lista<int>*>(2);

    std::string atributo;
    while(ss >> atributo) {
        bool alocou_lista = false;
        const Lista<int> *ids = this->filtrar_compras(atributo, ss, alocou_lista);

        if(alocou_lista) 
            listas_alocadas->inserir(ids);

        if(!ids) { // Valor do atributo não foi encontrado em alguma estrutura de pesquisa
            std::cout << "LC VAZIO";
            for(int i = 0; i < listas_alocadas->get_num_itens(); i++) 
                delete listas_alocadas->get_item(i);
            delete listas_alocadas;
            delete listas_ids;
            return;
        }
        listas_ids->inserir(ids);
    }

    if(listas_ids->vazia()) { // Nenhum filtro foi selecionado na consulta
        std::cout << "LC VAZIO";
        delete listas_alocadas;
        delete listas_ids;
        return;
    }
    
    // Unindo filtros (através da interseção das listas)
    if(listas_ids->get_num_itens() == 1) {
        this->imprimir_consulta_compra(listas_ids->get_item(0));
    } else {
        Lista<int>* resultado = Lista<int>::intersecao_multipla(listas_ids);
        this->imprimir_consulta_compra(resultado);
        delete resultado;
    }
    
    for(int i = 0; i < listas_alocadas->get_num_itens(); i++) 
        delete listas_alocadas->get_item(i);

    delete listas_alocadas;
    delete listas_ids;
}