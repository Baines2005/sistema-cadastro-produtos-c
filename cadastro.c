#include <stdio.h>

int main() {

    // Estrutura que armazena os dados de cada produto
    struct Produto {
        int id;
        char nome[50];
        float preco;
        int quantidade;
    };

    // Vetor com capacidade para 10 produtos
    struct Produto produtos[10];

    int totalProdutos = 0;
    int proximoId = 1;
    int opcao = -1;
    int i;
    int j;
    int idBusca;
    int encontrado;
    int leitura;
    int caractere;
    int confirmar;
    float valorEstoque;
    float valorTotalEstoque;

    // Mantém o programa aberto até o usuário escolher sair
    do {

        printf("\n========================================\n");
        printf("       CADASTRO DE PRODUTOS\n");
        printf("========================================\n");
        printf("1 - Cadastrar um produto\n");
        printf("2 - Listar todos os produtos\n");
        printf("3 - Buscar um produto pelo ID\n");
        printf("4 - Atualizar um produto\n");
        printf("5 - Remover um produto\n");
        printf("0 - Sair do sistema\n");
        printf("========================================\n");
        printf("Escolha uma opcao: ");

        leitura = scanf("%d", &opcao);

        // Limpa os caracteres restantes da entrada
        while ((caractere = getchar()) != '\n' && caractere != EOF) {
        }

        if (leitura != 1) {
            printf("\nEntrada invalida. Digite apenas numeros.\n");
            opcao = -1;
        }

        switch (opcao) {

            // CADASTRAR
            case 1:

                if (totalProdutos >= 10) {
                    printf("\nO cadastro esta cheio.\n");
                    printf("O limite maximo de 10 produtos foi atingido.\n");
                    break;
                }

                // Permite cadastrar nomes com espaços
                do {
                    printf("\nDigite o nome do produto: ");

                    leitura = scanf(
                        " %49[^\n]",
                        produtos[totalProdutos].nome
                    );

                    while (
                        (caractere = getchar()) != '\n'
                        && caractere != EOF
                    ) {
                    }

                    if (leitura != 1) {
                        printf("Nome invalido. Tente novamente.\n");
                    }

                } while (leitura != 1);

                do {
                    printf("Digite o preco do produto: R$ ");

                    leitura = scanf(
                        "%f",
                        &produtos[totalProdutos].preco
                    );

                    while (
                        (caractere = getchar()) != '\n'
                        && caractere != EOF
                    ) {
                    }

                    if (leitura != 1) {
                        printf(
                            "Preco invalido. Digite um valor numerico.\n"
                        );

                        produtos[totalProdutos].preco = -1;

                    } else if (
                        produtos[totalProdutos].preco <= 0
                    ) {
                        printf(
                            "O preco precisa ser maior que zero.\n"
                        );
                    }

                } while (
                    produtos[totalProdutos].preco <= 0
                );

                do {
                    printf("Digite a quantidade em estoque: ");

                    leitura = scanf(
                        "%d",
                        &produtos[totalProdutos].quantidade
                    );

                    while (
                        (caractere = getchar()) != '\n'
                        && caractere != EOF
                    ) {
                    }

                    if (leitura != 1) {
                        printf(
                            "Quantidade invalida. Digite um numero inteiro.\n"
                        );

                        produtos[totalProdutos].quantidade = -1;

                    } else if (
                        produtos[totalProdutos].quantidade < 0
                    ) {
                        printf(
                            "A quantidade nao pode ser negativa.\n"
                        );
                    }

                } while (
                    produtos[totalProdutos].quantidade < 0
                );

                // O ID só é gerado depois que os dados são validados
                produtos[totalProdutos].id = proximoId;
                proximoId++;

                valorEstoque =
                    produtos[totalProdutos].preco
                    * produtos[totalProdutos].quantidade;

                printf("\nProduto cadastrado com sucesso!\n");
                printf(
                    "ID gerado automaticamente: %d\n",
                    produtos[totalProdutos].id
                );
                printf(
                    "Valor do produto em estoque: R$ %.2f\n",
                    valorEstoque
                );

                totalProdutos++;

                break;

            // LISTAR
            case 2:

                if (totalProdutos == 0) {
                    printf(
                        "\nAinda nao existem produtos cadastrados.\n"
                    );
                    break;
                }

                printf("\n========================================\n");
                printf("          PRODUTOS CADASTRADOS\n");
                printf("========================================\n");

                valorTotalEstoque = 0;

                for (i = 0; i < totalProdutos; i++) {

                    valorEstoque =
                        produtos[i].preco
                        * produtos[i].quantidade;

                    valorTotalEstoque += valorEstoque;

                    printf("\nProduto %d\n", i + 1);
                    printf("----------------------------------------\n");
                    printf("ID: %d\n", produtos[i].id);
                    printf("Nome: %s\n", produtos[i].nome);
                    printf(
                        "Preco unitario: R$ %.2f\n",
                        produtos[i].preco
                    );
                    printf(
                        "Quantidade em estoque: %d\n",
                        produtos[i].quantidade
                    );
                    printf(
                        "Valor em estoque: R$ %.2f\n",
                        valorEstoque
                    );
                }

                printf("\n========================================\n");
                printf(
                    "Total de produtos cadastrados: %d\n",
                    totalProdutos
                );
                printf(
                    "Valor total do estoque: R$ %.2f\n",
                    valorTotalEstoque
                );

                break;

            // BUSCAR
            case 3:

                if (totalProdutos == 0) {
                    printf(
                        "\nAinda nao existem produtos cadastrados.\n"
                    );
                    break;
                }

                printf(
                    "\nDigite o ID do produto que deseja buscar: "
                );

                leitura = scanf("%d", &idBusca);

                while (
                    (caractere = getchar()) != '\n'
                    && caractere != EOF
                ) {
                }

                if (leitura != 1 || idBusca <= 0) {
                    printf("\nID invalido.\n");
                    break;
                }

                // -1 indica que nenhum produto foi encontrado
                encontrado = -1;

                for (i = 0; i < totalProdutos; i++) {
                    if (produtos[i].id == idBusca) {
                        encontrado = i;
                        break;
                    }
                }

                if (encontrado == -1) {
                    printf(
                        "\nNao encontramos nenhum produto com esse ID.\n"
                    );

                } else {

                    valorEstoque =
                        produtos[encontrado].preco
                        * produtos[encontrado].quantidade;

                    printf("\n========================================\n");
                    printf("           PRODUTO ENCONTRADO\n");
                    printf("========================================\n");
                    printf(
                        "ID: %d\n",
                        produtos[encontrado].id
                    );
                    printf(
                        "Nome: %s\n",
                        produtos[encontrado].nome
                    );
                    printf(
                        "Preco unitario: R$ %.2f\n",
                        produtos[encontrado].preco
                    );
                    printf(
                        "Quantidade em estoque: %d\n",
                        produtos[encontrado].quantidade
                    );
                    printf(
                        "Valor em estoque: R$ %.2f\n",
                        valorEstoque
                    );
                }

                break;

            // ATUALIZAR
            case 4:

                if (totalProdutos == 0) {
                    printf(
                        "\nAinda nao existem produtos cadastrados.\n"
                    );
                    break;
                }

                printf(
                    "\nDigite o ID do produto que deseja atualizar: "
                );

                leitura = scanf("%d", &idBusca);

                while (
                    (caractere = getchar()) != '\n'
                    && caractere != EOF
                ) {
                }

                if (leitura != 1 || idBusca <= 0) {
                    printf("\nID invalido.\n");
                    break;
                }

                encontrado = -1;

                for (i = 0; i < totalProdutos; i++) {
                    if (produtos[i].id == idBusca) {
                        encontrado = i;
                        break;
                    }
                }

                if (encontrado == -1) {
                    printf(
                        "\nNao encontramos nenhum produto com esse ID.\n"
                    );
                    break;
                }

                valorEstoque =
                    produtos[encontrado].preco
                    * produtos[encontrado].quantidade;

                // Mostra os dados antes da atualização
                printf("\n========================================\n");
                printf("             DADOS ATUAIS\n");
                printf("========================================\n");
                printf("ID: %d\n", produtos[encontrado].id);
                printf("Nome: %s\n", produtos[encontrado].nome);
                printf(
                    "Preco unitario: R$ %.2f\n",
                    produtos[encontrado].preco
                );
                printf(
                    "Quantidade em estoque: %d\n",
                    produtos[encontrado].quantidade
                );
                printf(
                    "Valor em estoque: R$ %.2f\n",
                    valorEstoque
                );

                // O ID não é alterado
                do {
                    printf("\nDigite o novo nome do produto: ");

                    leitura = scanf(
                        " %49[^\n]",
                        produtos[encontrado].nome
                    );

                    while (
                        (caractere = getchar()) != '\n'
                        && caractere != EOF
                    ) {
                    }

                    if (leitura != 1) {
                        printf(
                            "Nome invalido. Tente novamente.\n"
                        );
                    }

                } while (leitura != 1);

                do {
                    printf("Digite o novo preco: R$ ");

                    leitura = scanf(
                        "%f",
                        &produtos[encontrado].preco
                    );

                    while (
                        (caractere = getchar()) != '\n'
                        && caractere != EOF
                    ) {
                    }

                    if (leitura != 1) {
                        printf(
                            "Preco invalido. Digite um valor numerico.\n"
                        );

                        produtos[encontrado].preco = -1;

                    } else if (
                        produtos[encontrado].preco <= 0
                    ) {
                        printf(
                            "O preco precisa ser maior que zero.\n"
                        );
                    }

                } while (
                    produtos[encontrado].preco <= 0
                );

                do {
                    printf("Digite a nova quantidade em estoque: ");

                    leitura = scanf(
                        "%d",
                        &produtos[encontrado].quantidade
                    );

                    while (
                        (caractere = getchar()) != '\n'
                        && caractere != EOF
                    ) {
                    }

                    if (leitura != 1) {
                        printf(
                            "Quantidade invalida. Digite um numero inteiro.\n"
                        );

                        produtos[encontrado].quantidade = -1;

                    } else if (
                        produtos[encontrado].quantidade < 0
                    ) {
                        printf(
                            "A quantidade nao pode ser negativa.\n"
                        );
                    }

                } while (
                    produtos[encontrado].quantidade < 0
                );

                valorEstoque =
                    produtos[encontrado].preco
                    * produtos[encontrado].quantidade;

                printf("\nProduto atualizado com sucesso!\n");
                printf(
                    "Novo valor em estoque: R$ %.2f\n",
                    valorEstoque
                );

                break;

            // REMOVER
            case 5:

                if (totalProdutos == 0) {
                    printf(
                        "\nAinda nao existem produtos cadastrados.\n"
                    );
                    break;
                }

                printf(
                    "\nDigite o ID do produto que deseja remover: "
                );

                leitura = scanf("%d", &idBusca);

                while (
                    (caractere = getchar()) != '\n'
                    && caractere != EOF
                ) {
                }

                if (leitura != 1 || idBusca <= 0) {
                    printf("\nID invalido.\n");
                    break;
                }

                encontrado = -1;

                for (i = 0; i < totalProdutos; i++) {
                    if (produtos[i].id == idBusca) {
                        encontrado = i;
                        break;
                    }
                }

                if (encontrado == -1) {
                    printf(
                        "\nNao encontramos nenhum produto com esse ID.\n"
                    );
                    break;
                }

                valorEstoque =
                    produtos[encontrado].preco
                    * produtos[encontrado].quantidade;

                printf("\n========================================\n");
                printf("          PRODUTO SELECIONADO\n");
                printf("========================================\n");
                printf("ID: %d\n", produtos[encontrado].id);
                printf("Nome: %s\n", produtos[encontrado].nome);
                printf(
                    "Preco unitario: R$ %.2f\n",
                    produtos[encontrado].preco
                );
                printf(
                    "Quantidade em estoque: %d\n",
                    produtos[encontrado].quantidade
                );
                printf(
                    "Valor em estoque: R$ %.2f\n",
                    valorEstoque
                );

                // Confirma antes de remover
                do {
                    printf(
                        "\nDeseja realmente remover este produto?\n"
                    );
                    printf("1 - Sim\n");
                    printf("2 - Nao\n");
                    printf("Escolha uma opcao: ");

                    leitura = scanf("%d", &confirmar);

                    while (
                        (caractere = getchar()) != '\n'
                        && caractere != EOF
                    ) {
                    }

                    if (
                        leitura != 1
                        || (confirmar != 1 && confirmar != 2)
                    ) {
                        printf(
                            "\nOpcao invalida. Digite 1 ou 2.\n"
                        );
                        confirmar = 0;
                    }

                } while (confirmar != 1 && confirmar != 2);

                if (confirmar == 2) {
                    printf("\nRemocao cancelada.\n");
                    break;
                }

                // Desloca os produtos para não deixar espaço vazio
                for (
                    j = encontrado;
                    j < totalProdutos - 1;
                    j++
                ) {
                    produtos[j] = produtos[j + 1];
                }

                totalProdutos--;

                printf("\nProduto removido com sucesso!\n");

                break;

            case 0:

                printf("\nEncerrando o sistema...\n");
                printf("Obrigado por utilizar o programa!\n");

                break;

            default:

                printf("\nEssa opcao nao existe.\n");
                printf("Escolha uma opcao numerica entre 0 e 5.\n");
        }

    } while (opcao != 0);

    return 0;
}

