#ifndef FUNCOES_ANIME_H
#define FUNCOES_ANIME_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "..\GENEROS\GENEROS.h"

typedef struct {
    int cod;
    char nome[100];
    char generoAnime[20];
    int ano, eps;
    char sinopse[1000];
    float nota;
}anime;

extern anime *animesGlobais;
extern int qtdAnimesGlobais;  
int carregarAnimesGlobais();

void limparTela();
anime *carrega(int *tamanho, int *quantidade);
void redimensionar(anime **animes, int *tam, int quantidade);
void adicionar(anime **animes, int *tam, int *quantidade);
int animeDuplicado(anime novo, anime *animes, int quantidade);
int gerarCodigoAnime(anime *animes, int quantidade);
void ordenarPorNome(anime *animes, int quantidade);
void salvar(anime *animes, int tamanho, int quantidade);
char generoAnime(char* destino);
void print(anime *animes);
void listar(anime *animes, int quantidade);
void busca(anime *animes, int quantidade);
void alterar(anime *animes);
void excluir(anime *animes, int *quantidade);
void verificarAvisos();
void RelatorioCompleto(anime *animes, int qtdAnimes, genero *generos, int qtdGeneros);
void mostrarRelatorioA();
void anoBusca(anime *animes, int quantidade);
int menuAnimes();
#endif