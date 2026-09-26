#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <time.h>

// Criando o modelo da array
struct data{
    char nome[20];
    int freteP;
    int freteAdicional;
};
// Estruturando variáveis na função ExibirResumo
typedef struct{
    char nameProdut[100];
    int cod_produt;
    int cod_regiao;
    float valorProdut;
    int pesoProdut;

} DataResumo;

// Criando uma array de todas as regiões
struct data AllRegiao[4] = {
    {.nome = "Sul", .freteP = 30, .freteAdicional = 50},
    {.nome = "Sudeste", .freteP = 25, .freteAdicional = 45},
    {.nome = "Norte", .freteP = 35, .freteAdicional = 55},
    {.nome = "Nordeste", .freteP = 40, .freteAdicional = 60}};

// Tamanho real da array
int RegialLength = sizeof(AllRegiao) / sizeof(AllRegiao[0]);

// Função para calcular o frete
float calcularFrete(int Cod_Regiao, int peso){
    // Verificando se o código da região é inferior ao tamanho da array e verificando se ele é menor que 0
    if (Cod_Regiao < 1 || Cod_Regiao > RegialLength){
        return -1;
    };
    // Ajustando, pois será 1 a 4.
    int index = Cod_Regiao - 1;

    // Se for maior que 2 soma o frete padrão + o adicional
    if (peso > 2){
        return AllRegiao[index].freteP + AllRegiao[index].freteAdicional;
    };
    // Se for menor ou igual a 2 ele retorna o frete padrão
    return AllRegiao[index].freteP;
}

// Funão que exibe o resumo
void ExibirResumo(DataResumo Resumo){
    float Frete = calcularFrete(Resumo.cod_regiao, Resumo.pesoProdut);
    float ValorTotal = Resumo.valorProdut + Frete;

    // Verificando se existe erro;
    if (Frete == -1){
        printf("Essa região não existe.");
        return;
    };

    // Time -|

    time_t tempo_da_compra;
    // pegando o horario atual do sistema
    time(&tempo_da_compra);
    // Criando uma strutura para armazenar a data/hora
    struct tm *data_atual = localtime(&tempo_da_compra);

    // Ajustando, pois será 1 a 4.
    int index = Resumo.cod_regiao - 1;

    printf("\n========== RESUMO DO PEDIDO ==========\n");

    printf("Codigo do produto: %d\n", Resumo.cod_produt);
    printf("Nome do produto: %s\n", Resumo.nameProdut);
    printf("Peso total da compra: %d kg\n", Resumo.pesoProdut);
    printf("Preco do produto: R$ %.2f\n", Resumo.valorProdut);
    printf("Local de entrega: %s\n", AllRegiao[index].nome);
    printf("Valor do frete: R$ %.2f\n", Frete);
    printf("--------------------------------------\n");
    printf("Valor total do pedido: R$ %.2f\n", ValorTotal);
    printf("--------------------------------------\n");
    printf("Data da compra: %02d/%02d/%04d\n",
           data_atual->tm_mday,
           data_atual->tm_mon + 1,
           data_atual->tm_year + 1900);

    printf("Hora da compra: %02d:%02d:%02d\n",
           data_atual->tm_hour,
           data_atual->tm_min,
           data_atual->tm_sec);

    // Calcula o tempo de amanhã (Dia posterior);
    time_t tempo_entrega = tempo_da_compra + 86400;
    struct tm *data_entrega = localtime(&tempo_entrega);

    printf("Data prevista de entrega: %02d/%02d/%04d\n",
           data_entrega->tm_mday,
           data_entrega->tm_mon + 1,
           data_entrega->tm_year + 1900);

    printf("======================================\n");
    printf("\nPedido calculado com sucesso!\n");
}

// Função principal
void main(){

    // liberando os acentos no terminal
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    // Mensagem inicial
    printf("==================================================\n");
    printf("Olá! Seja bem-vindo.\n");
    printf("==================================================\n");
    printf("Este sistema foi criado para a matéria: Bases de Programação\n");
    printf("==================================================\n");
    printf("Professor: Kilmer Pereira Boente\n");
    printf("Alunos: Gabriel Gomes, Bruno, Nichollas, Rafael e Matheus\n");
    printf("==================================================\n");

    // Libera o sistema ao clicar em qualquer tecla
    system("pause");

    int Cod_Regiao, Peso, Cod_Produt;
    float Preco_Produt;
    char NameProdut[100];

    // Name
    printf("Digite o nome do produto: ");
    scanf("%99s", NameProdut);
    // Valor
    printf("Digite o valor do produto: ");
    scanf("%f", &Preco_Produt);
    // Codigo
    printf("Digite o código do produto: ");
    scanf("%d", &Cod_Produt);
    // Peso
    printf("Qual é o peso do produto?: ");
    scanf("%d", &Peso);
    // Região
    printf("Escolha uma região para entrar o produto \n");
    printf("1 - Sul \n");
    printf("2 - Suldeste \n");
    printf("3 - Norte \n");
    printf("4 - Nordeste \n");
    printf("Eu escolho: ");
    scanf("%d", &Cod_Regiao);

    // Chamando o DataResumo
    DataResumo DataProdut;

    // Inserindo os dados
    DataProdut.cod_produt = Cod_Produt;
    strcpy(DataProdut.nameProdut, NameProdut);
    DataProdut.valorProdut = Preco_Produt;
    DataProdut.pesoProdut = Peso;
    DataProdut.cod_regiao = Cod_Regiao;

    // Enviando para função.
    ExibirResumo(DataProdut);
}
