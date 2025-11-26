#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char nomeJogo[50];
    char nomeDev[50];
    int anoLancamento;
    float preco;
} Jogo;

void limpaBuffer();
int tamanho(FILE *arq);
void cadastrar(FILE *arq);
void consultar(FILE *arq);
void listarTodos(FILE *arq);
void excluir(FILE *arq);
void gerarRelatorio(FILE *arq);

int main() {
    FILE *arq;

    arq = fopen("steam_games.dat", "r+b");
    if (arq == NULL) {
        arq = fopen("steam_games.dat", "w+b");
        if (arq == NULL) {
            printf("Erro ao criar arquivo!\n");
            return 1;
        }
    }

    int opcao;

    do {
        printf("\n==============================\n");
        printf("   GERENCIADOR DE JOGOS - STEAM\n");
        printf("==============================\n");
        printf("1 - Cadastrar Jogo\n");
        printf("2 - Consultar por Código\n");
        printf("3 - Listar Todos\n");
        printf("4 - Excluir Registro\n");
        printf("5 - Mostrar quantidade\n");
        printf("6 - Gerar relatório em TXT\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        limpaBuffer();

        switch(opcao) {
            case 1: cadastrar(arq); break;
            case 2: consultar(arq); break;
            case 3: listarTodos(arq); break;
            case 4: excluir(arq); break;
            case 5:
                printf("Total de registros: %d\n", tamanho(arq));
                break;
            case 6: gerarRelatorio(arq); break;
            case 0:
                printf("Encerrando...\n");
                break;
            default:
                printf("Opção inválida!\n");
        }

    } while(opcao != 0);

    fclose(arq);
    return 0;
}

void limpaBuffer() {
    int c;
    while((c = getchar()) != '\n' && c != EOF) {}
}

int tamanho(FILE *arq) {
    fseek(arq, 0, SEEK_END);
    long bytes = ftell(arq);
    return bytes / sizeof(Jogo);
}

void cadastrar(FILE *arq) {
    Jogo j;

    printf("\n=== CADASTRAR JOGO ===\n");

    printf("Nome do jogo: ");
    fgets(j.nomeJogo, sizeof(j.nomeJogo), stdin);
    j.nomeJogo[strcspn(j.nomeJogo, "\n")] = 0;

    printf("Desenvolvedora: ");
    fgets(j.nomeDev, sizeof(j.nomeDev), stdin);
    j.nomeDev[strcspn(j.nomeDev, "\n")] = 0;

    printf("Ano de lançamento: ");
    scanf("%d", &j.anoLancamento);
    limpaBuffer();

    printf("Preço (R$): ");
    scanf("%f", &j.preco);
    limpaBuffer();

    fseek(arq, 0, SEEK_END);
    fwrite(&j, sizeof(Jogo), 1, arq);

    printf("Jogo cadastrado com sucesso!\n");
}

void consultar(FILE *arq) {
    int cod;
    Jogo j;

    printf("\nInforme o código do registro: ");
    scanf("%d", &cod);
    limpaBuffer();

    int total = tamanho(arq);

    if (cod < 0 || cod >= total) {
        printf("Código inválido! Total registros: %d\n", total);
        return;
    }

    fseek(arq, cod * sizeof(Jogo), SEEK_SET);
    fread(&j, sizeof(Jogo), 1, arq);

    printf("\n=== DADOS DO JOGO [%d] ===\n", cod);
    printf("Jogo: %s (Desenvolvedora: %s)\n", j.nomeJogo, j.nomeDev);
    printf("Ano de lançamento:  %d\n", j.anoLancamento);
    printf("Preço: R$ %.2f\n", j.preco);
}

void listarTodos(FILE *arq) {
    int total = tamanho(arq);

    if (total == 0) {
        printf("\nNenhum registro encontrado.\n");
        return;
    }

    Jogo j;
    fseek(arq, 0, SEEK_SET);

    printf("\n=== LISTA DE JOGOS ===\n");

    for (int i = 0; i < total; i++) {
        fread(&j, sizeof(Jogo), 1, arq);
        printf("[%d] Jogo: %s - Dev: %s - Ano: %d - Preço: R$ %.2f\n",
               i, j.nomeJogo, j.nomeDev, j.anoLancamento, j.preco);
    }
}

void excluir(FILE *arq) {
    int cod;
    printf("\nInforme o código do registro a excluir: ");
    scanf("%d", &cod);
    limpaBuffer();

    int total = tamanho(arq);

    if (cod < 0 || cod >= total) {
        printf("Código inválido!\n");
        return;
    }

    Jogo *vet = (Jogo*) malloc(total * sizeof(Jogo));

    fseek(arq, 0, SEEK_SET);
    fread(vet, sizeof(Jogo), total, arq);

    for (int i = cod; i < total - 1; i++) {
        vet[i] = vet[i + 1];
    }

    freopen("steam_games.dat", "w+b", arq);
    fwrite(vet, sizeof(Jogo), total - 1, arq);

    free(vet);

    printf("Registro excluído com sucesso!\n");
}

void gerarRelatorio(FILE *arq)
{
    int total = tamanho(arq);

    if (total == 0)
    {
        printf("\nNenhum registro encontrado para gerar relatório.\n");
        return;
    }

    FILE *rel = fopen("relatorio_jogos.txt", "w");
    if (rel == NULL)
    {
        printf("Erro ao criar arquivo de relatório!\n");
        return;
    }
    Jogo j;
    fseek(arq, 0, SEEK_SET);
    fprintf(rel, "=== RELATÓRIO DE JOGOS STEAM ===\n");
    for (int i = 0; i < total; i++)
    {
        fread(&j, sizeof(Jogo), 1, arq);
        fprintf(rel, "[%d] Jogo: %s - Dev: %s - Ano: %d - Preço: R$ %.2f\n",
                i, j.nomeJogo, j.nomeDev, j.anoLancamento, j.preco);
    }
    fclose(rel);
    printf("Relatório gerado com sucesso em relatorio_jogos.txt!\n");
}
