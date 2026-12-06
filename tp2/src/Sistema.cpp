#include "Sistema.hpp"
#include <sstream>
#include <cassert>

//std::chrono::nanoseconds Sistema::duracao_p() { return this->_duracao_p; }
//int Sistema::np() { return this->_np; }

Sistema::Sistema(int capacidade_inicial_usuarios, double proporcao_aumento_usuarios, 
                 int capacidade_inicial_temas, double proporcao_aumento_temas) {
    this->dicionario = new Dicionario(capacidade_inicial_usuarios, proporcao_aumento_usuarios,
                                      capacidade_inicial_temas, proporcao_aumento_temas);
    
    // Aguardando comando para definir armazenamento do grafo
    char entrada;
    do std::cin >> entrada;
    while(entrada != 'A');
    
    std::cin >> entrada;
    try {
        this->grafo_social = new Grafo(capacidade_inicial_usuarios, 
                                       proporcao_aumento_usuarios, 
                                       entrada);                             
    } catch(std::out_of_range &e) {
        std::cerr << "ERRO: nao foi possivel inicializar grafo social." << std::endl;
        std::cerr << "Problema detectado: " << e.what() << std::endl;
        std::cerr << "Encerrando sistema..." << std::endl;
        delete this->dicionario;
        exit(1);
    }
    try {
         this->grafo_temas = new Grafo(capacidade_inicial_usuarios + capacidade_inicial_temas, 
                                       proporcao_aumento_usuarios, 
                                       entrada);                              
    } catch(std::out_of_range &e) {
        std::cerr << "ERRO: nao foi possivel inicializar grafo de temas." << std::endl;
        std::cerr << "Problema detectado: " << e.what() << std::endl;
        std::cerr << "Encerrando sistema..." << std::endl;
        delete this->dicionario;
        delete this->grafo_temas;
        exit(1);
    } 
    std::cout << "A " << entrada << std::endl;
}

Sistema::Sistema(int capacidade_inicial_usuarios, double proporcao_aumento_usuarios, 
                 int capacidade_inicial_temas, double proporcao_aumento_temas, char entrada) {
    this->dicionario = new Dicionario(capacidade_inicial_usuarios, proporcao_aumento_usuarios,
                                      capacidade_inicial_temas, proporcao_aumento_temas);
    try {
        this->grafo_social = new Grafo(capacidade_inicial_usuarios, 
                                       proporcao_aumento_usuarios, 
                                       entrada);                             
    } catch(std::out_of_range &e) {
        std::cerr << "ERRO: nao foi possivel inicializar grafo social." << std::endl;
        std::cerr << "Problema detectado: " << e.what() << std::endl;
        std::cerr << "Encerrando sistema..." << std::endl;
        delete this->dicionario;
        exit(1);
    }
    try {
         this->grafo_temas = new Grafo(capacidade_inicial_usuarios + capacidade_inicial_temas, 
                                       proporcao_aumento_usuarios, 
                                       entrada);                              
    } catch(std::out_of_range &e) {
        std::cerr << "ERRO: nao foi possivel inicializar grafo de temas." << std::endl;
        std::cerr << "Problema detectado: " << e.what() << std::endl;
        std::cerr << "Encerrando sistema..." << std::endl;
        delete this->dicionario;
        delete this->grafo_social;
        exit(1);
    }
    std::cout << "A " << entrada << std::endl;
}

Sistema::~Sistema() {
    delete this->dicionario;
    delete this->grafo_social;
    delete this->grafo_temas;
}

