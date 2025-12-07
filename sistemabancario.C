#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Conta {
    int numero;
    char nome[50];
    float saldo;
};

int existeConta(int numero) {
    FILE *f = fopen("contas.dat", "rb");
    struct Conta c;

    if (!f) return 0;

    while (fread(&c, sizeof(struct Conta), 1, f) == 1) {
        if (c.numero == numero) {
            fclose(f);
            return 1;
        }
    }

    fclose(f);
    return 0;
}

struct Conta lerConta(int numero) {
    FILE *f = fopen("contas.dat", "rb");
    struct Conta c;

    if (!f) {
        c.numero = -1;
        return c;
    }

    while (fread(&c, sizeof(struct Conta), 1, f) == 1) {
        if (c.numero == numero) {
            fclose(f);
            return c;
        }
    }

    fclose(f);
    c.numero = -1;
    return c;
}

void atualizarConta(struct Conta contaEditada) {
    FILE *f = fopen("contas.dat", "rb+");
    struct Conta aux;

    if (!f) return;

    while (fread(&aux, sizeof(struct Conta), 1, f) == 1) {
        if (aux.numero == contaEditada.numero) {
            fseek(f, -sizeof(struct Conta), SEEK_CUR);
            fwrite(&contaEditada, sizeof(struct Conta), 1, f);
            break;
        }
    }

    fclose(f);
}

void criarConta() {
    FILE *f = fopen("contas.dat", "ab+");
    struct Conta nova;

    printf("Nome do titular: ");
    fgets(nova.nome, 50, stdin);
    nova.nome[strcspn(nova.nome, "\n")] = 0;

    fseek(f, 0, SEEK_END);
    long tamanho = ftell(f);
    nova.numero = tamanho / sizeof(struct Conta) + 1;

    nova.saldo = 0;

    fwrite(&nova, sizeof(struct Conta), 1, f);
    fclose(f);

    printf("Conta criada com sucesso! Numero: %d\n", nova.numero);
}

void extrato() {
    int num;

    printf("Numero da conta: ");
    scanf("%d", &num);

    struct Conta c = lerConta(num);

    if (c.numero == -1) {
        printf("Conta nao encontrada!\n");
        return;
    }

    printf("\nTitular: %s\n", c.nome);
    printf("Conta: %d\n", c.numero);
    printf("Saldo: R$ %.2f\n", c.saldo);
}

void deposito() {
    int num;
    float valor;

    printf("Numero da conta: ");
    scanf("%d", &num);

    struct Conta c = lerConta(num);

    if (c.numero == -1) {
        printf("Conta nao encontrada!\n");
        return;
    }

    printf("Valor: ");
    scanf("%f", &valor);

    if (valor <= 0) {
        printf("Valor invalido!\n");
        return;
    }

    c.saldo += valor;
    atualizarConta(c);

    printf("Deposito realizado com sucesso!\n");
}

void saque() {
    int num;
    float valor;

    printf("Numero da conta: ");
    scanf("%d", &num);

    struct Conta c = lerConta(num);

    if (c.numero == -1) {
        printf("Conta nao encontrada!\n");
        return;
    }

    printf("Valor: ");
    scanf("%f", &valor);

    if (valor <= 0 || valor > c.saldo) {
        printf("Valor invalido ou saldo insuficiente!\n");
        return;
    }

    c.saldo -= valor;
    atualizarConta(c);

    printf("Saque realizado com sucesso!\n");
}

void transferencia() {
    int origem, destino;
    float valor;

    printf("Conta origem: ");
    scanf("%d", &origem);
    printf("Conta destino: ");
    scanf("%d", &destino);
    printf("Valor: ");
    scanf("%f", &valor);

    struct Conta c1 = lerConta(origem);
    struct Conta c2 = lerConta(destino);

    if (c1.numero == -1 || c2.numero == -1) {
        printf("Conta nao encontrada!\n");
        return;
    }

    if (valor <= 0 || valor > c1.saldo) {
        printf("Valor invalido ou saldo insuficiente!\n");
        return;
    }

    c1.saldo -= valor;
    c2.saldo += valor;

    atualizarConta(c1);
    atualizarConta(c2);

    printf("Transferencia realizada!\n");
}

void listarContas() {
    char senha[20];

    printf("Senha admin: ");
    scanf("%s", senha);

    if (strcmp(senha, "2468") != 0) {
        printf("Senha incorreta!\n");
        return;
    }

    FILE *f = fopen("contas.dat", "rb");
    struct Conta c;

    if (!f) {
        printf("Nenhuma conta cadastrada.\n");
        return;
    }

    printf("\n--- CONTAS CADASTRADAS ---\n");

    while (fread(&c, sizeof(struct Conta), 1, f) == 1) {
        printf("Conta: %d | Titular: %s | Saldo: R$ %.2f\n",
               c.numero, c.nome, c.saldo);
    }

    fclose(f);
}

int main() {
    int opcao;

    do {
        printf("\n--- SISTEMA BANCARIO ---\n");
        printf("1. Criar conta\n");
        printf("2. Extrato\n");
        printf("3. Deposito\n");
        printf("4. Saque\n");
        printf("5. Transferencia\n");
        printf("6. Listar contas\n");
        printf("7. Sair\n");
        printf(">> ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1: criarConta(); break;
            case 2: extrato(); break;
            case 3: deposito(); break;
            case 4: saque(); break;
            case 5: transferencia(); break;
            case 6: listarContas(); break;
            case 7: break;
            default: printf("Opcao invalida!\n");
        }

    } while (opcao != 7);

    return 0;
}
