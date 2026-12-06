CC = g++
CFLAGS= -g -std=c++11 -Wall -Werror -Wextra -Wpedantic
ARQUIVOS_OBJ = obj/Arestas.o obj/Dicionario.o obj/Fila.o obj/Grafo.o obj/ItemSistema.o obj/Lista.o obj/ListaAdj.o obj/MatrizAdj.o obj/RankingUsuarios.o obj/Sistema.o obj/Tema.o obj/Usuario.o

all: pastas main

pastas: 
	mkdir -p obj bin

obj/Arestas.o: include/Arestas.hpp include/ItemSistema.hpp src/Arestas.cpp
	${CC} ${CFLAGS} -c src/Arestas.cpp -Iinclude -o obj/Arestas.o

obj/Dicionario.o: include/Dicionario.hpp include/ItemSistema.hpp include/Usuario.hpp include/Tema.hpp src/Dicionario.cpp
	${CC} ${CFLAGS} -c src/Dicionario.cpp -Iinclude -o obj/Dicionario.o

obj/Fila.o: include/Fila.hpp src/Fila.cpp
	${CC} ${CFLAGS} -c src/Fila.cpp -Iinclude -o obj/Fila.o

obj/Grafo.o: include/Grafo.hpp include/ItemSistema.hpp include/Arestas.hpp src/Grafo.cpp
	${CC} ${CFLAGS} -c src/Grafo.cpp -Iinclude -o obj/Grafo.o

obj/ItemSistema.o: include/ItemSistema.hpp src/ItemSistema.cpp
	${CC} ${CFLAGS} -c src/ItemSistema.cpp -Iinclude -o obj/ItemSistema.o	

obj/Lista.o: include/Lista.hpp src/Lista.cpp
	${CC} ${CFLAGS} -c src/Lista.cpp -Iinclude -o obj/Lista.o

obj/ListaAdj.o: include/ListaAdj.hpp include/Arestas.hpp include/MatrizAdj.hpp include/Lista.hpp src/ListaAdj.cpp
	${CC} ${CFLAGS} -c src/ListaAdj.cpp -Iinclude -o obj/ListaAdj.o

obj/MatrizAdj.o: include/MatrizAdj.hpp include/ListaAdj.hpp include/Arestas.hpp include/Lista.hpp src/MatrizAdj.cpp
	${CC} ${CFLAGS} -c src/MatrizAdj.cpp -Iinclude -o obj/MatrizAdj.o

obj/RankingUsuarios.o: include/RankingUsuarios.hpp include/Dicionario.hpp include/ItemSistema.hpp include/Usuario.hpp src/RankingUsuarios.cpp
	${CC} ${CFLAGS} -c src/RankingUsuarios.cpp -Iinclude -o obj/RankingUsuarios.o

obj/Sistema.o: include/Sistema.hpp include/Grafo.hpp include/Dicionario.hpp include/Usuario.hpp include/Tema.hpp include/RankingUsuarios.hpp src/Sistema.cpp
	${CC} ${CFLAGS} -c src/Sistema.cpp -Iinclude -o obj/Sistema.o

obj/Tema.o: include/Tema.hpp include/ItemSistema.hpp src/Tema.cpp
	${CC} ${CFLAGS} -c src/Tema.cpp -Iinclude -o obj/Tema.o

obj/Usuario.o: include/Usuario.hpp include/ItemSistema.hpp src/Usuario.cpp
	${CC} ${CFLAGS} -c src/Usuario.cpp -Iinclude -o obj/Usuario.o

obj/main.o: include/Sistema.hpp src/main.cpp
	${CC} ${CFLAGS} -c src/main.cpp -Iinclude -o obj/main.o 

main: ${ARQUIVOS_OBJ} obj/main.o
	${CC} ${CFLAGS} ${ARQUIVOS_OBJ} obj/main.o -Iinclude -o bin/tp2.out 

clean:
	rm -f obj/*.o bin/*