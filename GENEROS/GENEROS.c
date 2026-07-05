#include "..\ANIME\FUNCOES_ANIME.h"
#include "GENEROS.h"
#include <stdlib.h>

genero *generosGlobais = NULL;
int qtdGenerosGlobais = 0;

int carregarGenerosGlobais() {
    int tam;
    generosGlobais = carregaG(&tam, &qtdGenerosGlobais);
    return qtdGenerosGlobais;
}

void limparTelaG() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

genero *carregaG(int *tamanhoG, int *quantidadeG) {
    FILE *arquivo = fopen(".\\GENEROS\\listaGeneros.txt", "r");

    if (!arquivo) {
        *tamanhoG = 1;
        *quantidadeG = 0;
        return (genero *)malloc((*tamanhoG) * sizeof(genero));
    }

    fscanf(arquivo, "%d %d", tamanhoG, quantidadeG);

    genero *generos = (genero *)malloc((*tamanhoG) * sizeof(genero));

    for (int i = 0; i < (*quantidadeG); i++) {
        fscanf(arquivo, " %d;%[^;];", &generos[i].id, generos[i].nome);
    }

    fclose(arquivo);

    return generos;
}

void salvarG(genero *generos, int tamanhoG, int quantidadeG) {
    FILE *arquivo = fopen(".\\GENEROS\\listaGeneros.txt", "w");

    if (!arquivo) {
        printf("Erro ao abrir o arquivo para salvar.\n");
        return;
    }

    fprintf(arquivo, "%d %d\n", tamanhoG, quantidadeG);

    for (int i = 0; i < quantidadeG; i++) {
        fprintf(arquivo, "%d;%s;\n", generos[i].id, generos[i].nome);
    }

    fclose(arquivo);
}

void redimensionarG(genero **generos, int *tamG, int quantidadeG) {
    float taxa = (float)quantidadeG / *tamG;

    if (taxa >= 0.75) {
        *tamG *= 2;
        *generos = realloc(*generos, (*tamG) * sizeof(genero));
    }

    else if (taxa <= 0.25 && *tamG > 10) {
        *tamG /= 2;
        if (*tamG < 10) *tamG = 10;
        *generos = realloc(*generos, (*tamG) * sizeof(genero));
    }
}

int generoDuplicadoG(genero novo, genero *generos, int quantidadeG) {
    for (int i = 0; i < quantidadeG; i++) {
        if (strcasecmp(novo.nome, generos[i].nome) == 0 ) {
            return 1;
        }
    }
    return 0;
}

int gerarIdGeneroG(genero *generos, int quantidadeG) {

    int ID = 0;
    int existe;

    while (1) {
        existe = 0;
        for (int i = 0; i < quantidadeG; i++) {
            if (generos[i].id == ID) {
                existe = 1;
                break;
            }
        }

        if (!existe) {
            return ID;
        }

        ID++;
    }
}

void adicionarG(genero **generos, int *tamG, int *quantidadeG) {
    genero novogenero;
    redimensionarG(generos, tamG, *quantidadeG);

    getchar();

    printf("\n Nome: ");
    scanf(" %[^\n]", novogenero.nome);
       
    if (generoDuplicadoG(novogenero, *generos, *quantidadeG)){
        printf("\n\x1b[31m %s \x1b[0mja esta cadastrado !!", novogenero.nome);
        return;
    }

       
    (*generos)[*quantidadeG] = novogenero;

    int id = gerarIdGeneroG(*generos, *quantidadeG);

    (*generos)[*quantidadeG].id = id;

    (*quantidadeG)++;
}

void ordenarPorNomeG(genero *generos, int quantidadeG) {
    genero temp;
    for (int i = 0; i < quantidadeG - 1; i++) {
        for (int j = 0; j < quantidadeG - i - 1; j++) {
            if (strcasecmp(generos[j].nome, generos[j + 1].nome) > 0) {
                temp = generos[j];
                generos[j] = generos[j + 1];
                generos[j + 1] = temp;
            }
        }
    }
}

void printG(genero *generos){

        printf("\n ID: \x1b[31m%d\x1b[0m\n Nome: \x1b[94m%s\x1b[0m", generos->id, generos->nome);
}

void listarG(genero *generos, int quantidadeG){
    
    for(int i=0; i<quantidadeG; i++){
        if (i>0){printf("\n=======================================================================================================");}        
        printG(&generos[i]);
    }
}

