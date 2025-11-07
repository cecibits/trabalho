# --- Configurações do Compilador ---

# Compilador C
CC = gcc

# Flags de compilação:
# -Wall -Wextra = Liga todos os avisos (bom para achar bugs)
# -g           = Inclui símbolos de debug (para valgrind)
# -std=c99     = Usa o padrão C99 (necessário para 'bool' e 'strptime')
CFLAGS = -Wall -Wextra -g -std=c99

# Flags de pré-processador:
# -I./include = Diz ao compilador para procurar arquivos .h na pasta 'include'
CPPFLAGS = -I./include

# Flags de Linker:
# -lm = Linka a biblioteca de matemática (necessária para 'mktime')
LDFLAGS = -lm

# --- Configurações do Projeto ---

# O nome do seu programa executável final
TARGET = agenda_filtro

# Pastas
SRCDIR = src
INCDIR = include
OBJDIR = obj

# Encontra automaticamente todos os arquivos .c na pasta src/
SOURCES = $(wildcard $(SRCDIR)/*.c)

# Converte a lista de .c para .o (arquivos objeto)
# Ex: src/main.c -> obj/main.o
OBJECTS = $(patsubst $(SRCDIR)/%.c, $(OBJDIR)/%.o, $(SOURCES))

# --- Regras do Makefile ---

# A regra padrão (o que acontece quando você digita 'make') [cite: 97]
all: $(TARGET)

# Regra para linkar o programa final
$(TARGET): $(OBJECTS)
	@echo "Linkando o programa..."
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Programa '$(TARGET)' criado com sucesso!"

# Regra para compilar cada arquivo .c em um arquivo .o
# $< é o arquivo .c (dependência)
# $@ é o arquivo .o (alvo)
$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	@echo "Compilando $<..."
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

# Regra para criar o diretório de objetos, se ele não existir
$(OBJDIR):
	@mkdir -p $(OBJDIR)

# Regra para executar o programa [cite: 98]
run: all
	@echo "Executando o programa..."
	./$(TARGET)

# Regra para limpar os arquivos compilados [cite: 99]
clean:
	@echo "Limpando arquivos..."
	rm -f $(TARGET) $(OBJDIR)/*.o
	@rmdir -p $(OBJDIR) 2>/dev/null || true

# Regra bônus para rodar o Valgrind [cite: 95]
valgrind: all
	@echo "Executando com Valgrind..."
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET)

.PHONY: all run clean valgrind