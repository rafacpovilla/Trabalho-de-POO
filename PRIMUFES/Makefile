CC=g++
FLAGS=-lm -std=gnu++17 # Aqui vão as flags do compilador. Altere se quiser.
SRCS=stringUtils.cpp ator.cpp conteudo.cpp avaliacao.cpp distribuidor.cpp filme.cpp jogo.cpp serie.cpp usuario.cpp sistema.cpp main.cpp # Coloque aqui o nome dos seus arquivos .cpp, separados por espaço
OBJS = $(patsubst %.cpp, %.o, $(SRCS)) #Daqui pra baixo não precisa alterar.
EXEC=prog

%.o : %.cpp
	${CC} ${FLAGS} -c $< -o $@

run: all
	# Se você quiser, adicione < Casos/1/entrada.txt ao final do comando abaixo para testar diretamente o caso de número 1.
	# Exemplo:
	# ./$(EXEC) < Casos/1/entrada.txt
	./$(EXEC)

all: objs
	${CC} ${FLAGS} $(OBJS) -o ${EXEC}

objs: $(OBJS)

clean:
	rm -rf *.o $(EXEC)

