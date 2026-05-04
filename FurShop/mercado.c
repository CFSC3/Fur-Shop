#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <windows.h>

//Informações do produto
typedef struct {
    int codigo;
    char nome[30];
    float preco;
} Produto;

//Informações no carrinho
typedef struct {
    Produto produto;
    int quantidade;
} Carrinho;

void infotProduto(Produto prod);
void menu();
void cadastrarProduto();
void listarProdutos();
void comprarProduto();
void visualizarCarrinho();
Produto pegarProdutoPorCodigo(int codigo);
int * temNoCarrinho(int codigo);
void fecharPedido();


static int contador_produto = 0;
static int contador_carrinho = 0;
static Carrinho carrinho[50];
static Produto produtos[50];

int main(){
    SetConsoleOutputCP(CP_UTF8);
    menu();
    return 0;
}

void infotProduto(Produto prod){ //Imprimir as informações do produto.
    printf("Código: %d \nNome: %s \nPreço: %.2f\n", prod.codigo, strtok(prod.nome, "\n"), prod.preco);
};

void menu(){//Menu inicial da aplicação.

    printf("===============================\n");
    printf("========\033[1;33m Bem-Vindo(a) \033[0m=========\n");
    printf("==========\033[1;33m Fur Shop \033[0m===========\n");
    printf("===============================\n\n");

    printf(" ============================\n");
    printf("|\033[1;36mSelecione uma opção abaixo: \033[0m|\n");
    printf("|\033[1;36m1 - Cadastrar produto       \033[0m|\n");
    printf("|\033[1;36m2 - Listar produtos         \033[0m|\n");
    printf("|\033[1;36m3 - Comprar produto         \033[0m|\n");
    printf("|\033[1;36m4 - Visualizar carrinho     \033[0m|\n");
    printf("|\033[1;36m5 - Fechar pedido           \033[0m|\n");
    printf("|\033[1;36m6 - Sair do sistema         \033[0m|\n");
    printf(" ============================\n\n");

    //O usuário escolhe alguma das opções.
    printf("Opção: ");
    int opcao;
    scanf("%d", &opcao);
    getchar();

    //Verificar e iniciar a escolha do usuário.
    switch (opcao){
        case 1:
        cadastrarProduto();
        break;

        case 2:
        listarProdutos();
        break;

        case 3:
        comprarProduto();
        break;

        case 4:
        visualizarCarrinho();
        break;

        case 5:
        fecharPedido();
        break;

        case 6:
        printf("Volte sempre!");
        Sleep(2000); //tempo de resposta do programa em 2 segundos
        exit(0);

        default:
        printf("Opção inválida.");
        Sleep(2000); //tempo de resposta do programa em 2 segundos
        menu();
        break;
    }

};

void cadastrarProduto(){//Cadastro de produtos no sistema.

    printf(" =====================\n");
    printf("|\033[1;32m Cadastro de produto \033[0m|\n");
    printf(" =====================\n\n");

    printf("Informe o nome do produto: ");
    fgets(produtos[contador_produto].nome, 30, stdin);

    printf("Informe o preço do produto: ");
    scanf("%f", &produtos[contador_produto].preco);

    printf("O produto %s foi cadastrado com sucesso.\n\n", strtok(produtos[contador_produto].nome, "\n"));

    produtos[contador_produto].codigo = (contador_produto + 1);

    contador_produto++;

    Sleep(2000);
    menu();
};

void listarProdutos(){//Listar os produtos cadastrados no sistema.

    if(contador_produto > 0){
    printf(" ======================\n");
    printf("|\033[1;32m Listagem de produtos \033[0m|\n");
    printf(" ======================\n\n");

    for(int i = 0; i < contador_produto; i++){ //Percorre a lista de produtos pelo código
        infotProduto(produtos[i]);
        printf("-----------------------\n");
        Sleep(1000); //tempo de resposta do programa em 1 segundo
    };

    }else{
        printf("Não temos produtos cadastrados.\n\n");
        Sleep(2000);
        menu();
    };

    menu();
};

