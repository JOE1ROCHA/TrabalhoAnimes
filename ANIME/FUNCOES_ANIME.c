#include "FUNCOES_ANIME.h"
#include "..\GENEROS\GENEROS.h"
#include <stdio.h>

anime *animesGlobais = NULL;
int qtdAnimesGlobais = 0;
int tamAnimesGlobais = 0;

int carregarAnimesGlobais() {
    animesGlobais = carrega(&tamAnimesGlobais, &qtdAnimesGlobais);
    return qtdAnimesGlobais;
}

void limparTela() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

anime *carrega(int *tamanho, int *quantidade) {
    FILE *arquivo = fopen(".\\ANIME\\listaAnimes.txt", "r");

    if (!arquivo) {
        *tamanho = 1;
        *quantidade = 0;
        return (anime *)malloc((*tamanho) * sizeof(anime));
    }

    fscanf(arquivo, "%d %d", tamanho, quantidade);

    anime *animes = (anime *)malloc((*tamanho) * sizeof(anime));

    for (int i = 0; i < (*quantidade); i++) {
        fscanf(arquivo, " %d;%[^;];%[^;];%d;%d;%[^;];%f;", &animes[i].cod, animes[i].nome, animes[i].generoAnime, &animes[i].ano, &animes[i].eps, animes[i].sinopse, &animes[i].nota);
    }

    fclose(arquivo);

    return animes;
}

void redimensionar(anime **animes, int *tam, int quantidade) {
    float taxa = (float) quantidade / *tam;

    if (taxa >= 0.75) {
        *tam *= 2;
        *animes = realloc(*animes, (*tam) * sizeof(anime));
    } else if (taxa <= 0.25 && *tam > 10) {
        *tam /= 2;
        if (*tam < 10) *tam = 10;
        *animes = realloc(*animes, (*tam) * sizeof(anime));
    }
}

void adicionar(anime **animes, int *tam, int *quantidade) {
    anime novoanime;
    redimensionar(animes, tam, *quantidade);

    getchar();

    printf("\n Nome: ");
    scanf(" %[^\n]", novoanime.nome);
    printf("\n Ano de lancamento: ");
    scanf(" %d", &novoanime.ano);
    
    if (animeDuplicado(novoanime, *animes, *quantidade)){
        printf("\n\x1b[31m %s \x1b[0mja esta cadastrado !!", novoanime.nome);
        return;
    }

    printf("\n Genero: ");
    generoAnime(novoanime.generoAnime);
    printf("\n Numero de episodios: ");
    scanf(" %d", &novoanime.eps);
    printf("\n Nota: ");
    scanf(" %f", &novoanime.nota);
    printf("\n Sinopse: ");
    scanf(" %[^\n]", novoanime.sinopse);
    getchar();
    (*animes)[*quantidade] = novoanime;

    int codigo = gerarCodigoAnime(*animes, *quantidade);

    (*animes)[*quantidade].cod = codigo;

    (*quantidade)++;

    ordenarPorNome(*animes, *quantidade);
    salvar(*animes, *tam, *quantidade);
}

int animeDuplicado(anime novo, anime *animes, int quantidade) {
    for (int i = 0; i < quantidade; i++) {
        if (strcasecmp(novo.nome, animes[i].nome) == 0 && novo.ano == animes[i].ano ) {
            return 1;
        }
    }
    return 0;
}

int gerarCodigoAnime(anime *animes, int quantidade) {

    int codigo = 0;
    int existe;

    while (1) {
        existe = 0;
        for (int i = 0; i < quantidade; i++) {
            if (animes[i].cod == codigo) {
                existe = 1;
                break;
            }
        }

        if (!existe) {
            return codigo;
        }

        codigo++;
    }
}

void ordenarPorNome(anime *animes, int quantidade) {
    anime temp;
    for (int i = 0; i < quantidade - 1; i++) {
        for (int j = 0; j < quantidade - i - 1; j++) {
            if (strcasecmp(animes[j].nome, animes[j + 1].nome) > 0) {
                temp = animes[j];
                animes[j] = animes[j + 1];
                animes[j + 1] = temp;
            }
        }
    }
}