void buscaG(genero *generos, int quantidadeG){
    limparTelaG();
    int opcGB;
    printf("\n========================================================== Busca =======================================================");
    printf("\n 1-Nome\n 2-ID\n 3-sair\n opcao: ");
    scanf("%d", &opcGB);

    while (opcGB!= 3){
      
        int ID, ver = 0;

        switch (opcGB){
            
            case 1:{
                limparTelaG();
                char busca[100];
                genero generosE[quantidadeG];
                int cont=0, opc, k;

                printf("\n------------------------------------------------------Busca por Nome-------------------------------------");
                getchar();
                printf("\nDigite o nome ou parte do nome do genero: ");
                scanf(" %[^\n]", busca);
                
                for (int i = 0; i < quantidadeG; i++) {
                    if (strncasecmp(generos[i].nome, busca, strlen(busca)) == 0){
                        generosE[cont++] = generos[i];                        
                        ver++;
                    }
                }

                if (ver>0){
                        
                    printf("\n Escolha a opcao que deseja visualizar: \n");

                    for (int i = 0; i < cont; i++){
                        printf("\n  \x1b[32m%d\x1b[0m - %s", i+1, generosE[i].nome);
                        k=i;
                    }

                    printf("\n  \x1b[31m0\x1b[0m - Sair\n\n Opcao: ");                   
                    scanf("%d", &opc);
                                            
                    while (opc>k||opc<0){
                        limparTelaG();
                        printf("\n\x1b[31mDigite uma das seguintes opcoes abaixo:\x1b[0m\n");

                        for (int i = 0; i < cont; i++){
                            printf("\n  \x1b[32m%d\x1b[0m - %s", i+1, generosE[i].nome);
                            k=i;
                        }

                        printf("\n  \x1b[31m0\x1b[0m - Sair\n\n Opcao: ");                   
                        scanf("%d", &opc);
                    }

                    if (opc==0){break;}
                    
                    
                    printG(&generosE[opc-1]);
                    printf("\n");
                    estatisticasGenero(generosE[opc-1].nome);
                    
                }
                

                if (ver == 0) {
                    printf("\n\x1b[31mNenhum genero encontrado com esse nome\x1b[0m\n");
                }

                break;
            }
            case 2:{
                limparTelaG();
                listarG(generos, quantidadeG);
                printf("\n------------------------------------------------------Busca por ID-------------------------------------");
                printf("\n Digite o ID: ");
                scanf("%d", &ID);

                for(int i = 0; i<quantidadeG;i++){
                    if(ID == generos[i].id){
                        limparTelaG();
                        printf("\n=======================================================================================================\n");
                        printG(&generos[i]);
                        printf("\n");
                        estatisticasGenero(generos[i].nome);
                        ver++;
                    }
                }
                if (ver == 0) {
                    printf("\n\x1b[31mNenhum genero encontrado com esse Id\x1b[0m\n");
                }                
                break;
            }
            
            case 3:
                break;        
            default:
                printf("\n\x1b[31mopcGao Invalida !!\x1b[0m\n");
                break;
        }
        printf("\n========================================================== Busca =======================================================");
        printf("\n 1-Nome\n 2-ID\n 3-Sair\n Opcao: ");
        scanf("%d", &opcGB);
        limparTelaG();
    }
}

void alterarG(genero * generos){
    char motivo[]={"\nO genero dos seguintes animes foram alterados"};
    int tamAnimesGlobais = qtdAnimesGlobais*2;
    if (animesGlobais == NULL || qtdAnimesGlobais == 0) {
        carregarAnimesGlobais();
    }

    char generoAntigo[20];
    char **animesAlterados = malloc(qtdAnimesGlobais * sizeof(char*));
    int quantAlterados = 0;

    strcpy(generoAntigo, generos->nome);

    printf("\nDigite o novo nome: ");
    scanf(" %[^\n]", generos->nome);

    for (int i = 0; i < qtdAnimesGlobais; i++){

        if (strcmp(animesGlobais[i].generoAnime, generoAntigo) == 0){

            animesAlterados[quantAlterados] = malloc(strlen(animesGlobais[i].nome) + 1);
            strcpy(animesAlterados[quantAlterados], animesGlobais[i].nome);  

            strcpy(animesGlobais[i].generoAnime, generos->nome);             
            quantAlterados++;

        }
        
    }
    salvar(animesGlobais, tamAnimesGlobais, qtdAnimesGlobais);
    avisos(animesAlterados, motivo, quantAlterados);
}

