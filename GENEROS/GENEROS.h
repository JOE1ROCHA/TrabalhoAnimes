#ifndef GENEROS_H
#define GENEROS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "..\ANIME\FUNCOES_ANIME.h"

void limparTelaG();

typedef struct {

    int id;
    char nome[15];

} genero;

extern genero *generosGlobais;
extern int qtdGenerosGlobais;  
int carregarGenerosGlobais();


genero *carregaG(int *tamanho, int *quantidade);
void salvarG(genero *generos, int tamanho, int quantidade); 
void redimensionarG(genero **generos, int *tam, int quantidade);
int generoDuplicadoG(genero novo, genero *generos, int quantidade); 
int gerarIdGeneroG(genero *generos, int quantidade); 
void adicionarG(genero **generos, int *tam, int *quantidade);
void ordenarPorNomeG(genero *generos, int quantidade);
void printG(genero *generos);
void listarG(genero *generos, int quantidade);
void buscaG(genero *generos, int quantidade);
void alterarG(genero * generos);
void excluirG(genero *generos, int *quantidade); 
void removerAnimesPorGenero(const char *nomeGenero);
void avisos(char **nomesR, const char *motivo, int quantidade);
void RelatorioGenero(genero *generos, int qtdGeneros);
void estatisticasGenero(const char* nomeGenero);
void mostrarRelatorioG();
int menuGeneros(); 

#endif