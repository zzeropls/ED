#include "Sistema.hpp"

int main() {
    int capacidade_inicial_usuarios = 100;
    double proporcao_aumento_usuarios = 2;
    int capacidade_inicial_temas = 50;
    double proporcao_aumento_temas = 2;

    Sistema *sistema = new Sistema(capacidade_inicial_usuarios, proporcao_aumento_usuarios,
                                   capacidade_inicial_temas, proporcao_aumento_temas); 

    char entrada;
    while(std::cin >> entrada) 
        sistema->processar_entrada(entrada);

    delete sistema;
    return 0;
}