void salvar(anime *animes, int tamanho, int quantidade) {
    if(tamanho == 0){tamanho=1;}
    FILE *arquivo = fopen(".\\ANIME\\listaAnimes.txt", "w");

    if (!arquivo) {
        printf("Erro ao abrir o arquivo para salvar.\n");
        return;
    }

    fprintf(arquivo, "%d %d\n", tamanho, quantidade);

    for (int i = 0; i < quantidade; i++) {
        fprintf(arquivo, "%d;%s;%s;%d;%d;%s;%.2f;\n", 
                animes[i].cod,
                animes[i].nome, animes[i].generoAnime,
                animes[i].ano, animes[i].eps,
                animes[i].sinopse, animes[i].nota);
    }

    fclose(arquivo);
}

char generoAnime(char* destino){

    carregarGenerosGlobais();

    int opc;

    for(int i=0;i<qtdGenerosGlobais; i++){
        printf("\n %-2d - \x1b[94m%-30s\x1b[0m", i+1, generosGlobais[i].nome);
    }

    do{
        printf("\n Opcao: ");
        scanf("%d", &opc);
    } while (opc<1 || opc>qtdGenerosGlobais);
    
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    
    strcpy(destino, generosGlobais[opc - 1].nome);
    return 0;
}

void print(anime *animes){
    
    printf("\n Nome: \x1b[36m%s\x1b[0m", animes->nome);
    printf("\n Ano de lancamento: %d", animes->ano);
    printf("\n Numero de episodios: %d", animes->eps);
    printf("\n Genero: %s", animes->generoAnime);
    printf("\n Sinopse: %s", animes->sinopse);
    printf("\n Nota: %.1f", animes->nota);
}

void listar(anime *animes, int quantidade){
    
    if (quantidade>0){
        for(int i=0; i<quantidade; i++){
            if(i>0){
                printf("\n\x1b[35m=======================================================================================================\x1b[0m");
            }
            print(&animes[i]);
        }
    }
    else{
        printf("\n Nao ha animes para serem listados ainda..");
    }
    
    
}

void busca(anime *animes, int quantidade){
    limparTela();
    int opcB;
    printf("\n====================================================== Menu Busca ======================================================");
    printf("\n 1-Nome\n 2-Ano de lancamento\n 3-genero\n 4-sair\n opcao: ");
    scanf("%d", &opcB);

    while (opcB!= 4){
      
        int anoB, ver = 0;

        switch (opcB){
            
            case 1:{
                limparTela();
                char busca[100];
                printf("\n\x1b[33m---------------------------------------------------- Busca por Nome ----------------------------------------------------\x1b[0m");
                getchar();
                printf("\n\nDigite o nome ou parte do nome do anime: ");
                scanf(" %[^\n]", busca);
                
                for (int i = 0; i < quantidade; i++) {

                    if (strncasecmp(animes[i].nome, busca, strlen(busca)) == 0){

                        printf("\n\n\x1b[35m========================================================================================================================\x1b[0m\n"); 

                        print(&animes[i]);
                        ver++;
                    }
                }

                if (ver == 0) {
                    printf("\n\x1b[31mNenhum anime encontrado com esse nome\x1b[0m\n");
                }

                break;
            }
            case 2:{
                int opc;

                limparTela();
                printf("\n\x1b[33m-------------------------------------------------------Busca por Ano--------------------------------------------\x1b[0m");

                if(quantidade>0){
                    printf("\n Anos disponiveis para busca: ");
                    anoBusca(animes, quantidade);
                    
                    printf("\n\n\x1b[35m=======================================================================================================\x1b[0m");
                    printf("\n\n Deseja continuar??\n\t1-Sim \t2-Nao\nOpcao: ");
                    scanf("%d", &opc);
                    printf("\n\n\x1b[35m=======================================================================================================\x1b[0m");
                    if(opc == 2){
                        break;
                    }
                    else{
                        printf("\n\n Digite o Ano de lancamento: ");
                        scanf("%d", &anoB);

                        limparTela();
                        for(int i = 0; i<quantidade;i++){
                            if(anoB == animes[i].ano){
                                printf("\n\x1b[35m=======================================================================================================\x1b[0m");
                                print(&animes[i]);
                                ver++;
                            }
                        }
                        if (ver == 0) {
                            printf("\n\x1b[31mNenhum anime encontrado com esse ano.\x1b[0m\n");
                        }                
                        break;
                    }
                }
                else{printf("\n\x1b[31m Nao ha animes cadastrados!!\x1b[0m");}
            }
            case 3:{
                limparTela();
                printf("\n---------------------------------------------------Busca por genero---------------------------------------");

                char generoAnimeB[20];
                generoAnime(generoAnimeB);
                limparTela();

                printf("\n------------------------------------------------- %s ------------------------------------------------------", generoAnimeB);

                for(int i = 0; i<quantidade; i++){
                    if(strcmp(animes[i].generoAnime, generoAnimeB) ==0){
                        if(i>0){printf("\n============================================================================================================\n");}
                        print(&animes[i]);
                        ver++;
                    }
                }

                if (ver == 0) {
                    printf("\n\x1b[31mNenhum anime encontrado com esse genero\x1b[0m\n");
                }
                
                break;
            }
            case 4:
                break;        
            default:
                printf("\n\x1b[31mOpcao Invalida !!\x1b[0m\n");
                break;
        }
        printf("\n\n====================================================== Menu Busca ======================================================");
        printf("\n\n 1-Nome\n 2-Ano de lancamento\n 3-Genero\n 4-sair\n opcao: ");
        scanf("%d", &opcB);
        limparTela();
    }
}

