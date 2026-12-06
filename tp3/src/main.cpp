#include "Sistema.hpp"
//#include <chrono>
#include <fstream>
//#include <valgrind/callgrind.h>
int main() {
    Sistema *sistema = new Sistema("arvore"); 

    char entrada;
    std::cin >> entrada;

    sistema->processar_entrada(entrada);
    while(std::cin >> entrada) {
        std::cout << std::endl;
        sistema->processar_entrada(entrada);
    }

    delete sistema;
    return 0;
}