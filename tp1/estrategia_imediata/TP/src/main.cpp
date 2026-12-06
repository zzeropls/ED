#include "Sistema.hpp"
#include <iostream>
#include <fstream>

int main() {
    Sistema *sistema = new Sistema(); // Criando sistema

    char entrada;
    while(std::cin >> entrada) 
        sistema->processar_entrada(entrada);

    delete sistema;
    return 0;
}