void Sistema::processar_entrada(char entrada) {
    try {
        switch (entrada) {
            case 'A':
                this->mudar_armazenamento();
                break;
            case 'T':
                this->cadastrar_tema();
                break;
            case 'U':
                this->cadastrar_usuario();
                break;
            case 'S':
                this->seguimento();
                break;
            case 'R':
                this->remocao_seguimento();
                break;
            case 'L':
                this->consulta_usuario();
                break;
            case 'Q':
                this->consulta_relacao();
                break;
            case 'G':
                this->consulta_interesse();
                break;
            case 'F':
                this->consulta_popularidade();
                break;
            case 'P': {
                this->consulta_recomendacao();
                break;
            }
            default:
                throw std::out_of_range("Entrada desconhecida.");
        }
    } catch(std::out_of_range &e) {
        std::cerr << "ERRO AO PROCESSAR ENTRADA \'" << entrada << "\'." << std::endl;
        std::cerr << "Erro de entrada invalida: " << e.what() << "." << std::endl;
        std::cerr << "Comando ignorado...." << std::endl;
    } catch(std::logic_error &e) {
        std::cerr << "ERRO AO PROCESSAR ENTRADA \'" << entrada << "\'." << std::endl;
        std::cerr << "Erro de logica: " << e.what() << "." << std::endl;
        std::cerr << "Comando ignorado...." << std::endl;
    }
}

void Sistema::mudar_armazenamento() {
    char modo;
    std::cin >> modo;

    this->grafo_social->mudar_armazenamento(modo);
    this->grafo_temas->mudar_armazenamento(modo);

    std::cout << "A " << modo << std::endl;
}

void Sistema::cadastrar_usuario() {
    std::string entrada;
    int idade;
    std::cin >> entrada >> idade;

    const Usuario &u = this->dicionario->registrar_novo_usuario(entrada, idade);
    this->grafo_social->adicionar_no(u);
    this->grafo_temas->adicionar_no(u);

    getline(std::cin, entrada);
    std::stringstream ss(entrada);
    int id_tema, posicao_tema;
    int posicao_usuario = this->dicionario->get_posicao_usuario_GT(u.get_id());

    while(ss >> id_tema) {
        posicao_tema = this->dicionario->get_posicao_tema_GT(id_tema);
        this->grafo_temas->adicionar_aresta(posicao_usuario, posicao_tema);
        this->grafo_temas->adicionar_aresta(posicao_tema, posicao_usuario);
    }

    std::cout << "U " << u.get_id() << std::endl;
}

void Sistema::cadastrar_tema() {
    std::string nome;
    char tipo_tema;
    std::cin >> nome >> tipo_tema;

    const Tema &t = this->dicionario->registrar_novo_tema(nome, tipo_tema);
    this->grafo_temas->adicionar_no(t);

    std::cout << "T " << t.get_id() << std::endl;
}

void Sistema::seguimento() {
    int id1, id2;
    std::cin >> id1 >> id2;

    const Usuario &u1 = this->dicionario->get_usuario(id1);
    const Usuario &u2 = this->dicionario->get_usuario(id2);

    int posicao_usuario1 = this->dicionario->get_posicao_usuario_GS(id1);
    int posicao_usuario2 = this->dicionario->get_posicao_usuario_GS(id2);

    this->grafo_social->adicionar_aresta(posicao_usuario1, posicao_usuario2);

    std::cout << "S " << u1 << " " << u2 << std::endl;
}

void Sistema::remocao_seguimento() {
    int id1, id2;
    std::cin >> id1 >> id2;

    const Usuario &u1 = this->dicionario->get_usuario(id1);
    const Usuario &u2 = this->dicionario->get_usuario(id2);

    int posicao_usuario1 = this->dicionario->get_posicao_usuario_GS(id1);
    int posicao_usuario2 = this->dicionario->get_posicao_usuario_GS(id2);

    this->grafo_social->remover_aresta(posicao_usuario1, posicao_usuario2);

    std::cout << "R " << u1 << " " << u2 << std::endl;
}

void Sistema::consulta_usuario() const {
    char entrada;
    int id_usuario;
    std::cin >> entrada >> id_usuario;

    int posicao_usuario;

    switch (entrada) {
        case 'T': // Consulta de temas
            posicao_usuario = this->dicionario->get_posicao_usuario_GT(id_usuario);

            std::cout << "LT " << this->dicionario->get_usuario(id_usuario);
            this->grafo_temas->imprimir_saidas(posicao_usuario);
            std::cout << std::endl;

            break;
        case 'C': // Consulta de seguidores
            posicao_usuario = this->dicionario->get_posicao_usuario_GS(id_usuario);

            std::cout << "LC " << this->dicionario->get_usuario(id_usuario);
            this->grafo_social->imprimir_entradas(posicao_usuario);
            std::cout << std::endl; 

            break;
        case 'S': // Consulta de seguidos
            posicao_usuario = this->dicionario->get_posicao_usuario_GS(id_usuario);

            std::cout << "LS " << this->dicionario->get_usuario(id_usuario);
            this->grafo_social->imprimir_saidas(posicao_usuario);
            std::cout << std::endl;   

            break;
        case 'A': // Consulta de amigos
            posicao_usuario = this->dicionario->get_posicao_usuario_GS(id_usuario);

            std::cout << "LA " << this->dicionario->get_usuario(id_usuario);
            this->grafo_social->imprimir_mutuos(posicao_usuario);
            std::cout << std::endl;   

            break;
        default:
            throw std::out_of_range("Tipo de consulta desconhecida: L" + entrada);
            break;
    }
}

