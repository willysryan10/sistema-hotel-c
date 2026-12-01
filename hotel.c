/*
 * Integrantes do grupo:
 * Ryan Willys de Amorim Gomes
 * José Vicor Alencar
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define ANDARES 3
#define QUARTOS 4
#define MAX_HOSPEDES 30
#define TAM_NOME 60
#define TAM_CPF 20
#define TAM_FONE 20
#define TAM_LINHA 100

struct Hospede {
    int codigo;
    char nome[TAM_NOME];
    char cpf[TAM_CPF];
    char telefone[TAM_FONE];
};

struct Hospede hospedes[MAX_HOSPEDES];
int qtdHospedes = 0;

int tipo[ANDARES][QUARTOS] = {{1, 1, 2, 2}, {2, 3, 3, 1}, {3, 2, 1, 3}};
int ocupado[ANDARES][QUARTOS];
int codHospede[ANDARES][QUARTOS];
int diarias[ANDARES][QUARTOS];
double valor[ANDARES][QUARTOS];

int preco[4] = {0, 100, 150, 250};
char nomeTipo[4][12] = {"", "Simples", "Duplo", "Luxo"};

int totalReservas = 0;
int totalFinalizadas = 0;
int reservasPorTipo[4];
double arrecadado = 0.0;

void cadastrarHospede(void)
{
    char linha[TAM_LINHA];
    int codigo, i, achou;

    if (qtdHospedes >= MAX_HOSPEDES) {
        printf("\nLimite de hospedes atingido.\n");
        return;
    }

    printf("\n--- Cadastro de hospede ---\n");
    printf("Codigo: ");
    fgets(linha, sizeof(linha), stdin);
    linha[strcspn(linha, "\n")] = '\0';
    codigo = atoi(linha);

    if (codigo <= 0) {
        printf("Codigo invalido.\n");
        return;
    }

    achou = 0;
    for (i = 0; i < qtdHospedes; i++) {
        if (hospedes[i].codigo == codigo) {
            achou = 1;
        }
    }

    if (achou) {
        printf("Ja existe hospede com esse codigo.\n");
        return;
    }

    printf("Nome completo: ");
    fgets(hospedes[qtdHospedes].nome, TAM_NOME, stdin);
    hospedes[qtdHospedes].nome[strcspn(hospedes[qtdHospedes].nome, "\n")] = '\0';

    printf("CPF ou identificador: ");
    fgets(hospedes[qtdHospedes].cpf, TAM_CPF, stdin);
    hospedes[qtdHospedes].cpf[strcspn(hospedes[qtdHospedes].cpf, "\n")] = '\0';

    printf("Telefone: ");
    fgets(hospedes[qtdHospedes].telefone, TAM_FONE, stdin);
    hospedes[qtdHospedes].telefone[strcspn(hospedes[qtdHospedes].telefone, "\n")] = '\0';

    if (hospedes[qtdHospedes].nome[0] == '\0' || hospedes[qtdHospedes].cpf[0] == '\0') {
        printf("Dados incompletos. Cadastro nao realizado.\n");
        return;
    }

    hospedes[qtdHospedes].codigo = codigo;
    qtdHospedes++;
    printf("Hospede cadastrado com sucesso.\n");
}

void consultarQuartos(void)
{
    int a, q, num, ocupados = 0, livres = 0;

    printf("\n--- Situacao dos quartos ---\n");
    printf("Quarto  Andar  Tipo        Diaria     Situacao\n");

    for (a = 0; a < ANDARES; a++) {
        for (q = 0; q < QUARTOS; q++) {
            num = (a + 1) * 100 + (q + 1);
            printf("%-8d %-6d %-11s R$ %6.2f  %s\n",
                   num, a + 1, nomeTipo[tipo[a][q]],
                   (double)preco[tipo[a][q]],
                   ocupado[a][q] ? "Ocupado" : "Disponivel");

            if (ocupado[a][q]) {
                ocupados++;
            } else {
                livres++;
            }
        }
    }

    printf("Total de quartos: %d | Ocupados: %d | Disponiveis: %d\n",
           ANDARES * QUARTOS, ocupados, livres);
}

void fazerReserva(void)
{
    char linha[TAM_LINHA];
    int codigo, i, pos = -1, a, q, num, dias, livres = 0;

    if (qtdHospedes == 0) {
        printf("\nCadastre um hospede primeiro.\n");
        return;
    }

    printf("\nCodigo do hospede: ");
    fgets(linha, sizeof(linha), stdin);
    linha[strcspn(linha, "\n")] = '\0';
    codigo = atoi(linha);

    for (i = 0; i < qtdHospedes; i++) {
        if (hospedes[i].codigo == codigo) {
            pos = i;
        }
    }

    if (pos == -1) {
        printf("Hospede nao encontrado.\n");
        return;
    }

    printf("\nQuartos disponiveis:\n");
    for (a = 0; a < ANDARES; a++) {
        for (q = 0; q < QUARTOS; q++) {
            if (!ocupado[a][q]) {
                num = (a + 1) * 100 + (q + 1);
                printf("Quarto %d | %s | R$ %.2f\n", num,
                       nomeTipo[tipo[a][q]], (double)preco[tipo[a][q]]);
                livres++;
            }
        }
    }

    if (livres == 0) {
        printf("Nao ha quartos disponiveis.\n");
        return;
    }

    printf("Numero do quarto escolhido: ");
    fgets(linha, sizeof(linha), stdin);
    linha[strcspn(linha, "\n")] = '\0';
    num = atoi(linha);

    a = num / 100 - 1;
    q = num % 100 - 1;

    if (a < 0 || a >= ANDARES || q < 0 || q >= QUARTOS) {
        printf("Quarto inexistente.\n");
        return;
    }

    if (ocupado[a][q]) {
        printf("Quarto ocupado. Reserva nao realizada.\n");
        return;
    }

    printf("Quantidade de diarias: ");
    fgets(linha, sizeof(linha), stdin);
    linha[strcspn(linha, "\n")] = '\0';
    dias = atoi(linha);

    if (dias <= 0) {
        printf("Quantidade de diarias invalida.\n");
        return;
    }

    ocupado[a][q] = 1;
    codHospede[a][q] = codigo;
    diarias[a][q] = dias;
    valor[a][q] = dias * preco[tipo[a][q]];
    totalReservas++;
    reservasPorTipo[tipo[a][q]]++;

    printf("Reserva confirmada.\n");
    printf("Hospede: %s | Quarto: %d | Diarias: %d | Total: R$ %.2f\n",
           hospedes[pos].nome, num, dias, valor[a][q]);
}

void checkoutEConsulta(void)
{
    char linha[TAM_LINHA];
    int op, a, q, num, i, pos = -1;

    printf("\n1 - Registrar checkout\n2 - Consultar hospedagem\nOpcao: ");
    fgets(linha, sizeof(linha), stdin);
    linha[strcspn(linha, "\n")] = '\0';
    op = atoi(linha);

    if (op != 1 && op != 2) {
        printf("Opcao invalida.\n");
        return;
    }

    printf("Numero do quarto: ");
    fgets(linha, sizeof(linha), stdin);
    linha[strcspn(linha, "\n")] = '\0';
    num = atoi(linha);

    a = num / 100 - 1;
    q = num % 100 - 1;

    if (a < 0 || a >= ANDARES || q < 0 || q >= QUARTOS) {
        printf("Quarto inexistente.\n");
        return;
    }

    if (!ocupado[a][q]) {
        printf("Quarto livre. Nao ha hospedagem ativa.\n");
        return;
    }

    for (i = 0; i < qtdHospedes; i++) {
        if (hospedes[i].codigo == codHospede[a][q]) {
            pos = i;
        }
    }

    printf("\nHospede: %s\n", pos != -1 ? hospedes[pos].nome : "Nao encontrado");
    printf("Quarto: %d | Andar: %d\n", num, a + 1);
    printf("Tipo: %s\n", nomeTipo[tipo[a][q]]);
    printf("Diarias: %d\n", diarias[a][q]);
    printf("Valor calculado: R$ %.2f\n", valor[a][q]);

    if (op == 1) {
        arrecadado += valor[a][q];
        totalFinalizadas++;
        ocupado[a][q] = 0;
        codHospede[a][q] = 0;
        diarias[a][q] = 0;
        valor[a][q] = 0.0;
        printf("Checkout realizado. Quarto liberado.\n");
    }
}

void relatorio(void)
{
    int a, q, i, ocupados = 0, livres = 0, melhor = 1;

    for (a = 0; a < ANDARES; a++) {
        for (q = 0; q < QUARTOS; q++) {
            if (ocupado[a][q]) {
                ocupados++;
            } else {
                livres++;
            }
        }
    }

    printf("\n=== Relatorio do hotel ===\n");
    printf("Quartos cadastrados: %d\n", ANDARES * QUARTOS);
    printf("Quartos ocupados: %d\n", ocupados);
    printf("Quartos disponiveis: %d\n", livres);
    printf("Reservas realizadas: %d\n", totalReservas);
    printf("Hospedagens finalizadas: %d\n", totalFinalizadas);
    printf("Valor total arrecadado: R$ %.2f\n", arrecadado);

    if (totalReservas == 0) {
        printf("Tipo mais reservado: nenhuma reserva realizada.\n");
    } else {
        for (i = 2; i <= 3; i++) {
            if (reservasPorTipo[i] > reservasPorTipo[melhor]) {
                melhor = i;
            }
        }
        printf("Tipo mais reservado: %s (%d reservas)\n",
               nomeTipo[melhor], reservasPorTipo[melhor]);
    }
}

int main(void)
{
    char linha[TAM_LINHA];
    int op;

    do {
        printf("\n===== SISTEMA DO HOTEL =====\n");
        printf("1 - Cadastrar hospede\n");
        printf("2 - Consultar quartos\n");
        printf("3 - Realizar reserva\n");
        printf("4 - Checkout / consultar hospedagem\n");
        printf("5 - Gerar relatorio\n");
        printf("6 - Sair\n");
        printf("Opcao: ");

        fgets(linha, sizeof(linha), stdin);
        linha[strcspn(linha, "\n")] = '\0';
        op = atoi(linha);

        switch (op) {
            case 1: cadastrarHospede(); break;
            case 2: consultarQuartos(); break;
            case 3: fazerReserva(); break;
            case 4: checkoutEConsulta(); break;
            case 5: relatorio(); break;
            case 6: printf("Encerrando o sistema.\n"); break;
            default: printf("Opcao invalida.\n");
        }
    } while (op != 6);

    return 0;
}