void removerAnimesPorGenero(const char *nomeGenero) {
    char motivo[]={"Os seguintes animes foram removidos devido a uma exclusao de genero:"};

    if (animesGlobais == NULL || qtdAnimesGlobais == 0) {
        carregarAnimesGlobais();
    }

        char **animesRemovidos = malloc(qtdAnimesGlobais * sizeof(char*));
        int quantidadeRemovidos = 0;

        int i = 0;
        while (i < qtdAnimesGlobais) {
            
            if (strcmp(animesGlobais[i].generoAnime, nomeGenero) == 0) {

                animesRemovidos[quantidadeRemovidos] = malloc(strlen(animesGlobais[i].nome) + 1);
                strcpy(animesRemovidos[quantidadeRemovidos], animesGlobais[i].nome);

                quantidadeRemovidos++;

                for (int j = i; j < qtdAnimesGlobais - 1; j++) {

                    animesGlobais[j] = animesGlobais[j + 1];

                }

                qtdAnimesGlobais--;
                
            } else {
                i++;
            }
        }
        
    salvar(animesGlobais, qtdAnimesGlobais, qtdAnimesGlobais);
    
    avisos(animesRemovidos, motivo, quantidadeRemovidos);
}

void excluirG(genero *generos, int *quantidadeG) {

    if (animesGlobais == NULL || qtdAnimesGlobais == 0) {
        carregarAnimesGlobais();
    }

    int id, ver = 0, opcG;

    printf("\nDigite o id do genero que deseja excluir: ");
    scanf("%d", &id);

    for(int i = 0; i < *quantidadeG; i++) {

        if(generos[i].id == id) {
            ver ++;
           
            limparTelaG();
            printG(&generos[i]);
            printf("\n\n Deseja continuar ??\n 1-Sim\t 2-Nao\n opcao: ");
            scanf("%d", &opcG);

            if (opcG == 1){

                removerAnimesPorGenero(generos[i].nome);
                salvar(animesGlobais, qtdAnimesGlobais, qtdAnimesGlobais);


                for(int j = i; j < *quantidadeG - 1; j++) {
                    generos[j] = generos[j + 1];
                }

            (*quantidadeG)--;

            printf("\nGenero excluido com sucesso!\n");

            break;
            }

            else{
                limparTelaG();
                printf("\n \x1b[32mGenero nao Excluido\x1b[0m");
                break;
            }

            printf("\n================================================================================================================");
        }
    }

    if(ver == 0) {
        printf("\nGenero nao encontrado!!\n");
    }
 }

void avisos(char **nomesR, const char *motivo, int quantidade){
    if (quantidade == 0) return;

    FILE *arquivo = fopen(".\\ANIME\\avisos.txt", "a");

    if (arquivo != NULL) {
        fprintf(arquivo, "%s:\n", motivo);
        for (int i = 0; i < quantidade; i++) {
            fprintf(arquivo, "- %s\n", nomesR[i]);
            free(nomesR[i]); 
        }
        fclose(arquivo);
    }
    free(nomesR); 
}

void RelatorioGenero(genero *generos, int qtdGeneros){

    if(generos==NULL||qtdGeneros==0){
        int tam = 0;
        generos = carregaG(&tam, &qtdGeneros);
    }
    if (animesGlobais==NULL||qtdAnimesGlobais==0){
        carregarAnimesGlobais();        
    }
    
    anime *animes = animesGlobais;
    int qtdAnimes = qtdAnimesGlobais;

    FILE *arquivo = fopen(".\\RELATORIOS\\relatorioGeneros.txt", "w");

    if (!arquivo) {
        perror("Erro ao criar arquivo de relatorio");
        return;
    }

    fprintf(arquivo, "======================= RELATORIO COMPLETO GENERO ============================\n\n");
    fprintf(arquivo, "Total de animes cadastrados: %d\n\n", qtdAnimes);

    for (int i = 0; i < qtdGeneros; i++) {
        int qtdAnimesDoGenero = 0;
        int somaEps = 0;
        float somaNota = 0;

        for (int j = 0; j < qtdAnimes; j++) {
            if (strncasecmp(animes[j].generoAnime, generos[i].nome, strlen(generos[i].nome)) == 0) {
                qtdAnimesDoGenero++;
                somaEps += animes[j].eps;
                somaNota += animes[j].nota;
            }
        }

        if (qtdAnimesDoGenero > 0) {
            float mediaEps = (float)somaEps / qtdAnimesDoGenero;
            float mediaNota = somaNota / qtdAnimesDoGenero;
            float percentual = ((float)qtdAnimesDoGenero / qtdAnimes) * 100.0f;

            fprintf(arquivo, "Genero: %s\n", generos[i].nome);
            fprintf(arquivo, "  Quantidade de animes: %d\n", qtdAnimesDoGenero);
            fprintf(arquivo, "  Percentual do total: %.2f%%\n", percentual);
            fprintf(arquivo, "  Media de episodios: %.2f\n", mediaEps);
            fprintf(arquivo, "  Media de nota: %.2f\n\n", mediaNota);

        } else {
            fprintf(arquivo, "Genero: %s\n  Nenhum anime cadastrado.\n\n", generos[i].nome);
        }
    }

    fprintf(arquivo, "========================================================\n");
    fclose(arquivo);

}

