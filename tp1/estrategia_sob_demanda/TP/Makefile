CC = g++
CFLAGS= -std=c++11 -Wall -Werror -Wextra -Wpedantic
ARQUIVOS_OBJ = obj/Acao.o obj/AcaoPontuacao.o obj/ArvoreAVL.o obj/Carteira.o obj/Cliente.o obj/Ranking.o obj/Registro.o obj/Sistema.o obj/main.o

all: pastas main

pastas: 
	mkdir -p obj bin

obj/Acao.o: include/Acao.hpp include/Registro.hpp src/Acao.cpp
	${CC} ${CFLAGS} -c src/Acao.cpp -Iinclude -o obj/Acao.o

obj/AcaoPontuacao.o: include/AcaoPontuacao.hpp src/AcaoPontuacao.cpp
	${CC} ${CFLAGS} -c src/AcaoPontuacao.cpp -Iinclude -o obj/AcaoPontuacao.o

obj/ArvoreAVL.o: include/ArvoreAVL.hpp include/AcaoPontuacao.hpp include/Acao.hpp src/ArvoreAVL.cpp
	${CC} ${CFLAGS} -c src/ArvoreAVL.cpp -Iinclude -o obj/ArvoreAVL.o

obj/Carteira.o: include/Carteira.hpp include/ArvoreAVL.hpp include/Acao.hpp include/Ranking.hpp src/Carteira.cpp
	${CC} ${CFLAGS} -c src/Carteira.cpp -Iinclude -o obj/Carteira.o	

obj/Cliente.o: include/Cliente.hpp include/Carteira.hpp src/Cliente.cpp
	${CC} ${CFLAGS} -c src/Cliente.cpp -Iinclude -o obj/Cliente.o

obj/Ranking.o: include/Ranking.hpp include/ArvoreAVL.hpp include/Acao.hpp include/AcaoPontuacao.hpp src/Ranking.cpp
	${CC} ${CFLAGS} -c src/Ranking.cpp -Iinclude -o obj/Ranking.o

obj/Registro.o: include/Registro.hpp src/Registro.cpp
	${CC} ${CFLAGS} -c src/Registro.cpp -Iinclude -o obj/Registro.o

obj/Sistema.o: include/Sistema.hpp include/Acao.hpp include/Cliente.hpp include/Ranking.hpp src/Sistema.cpp
	${CC} ${CFLAGS} -c src/Sistema.cpp -Iinclude -o obj/Sistema.o

obj/main.o: src/main.cpp
	${CC} ${CFLAGS} -c src/main.cpp -Iinclude -o obj/main.o 

main: ${ARQUIVOS_OBJ}
	${CC} ${CFLAGS} ${ARQUIVOS_OBJ} -Iinclude -o bin/tp1.out

run: main
	bin/tp1.out

clean:
	rm -f obj/*.o