void Sistema::consulta_relacao() const {
    int id1, id2;
    std::cin >> id1 >> id2;
    
    const Usuario &u1 = this->dicionario->get_usuario(id1);
    const Usuario &u2 = this->dicionario->get_usuario(id2);

    int posicao_u1 = this->dicionario->get_posicao_usuario_GS(id1);
    int posicao_u2 = this->dicionario->get_posicao_usuario_GS(id2);

    bool aresta12 = this->grafo_social->existe_aresta(posicao_u1, posicao_u2);
    bool aresta21 = this->grafo_social->existe_aresta(posicao_u2, posicao_u1);

    int valor;
    if(aresta12 && aresta21)
        valor = 3;
    else if(!aresta12 && aresta21)
        valor = 2;
    else if(aresta12 && !aresta21)
        valor = 1;
    else
        valor = 0;
    
    std::cout << "Q " << u1 << " " << u2 << " " << valor << std::endl;
}

void Sistema::consulta_interesse() const {
    int id_usuario, id_tema;
    std::cin >> id_usuario >> id_tema;

    const Usuario &u = this->dicionario->get_usuario(id_usuario);
    const Tema &t = this->dicionario->get_tema(id_tema);

    int posicao_u = this->dicionario->get_posicao_usuario_GT(id_usuario);
    int posicao_t = this->dicionario->get_posicao_tema_GT(id_tema);

    std::cout << "G " << u << " " << t << " " << this->grafo_temas->existe_aresta(posicao_u, posicao_t) << std::endl;
}

void Sistema::consulta_popularidade() const {
    int id_tema;
    std::cin >> id_tema;

    const Tema &t = this->dicionario->get_tema(id_tema);
    int posicao_t = this->dicionario->get_posicao_tema_GT(id_tema);    

    std::cout << "F " << t << " " << this->grafo_temas->get_grau_entrada(posicao_t) << std::endl;
}

void Sistema::consulta_recomendacao() const {
    int id_usuario, k;
    double peso_prox, peso_afin;
    std::cin >> id_usuario >> k >> peso_prox >> peso_afin;

    const Usuario &u = this->dicionario->get_usuario(id_usuario);

    int posicao_usuario_GT = this->dicionario->get_posicao_usuario_GT(id_usuario);  
    int posicao_usuario_GS = this->dicionario->get_posicao_usuario_GS(id_usuario); 

    double *proximidades_usuario = this->grafo_social->get_proximidades(posicao_usuario_GS);

    int n = this->dicionario->get_num_usuarios();
    RankingUsuarios ranking_usuarios(n); // Gerando estrutura auxiliar para ordenação

    for(int id = 0; id < n; id++) { // Para cada usuário do sistema
        int posicao_u2_grafo = this->dicionario->get_posicao_usuario_GS(id);
        double prox = proximidades_usuario[posicao_u2_grafo];


        if(prox > 1 || id == id_usuario) continue; // Caso o usuário não seja válido para recomendação
        assert(prox >= 0);

        posicao_u2_grafo = this->dicionario->get_posicao_usuario_GT(id);
        double afin = this->grafo_temas->get_afinidade(posicao_usuario_GT, posicao_u2_grafo);
        ranking_usuarios.inserir(id, peso_prox * prox + peso_afin * afin);
    }

    delete[] proximidades_usuario;

    std::cout << "P " << u;
    ranking_usuarios.imprimir_melhores(k, this->dicionario);
}