void alterar(anime *animes){
    int opc;
    do{
        printf("\n Digite a opcao que deseja alterar: \n 1-Nome\n 2-genero\n 3-Ano\n 4-Episodios\n 5-Sinopse\n 6-Nota\n 7-Sair\n Opcao: ");
        scanf("%d",&opc);

        switch (opc){
        case 1:
            limparTela();
            printf("\nDigite o novo nome: ");
            scanf(" %[^\n]", animes->nome);
            break;
        
        case 2:
            limparTela();
            printf("\nEscolha o novo genero:");
            generoAnime(animes->generoAnime);
            break;
        
        case 3: 
            limparTela();
            printf("\nDigite o novo ano: ");
            scanf("%d", &animes->ano);
            break;
        
        case 4:
            limparTela();
            printf("\nDigite a nova quantidade de episodios: ");
            scanf("%d", &animes->eps);
            break;

        case 5:
            limparTela();
            printf("\nDigite a nova sinopse: ");
            scanf(" %[^\n]", animes->sinopse);
            break;

        case 6:
            limparTela();
            printf("\nDigite a nova nota: ");
            scanf("%f", &animes->nota);
        default:
            limparTela();
            break;
        }
    } while (opc!=7);
}

void excluir(anime *animes, int *quantidade) {
    int cod, ver = 0, opc;

    if(*quantidade>0){
        
        for(int i = 0; i<*quantidade; i++){
            printf("\nCodigo: \x1b[31m%-3d\x1b[0m  Nome: \x1b[96m%-30s\x1b[0m  Ano: \x1b[96m%3d\x1b[0m", animes[i].cod, animes[i].nome, animes[i].ano);
        }
    
        printf("\n\n===========================================================================================\n");
        printf("\nDigite o codigo do anime que deseja excluir: ");
        scanf("%d", &cod);

        for(int i = 0; i < *quantidade; i++) {
            if(animes[i].cod == cod) {
                ver = 1;
                limparTela();
                print(&animes[i]);
                printf("\n===========================================================================================");
                printf("\n Deseja continuar ??\n 1-Sim\t 2-Nao\n opcao: ");
                scanf("%d", &opc);

                if(opc == 1){

                    for(int j = i; j < *quantidade - 1; j++) {
                        animes[j] = animes[j + 1];
                    }

                    (*quantidade)--;

                    limparTela();
                    printf("\n\x1b[31mAnime excluido com sucesso!\x1b[0m\n");
                    break;
                }
                else{
                    limparTela();
                    printf("\n\x1b[32mAnime nao excluido!\x1b[0m");}
            }
        }

        if(ver == 0) {
            printf("\nAnime nao encontrado!!\n");
        }
    }
    else{
        printf("\n Nao ha animes para serem excluidos!");
    }
}