void estatisticasGenero(const char* nomeGenero) {
    if (animesGlobais == NULL || qtdAnimesGlobais == 0) {
        carregarAnimesGlobais();
    }

    int qtd = 0;
    int somaEps = 0;
    float somaNota = 0.0;

    for (int i = 0; i < qtdAnimesGlobais; i++) {
        if (strncasecmp(animesGlobais[i].generoAnime, nomeGenero, strlen(nomeGenero)) == 0) {
            qtd++;
            somaEps += animesGlobais[i].eps;
            somaNota += animesGlobais[i].nota;
        }
    }

    if (qtd > 0) {
        float mediaEps = (float)somaEps / qtd;
        float mediaNota = somaNota / qtd;
        float percentual = ((float)qtd / qtdAnimesGlobais) * 100.0f;

        printf("  Quantidade de animes: %d\n", qtd);
        printf("  Percentual do total: %.2f%%\n", percentual);
        printf("  Media de episodios: %.2f\n", mediaEps);
        printf("  Media de nota: %.2f\n", mediaNota);
    } else {
        printf("  Nenhum anime cadastrado neste genero.\n");
    }
}

void mostrarRelatorioG() {
    FILE *arquivo = fopen(".\\RELATORIOS\\relatorioGeneros.txt", "r");
    if (!arquivo) {
        printf("\nRelatorio nao encontrado. Gere o relatorio primeiro.\n");
        return;
    }

    char linha[256];

    while (fgets(linha, sizeof(linha), arquivo)) {
        printf("%s", linha);
    }
    printf("\n===============================================\n");

    fclose(arquivo);
}

int menuGeneros() {
    limparTelaG(); 
    int opcG, tamG, quantidadeG;

    genero *generos = carregaG(&tamG, &quantidadeG);
    
    printf("\n -------------------------------------------Menu Genero----------------------------------------");
    printf("\n 1-Adicionar\n 2-Listar\n 3-Buscar\n 4-Alterar\n 5-Excluir\n 6-Sair\n opcao: ");
    scanf("%d", &opcG);

    while (opcG != 6) {
        limparTelaG();
        switch (opcG) {

            int id;
            

        case 1:
            limparTelaG();
            printf("\n--------------------------------------Adicionar Genero---------------------------------------------------------");
            adicionarG(&generos, &tamG, &quantidadeG);
            ordenarPorNomeG(generos, quantidadeG);
            break;

        case 2:
            limparTelaG();
            printf("\n---------------------------------------Lista Genero-----------------------------------------------------------");
            listarG(generos, quantidadeG);
            break;

        case 3:
            limparTelaG();
            printf("\n-----------------------------------------busca Genero---------------------------------------------------");
            buscaG(generos, quantidadeG);
            break;

        case 4:{
            limparTelaG();
            listarG(generos, quantidadeG);
            printf("\n----------------------------------------Alterar Genero-------------------------------------------------");
            int ver=0;
            printf("\n Digite o codigo do anime que deseja alterar: ");
            scanf("%d", &id);
    
            for(int i = 0; i<quantidadeG; i++){
                if(generos[i].id == id){
                    ver++;
                    limparTelaG();
                    printG(&generos[i]);
                    printf("\n\n Deseja continuar ??\n 1-Sim\t 2-Nao\n opcao: ");
                    scanf("%d", &opcG);
                    if (opcG == 1){
                        alterarG(&generos[i]);
                    }
                    else{
                        limparTelaG();
                        printf("\n \x1b[32mGenero nao alterado\x1b[0m");
                        break;
                    }
                    printf("\n==================================================================================================\n");
                }
            }

            if(ver == 0){
                printf("\n \x1b[31mAnime nao encontrado!!\x1b[0m");
            }
            ordenarPorNomeG(generos, quantidadeG);
            salvarG(generos, tamG, quantidadeG);
            break;
        }
        case 5:
            limparTelaG();
            listarG(generos, quantidadeG);
            printf("\n-----------------------------------------------Excluir---------------------------------------------------------");
            excluirG(generos, &quantidadeG);
            ordenarPorNomeG(generos, quantidadeG);
            salvarG(generos, tamG, quantidadeG);
            break;

        default:
            limparTelaG();
            printf("\x1b[31mopcGao invalida!!\x1b[0m\n");
            break;
        }
        printf("\n -------------------------------------------Menu----------------------------------------");
        printf("\n 1-Adicionar\n 2-Listar\n 3-Buscar\n 4-Alterar\n 5-Excluir\n 6-Sair\n opcao: ");
        scanf("%d", &opcG);
    }

    ordenarPorNomeG(generos, quantidadeG);
    salvarG(generos, tamG, quantidadeG);
    free(generos);

    return 0;
}