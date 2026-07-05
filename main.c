#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <direct.h>
#include ".\ANIME\FUNCOES_ANIME.h"
#include ".\GENEROS\GENEROS.h"

void menuRelatorios(){
    limparTela();
    int opcR;
    do{
        printf("\n Digite relatorio que deseja visualizar: \n 1-Anime\t 2-Genero\t 3-Sair\n Opcao: ");
        scanf("%d", &opcR);

        switch (opcR){
            case 1:
                limparTela();
                RelatorioCompleto(animesGlobais, qtdAnimesGlobais, generosGlobais, qtdGenerosGlobais);
                mostrarRelatorioA();
                break;
            case 2:
                limparTela();
                RelatorioGenero(generosGlobais, qtdGenerosGlobais);
                mostrarRelatorioG();
                break;
            case 3:
                break;
            default:
                limparTela();
                printf("\x1b[31mOpcao invalida!!\x1b[0m\n");
                break;
        }

    } while (opcR != 3);
}

int main() {
    int opc;
     if (_chdir("C:\\Users\\Joel Rocha\\OneDrive\\Documentos\\CC\\2\\laboratorio\\trabalho\\TrabalhoAnimes") != 0) {
            perror("Erro ao mudar diretorio");
            return 1;
        }
    
       
    do{
        limparTela(); 
        printf("\n Deseja acessar o menu de animes ou de Generos??\n 1-Animes\t 2-Generos\t 3-Relatorios \t 4-Sair\n Opcao: ");
        scanf("%d", &opc);
        
        switch (opc){
            case 1:
                limparTela();
                menuAnimes();
                break;
            case 2:
                limparTela();
                menuGeneros();
                break;
            case 3:{
                menuRelatorios();
                break;
            }
            break;
        }
    } while (opc!=4);
    
    limparTela();
    printf("\n saindo..");

    return 0;
}