void verificarAvisos() {
    FILE *arquivo = fopen(".\\ANIME\\avisos.txt", "r");

    if (arquivo != NULL) {
        char linha[200];

        printf("\n\x1b[31m======================================= AVISOS =================================================\x1b[0m\n");
        while (fgets(linha, sizeof(linha), arquivo)) {
            printf("\n\x1b[32m%s\x1b[0m", linha);
        }
        printf("\x1b[31m==================================================================================================\x1b[0m\n");

        fclose(arquivo);
        remove(".\\ANIME\\avisos.txt"); 
    }
    else{
        return;
    }
}

void RelatorioCompleto(anime *animes, int qtdAnimes, genero *generos, int qtdGeneros) {

    if (animes == NULL || qtdAnimes == 0) {
        int tam = 0;
        animes = carrega(&tam, &qtdAnimes);
    }

    if (generos == NULL || qtdGeneros == 0) {
        carregarGenerosGlobais();
        generos = generosGlobais;
        qtdGeneros = qtdGenerosGlobais;
    }
    FILE *arquivo = fopen(".\\RELATORIOS\\relatorioAnime.txt", "w");
    if (!arquivo) {
        perror("Erro ao criar arquivo de relatório");
        return;
    }

    fprintf(arquivo, "======================= RELATORIO COMPLETO ============================\n\n");
    fprintf(arquivo, "Total de animes cadastrados: %d\n\n", qtdAnimes);

    if (qtdAnimes == 0) {
        fprintf(arquivo, "Nenhum anime cadastrado.\n");
        fclose(arquivo);
        return;
    }

    int maiorEpsIndex = 0, maisAntigoIndex = 0, maiorNotaIndex = 0, menorNotaIndex = 0;
    int *qtdPorGenero = calloc(qtdGeneros, sizeof(int));
    
    for (int i = 0; i < qtdAnimes; i++) {
        if (animes[i].eps > animes[maiorEpsIndex].eps)
            maiorEpsIndex = i;
        if (animes[i].ano < animes[maisAntigoIndex].ano)
            maisAntigoIndex = i;
        if (animes[i].nota > animes[maiorNotaIndex].nota)
            maiorNotaIndex = i;
        if (animes[i].nota < animes[menorNotaIndex].nota)
            menorNotaIndex = i;

        for (int j = 0; j < qtdGeneros; j++) {
            if (strcmp(animes[i].generoAnime, generos[j].nome) == 0) {
                qtdPorGenero[j]++;
                break;
            }
        }
    }

    fprintf(arquivo, "Anime com maior numero de episodios:\n");
    fprintf(arquivo, "  %s - %d episodios\n\n", animes[maiorEpsIndex].nome, animes[maiorEpsIndex].eps);

    fprintf(arquivo, "Anime mais antigo:\n");
    fprintf(arquivo, "  %s - Ano %d\n\n", animes[maisAntigoIndex].nome, animes[maisAntigoIndex].ano);

    fprintf(arquivo, "Anime com maior nota:\n");
    fprintf(arquivo, "  %s - Nota %.2f\n\n", animes[maiorNotaIndex].nome, animes[maiorNotaIndex].nota);

    fprintf(arquivo, "Anime com menor nota:\n");
    fprintf(arquivo, "  %s - Nota %.2f\n\n", animes[menorNotaIndex].nome, animes[menorNotaIndex].nota);

    int generoMaisQtd = 0;
    for (int j = 1; j < qtdGeneros; j++) {
        if (qtdPorGenero[j] > qtdPorGenero[generoMaisQtd])
            generoMaisQtd = j;
    }

    fprintf(arquivo, "Quantidade de animes por genero:\n");
    for (int j = 0; j < qtdGeneros; j++) {
        fprintf(arquivo, "  %s: %d\n", generos[j].nome, qtdPorGenero[j]);
    }
    fprintf(arquivo, "\nGenero com maior quantidade de animes: %s (%d animes)\n", generos[generoMaisQtd].nome, qtdPorGenero[generoMaisQtd]);

    free(qtdPorGenero);

    fprintf(arquivo, "\n=================================== FIM DO RELATORIO===============================\n");

    fclose(arquivo);

}