void comprarProduto(){//Escolher no produto e adicionar ao carrinho
    if(contador_produto > 0){
        printf("Informe o código do produto que deseja adicionar ao carrinho.\n\n");

        printf("==========\033[1;34m Produtos Disponíveis \033[0m==========\n\n");
        for(int i = 0; i<contador_produto; i++){
            infotProduto(produtos[i]);
            printf("------------------------------------------\n");
            Sleep(1000);
        };

        printf("Código: ");
        int codigo;
        scanf("%d", &codigo);
        getchar();

        int tem_mercado = 0; //Informar ao usuário se tem o produto no mercado com o código informado
        for(int i = 0; i < contador_produto; i++){
            if(produtos[i].codigo == codigo){
                tem_mercado = 1;

                if(contador_carrinho > 0){
                    int * retorno = temNoCarrinho(codigo);

                    if(retorno[0] == 1){
                        carrinho[retorno[1]].quantidade++;
                        printf("Aumentei a quantidade do produto %s que já existente no carrinho.\n\n", strtok(carrinho[retorno[1]].produto.nome, "\n"));
                        Sleep(2000);
                        menu();
                    }else{
                        Produto p = pegarProdutoPorCodigo(codigo);
                        carrinho[contador_carrinho].produto = p;
                        carrinho[contador_carrinho].quantidade = 1;
                        contador_carrinho++;
                        printf("O produto %s foi adicionado ao carrinho.\n\n", strtok(p.nome, "\n"));
                        Sleep(2000);
                        menu();
                    };
                }else{
                    Produto p = pegarProdutoPorCodigo(codigo);
                    carrinho[contador_carrinho].produto = p;
                    carrinho[contador_carrinho].quantidade = 1;
                    contador_carrinho++;
                    printf("O produto %s foi adicionado ao carrinho.\n\n", strtok(p.nome, "\n"));
                    Sleep(2000);
                    menu();
                };
            };
        };

        if(tem_mercado < 1){
            printf("Não foi encontrado o produto com o código %d.\n\n", codigo);
            Sleep(2000);
            menu();
        };

    }else{
        printf("\033[1;31mAinda não existem produtos para vender.\033[0m\n\n");
        Sleep(2000);
        menu();
    };
}

void visualizarCarrinho(){//Visualizar os produtos que estão no carrinho.

    if(contador_carrinho > 0){
    printf(" ======================\n");
    printf("|\033[1;32m Produtos do Carrinho \033[0m|\n");
    printf(" ======================\n\n");

    for(int i = 0; i < contador_carrinho; i++){ //Percorre a lista de produtos no carrinho pelo código
        infotProduto(carrinho[i].produto);
        printf("Quantidade: %d\n", carrinho[i].quantidade);
        printf("-----------------------\n");
        Sleep(1000); //tempo de resposta do programa em 1 segundo
    };

    }else{
        printf("Não temos ainda produtos no carinho.\n\n");
        Sleep(2000);
        menu();
    };
    menu();
};

Produto pegarProdutoPorCodigo(int codigo){//Pegar as informações do produto por código.
    Produto p;
    for (int i = 0; i < contador_produto; i++){
        if(produtos[i].codigo == codigo){
            p = produtos[i];
        };
    };
    return p;
};

int * temNoCarrinho(int codigo){//Verificar se o produto ja tem no carrinho para apenas modificar a quantidade do mesmo produto.
    int static retorno[] = {0,0};
    for (int i = 0; i < contador_carrinho; i++){
        if(carrinho[i].produto.codigo == codigo){
            retorno[0] = 1; //tem o produto com este código no carrinho
            retorno[1] = i; //o índice do produto no carrinho
        };
    };
    return retorno;
};

void fecharPedido(){//Finalizar a compra no carrinho e calcula o total dos pedidos.
    if (contador_carrinho > 0){
        float valorTotal = 0.0;

        printf(" ======================\n");
        printf("|\033[1;32m Produtos do Carrinho \033[0m|\n");
        printf(" ======================\n\n");

        for(int i = 0; i<contador_carrinho; i++){
            Produto p = carrinho[i].produto;
            int quantidade = carrinho[i].quantidade;
            valorTotal += p.preco * quantidade;
            infotProduto(p);
            printf("Quantidade: %d\n", quantidade);
            printf("-----------------------\n");
            Sleep(1000);
        };

        printf("O valor total da compra: %.2f\n\n", valorTotal);

        //Limpar o carrinho
        contador_carrinho = 0;

        printf(" =======================\n");
        printf("|\033[1;32m Obrigado pela compra. \033[0m|\n");
        printf(" =======================\n\n");
        Sleep(5000);
        menu();

    }else{
        printf("Você não tem nenhum produto no carrinho ainda.\n\n");
        Sleep(3000);
        menu();
    };
    
};