void mostrarRelatorioA() {
    FILE *arquivo = fopen(".\\RELATORIOS\\relatorioAnime.txt", "r");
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

void anoBusca(anime *animes, int quantidade){
    int anosUnicos[quantidade];
    int qtdAnos = 0;

    // Coleta anos únicos
    for (int i = 0; i < quantidade; i++) {
        int repetido = 0;
        for (int j = 0; j < qtdAnos; j++) {
            if (animes[i].ano == anosUnicos[j]) {
                repetido = 1;
                break;
            }
        }
        if (!repetido) {
            anosUnicos[qtdAnos++] = animes[i].ano;
        }
    }

    // Ordena os anos em ordem crescente (bubble sort simples)
    for (int i = 0; i < qtdAnos - 1; i++) {
        for (int j = 0; j < qtdAnos - i - 1; j++) {
            if (anosUnicos[j] > anosUnicos[j + 1]) {
                int temp = anosUnicos[j];
                anosUnicos[j] = anosUnicos[j + 1];
                anosUnicos[j + 1] = temp;
            }
        }
    }

    // Imprime os anos únicos ordenados
    for (int i = 0; i < qtdAnos; i++) {
        printf("\x1b[32m|%d|\x1b[0m", anosUnicos[i]);
    }

}

int menuAnimes() {
    limparTela(); 
    verificarAvisos();
    int opc, tam, quantidade;
    
    anime *animes = carrega(&tam, &quantidade);
    printf("\n\n=================================================== Menu Animes ========================================================");
    printf("\n 1-Adicionar\n 2-Listar\n 3-Buscar\n 4-Alterar\n 5-Excluir\n 6-Sair\n opcao: ");
    scanf("%d", &opc);

    while (opc != 6) {
        switch (opc) {
            int cod;
            

        case 1:
            limparTela();
            printf("\n-------------------------------------------Adicionar anime---------------------------------------------------------");
            adicionar(&animes, &tam, &quantidade);
            ordenarPorNome(animes, quantidade);
            limparTela();
            printf("\n\x1b[32mAnime adicionado com sucesso!!\x1b[0m");
            break;

        case 2:
            limparTela();
            printf("\n\x1b[33m--------------------------------------------Lista animes-----------------------------------------------------------\x1b[0m");
            listar(animes, quantidade);
            break;

        case 3:
            limparTela();
            printf("\n\x1b[33m------------------------------------------------busca--------------------------------------------------------------\x1b[0m");
            busca(animes, quantidade);
            break;

        case 4:{
            limparTela();
            printf("\n\x1b[33m-----------------------------------------------Alterar-----------------------------------------------------------\x1b[0m\n");
            int ver=0;
            if (quantidade>0){
            
                for(int i = 0; i<quantidade; i++){
                    printf("\nCodigo: \x1b[31m%-3d\x1b[0m  Nome: \x1b[96m%-30s\x1b[0m  Ano: \x1b[96m%3d\x1b[0m", animes[i].cod, animes[i].nome, animes[i].ano);
                }

                printf("\n\x1b[35m=======================================================================================================\n\x1b[0m");
                printf("\nDigite o codigo do anime que deseja alterar: ");
                scanf("%d", &cod);
        
                for(int i = 0; i<quantidade; i++){
                    if(animes[i].cod == cod){
                        print(&animes[i]);
                        printf("\n\x1b[35m=======================================================================================================\n\x1b[0m");
                        alterar(&animes[i]);
                        ver++;
                    }
                }

                if(ver == 0){
                    printf("\n \x1b[31mAnime nao encontrado!!\x1b[0m");
                }
                ordenarPorNome(animes, quantidade);
                salvar(animes, tam, quantidade);
            break;
            }
            else{
                printf("\n Nao ha animes para serem excluidos!");
            }
        }
        case 5:
            limparTela();
            printf("\n-----------------------------------------------Excluir---------------------------------------------------------\n");
            excluir(animes, &quantidade);
            ordenarPorNome(animes, quantidade);
            salvar(animes, tam, quantidade);
            break;

        default:
            limparTela();
            printf("\x1b[31mOpcao invalida!!\x1b[0m\n");
            break;
        }

        printf("\n\n=================================================== Menu Animes ========================================================");
        printf("\n 1-Adicionar\n 2-Listar\n 3-Buscar\n 4-Alterar\n 5-Excluir\n 6-Sair\n opcao: ");
        scanf("%d", &opc);
    }
    ordenarPorNome(animes, quantidade);
    salvar(animes, tam, quantidade);
    free(animes);

    return 0;
}