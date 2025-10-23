//War em C//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <ctype.h> // para tolower(); para new function: jogar novamente
#include <time.h>  // randon

#define MAX_EXERCITOS 5
#define TAM_STRING 20

// Estrutura do exército
struct Exercito {
    char nome_continente[15];
    char cor[10];
    int n_de_tropas;
};

// Limpa buffer do teclado
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Função para mostrar feedback do exército
void imprime_exercito(struct Exercito e) {
    printf("\n");
    printf("EXÉRCITO CADASTRADO COM SUCESSO!\n");
    printf("Continente: %s\n", e.nome_continente);
    printf("Cor: %s\n", e.cor);
    printf("Tropas: %d\n", e.n_de_tropas);
    printf("=================================\n\n");
}

// ======== MODULARIZAÇÃO ========

// Cadastrar exército
void cadastrar_exercito(struct Exercito total[], int *n_tropas_cadastrado) {
    if(*n_tropas_cadastrado < MAX_EXERCITOS) {
        printf("\n--- Cadastrar Exercitos ---\n");

        char entrada[TAM_STRING];

        // Nome
        printf("Digite o nome do seu continente, comandante (ou 'v' para voltar ao menu): ");
        fgets(total[*n_tropas_cadastrado].nome_continente,
              sizeof(total[*n_tropas_cadastrado].nome_continente), stdin);
        total[*n_tropas_cadastrado].nome_continente
              [strcspn(total[*n_tropas_cadastrado].nome_continente, "\n")] = '\0';
              
        if (tolower(total[*n_tropas_cadastrado].nome_continente[0]) == 'v' &&
            total[*n_tropas_cadastrado].nome_continente[1] == '\0')
            return; // volta pro menu imediatamente

        // Cor
        printf("Digite a cor do seu exercito escolhido, comandante (ou 'v' para voltar ao menu): ");
        fgets(total[*n_tropas_cadastrado].cor,
              sizeof(total[*n_tropas_cadastrado].cor), stdin);
        total[*n_tropas_cadastrado].cor
              [strcspn(total[*n_tropas_cadastrado].cor, "\n")] = '\0';

        if (tolower(total[*n_tropas_cadastrado].cor[0]) == 'v' &&
            total[*n_tropas_cadastrado].cor[1] == '\0')
            return; // volta pro menu imediatamente

        // Tropas
        printf("Digite a quantidade de tropas (ou 'v' para voltar): ");
        fgets(entrada, TAM_STRING, stdin);
        entrada[strcspn(entrada, "\n")] = '\0';
        if (tolower(entrada[0]) == 'v' && entrada[1] == '\0')
            return; // volta pro menu
        total[*n_tropas_cadastrado].n_de_tropas = atoi(entrada);

        // Feedback visual
        imprime_exercito(total[*n_tropas_cadastrado]);

        (*n_tropas_cadastrado)++; // Incrementa depois do feedback
    } else {
        printf("Limite de exercitos atingido!\n");
    }
}

// ~Listar exércitos~ ---> Exibição de mapa
void mostrar_mapa(struct Exercito mapamundi[], int n_tropas_cadastrado) {
    if(n_tropas_cadastrado == 0) {
        printf("\nNenhum exercito cadastrado ainda!\n");
        return;
    }

    printf("\n======================= MAPA DO MUNDO =======================\n");
    for(int i = 0; i < n_tropas_cadastrado; i++) {
        printf("%d. %s (exército %s, tropas: %d)\n",
               i+1,
               mapamundi[i].nome_continente,
               mapamundi[i].cor,
               mapamundi[i].n_de_tropas);
    }
    printf("=============================================================\n\n");


    }

// Listar tropas restantes
void listar_tropas_restantes(struct Exercito total[], int n_tropas_cadastrado) {
    printf("\n--- Lista Tropas Restantes ---\n");
    if(n_tropas_cadastrado == 0){
        printf("Nenhum exercito cadastrado ainda!\n");
    } else {
        for(int i = 0; i < n_tropas_cadastrado; i++) {
            printf("%d - Continente: %s, EXÉRCITO: %s, Tropas Restantes: %d\n", 
                   i+1, total[i].nome_continente, total[i].cor, total[i].n_de_tropas);
        }
    }
}

// Realizar ataque
void realizar_ataque(struct Exercito total[], int n_tropas_cadastrado) {
    if(n_tropas_cadastrado < 2) {
        printf("É necessário pelo menos 2 tropas para realizar um ataque!\n");
        return;
    }

    char entrada[TAM_STRING];
    int atacante, defensor;


    // atacante
    printf("Escolha o numero do exercito atacante (1 a %d) ou '9' para voltar: ", n_tropas_cadastrado);
    fgets(entrada, sizeof(entrada), stdin);
    entrada[strcspn(entrada, "\n")] = '\0';
    if (entrada[0] == '9' && entrada[1] == '\0') return;
    atacante = atoi(entrada);
    if (atacante < 1 || atacante > n_tropas_cadastrado) {
        printf("Opção inválida!\n");
        return;
    }

    // defensor
    printf("Escolha o numero do exercito defensor (1 a %d) ou '9' para voltar: ", n_tropas_cadastrado);
    fgets(entrada, sizeof(entrada), stdin);
    entrada[strcspn(entrada, "\n")] = '\0';


    if (entrada[0] == '9' && entrada[1] == '\0') return;
    defensor = atoi(entrada);
    if (defensor < 1 || defensor > n_tropas_cadastrado || defensor == atacante) {
        printf("Opção inválida!\n");
        return;
    }

     struct Exercito *A = &total[atacante - 1];   // MODIFICADO: ponteiro para atacante
    struct Exercito *D = &total[defensor - 1];   // MODIFICADO: ponteiro para defensor
    
    int tropas_atacante = A->n_de_tropas;
    int tropas_defensor = D->n_de_tropas;

    if (tropas_atacante < 2) {
        printf("Atacante precisa de pelo menos 2 tropas.\n");
        return;
    }
    ///int tropas_atacantes = total[atacante - 1].n_de_tropas;
    ///int tropas_defensoras = total[defensor - 1].n_de_tropas;

    // -------  rolagem de d6 e decisão;conserto de concorrência/rolagem múltipla de dados;+ ajuste para regras oficais -------
    int dados_atacante = (tropas_atacante >= 3) ? 3 : tropas_atacante - 1;
    int dados_defensor = (tropas_defensor >= 2) ? 2 : tropas_defensor;

     int roll_atacante[3] = {0};
    int roll_defensor[2] = {0};

    for (int i = 0; i < dados_atacante; i++)
        roll_atacante[i] = rand() % 6 + 1;
    for (int i = 0; i < dados_defensor; i++)
        roll_defensor[i] = rand() % 6 + 1;

    // Ordenar do maior para o menor (MODIFICADO)
    for (int i = 0; i < dados_atacante - 1; i++)
        for (int j = i + 1; j < dados_atacante; j++)
            if (roll_atacante[i] < roll_atacante[j]) {
                int tmp = roll_atacante[i]; roll_atacante[i] = roll_atacante[j]; roll_atacante[j] = tmp;
            }

    for (int i = 0; i < dados_defensor - 1; i++)
        for (int j = i + 1; j < dados_defensor; j++)
            if (roll_defensor[i] < roll_defensor[j]) {
                int tmp = roll_defensor[i]; roll_defensor[i] = roll_defensor[j]; roll_defensor[j] = tmp;
            }

    // ------- MODIFICADO: comparação par a par -------
    int comparacoes = (dados_atacante < dados_defensor) ? dados_atacante : dados_defensor;

    for (int i = 0; i < comparacoes; i++) {
        printf("\nRolagem: Atacante (%s) tirou %d  vs  Defensor (%s) tirou %d\n",
               A->nome_continente, roll_atacante[i], D->nome_continente, roll_defensor[i]);

        if (roll_atacante[i] > roll_defensor[i]) {
            D->n_de_tropas--;
            printf("Atacante venceu. %s perdeu 1 tropa (restam %d)\n", D->nome_continente, D->n_de_tropas);


    // se o defensor zerou ou ficou negativo: conquista
    if (D->n_de_tropas <= 0) {
        D->n_de_tropas = 1;       // território fica com 1 tropa ocupando
        A->n_de_tropas -= 1;      // atacante perde 1 tropa
        strcpy(D->cor, A->cor);   // muda dono
        printf(" Território %s CONQUISTADO! Agora é exército %s e tem %d tropa(s).\n",
            D->nome_continente, D->cor, D->n_de_tropas);
        
        } else {
            A->n_de_tropas--;
            if (A->n_de_tropas < 0) A->n_de_tropas = 0;
            printf("Defensor resistiu. %s perdeu 1 tropa (restam %d)\n", A->nome_continente, A->n_de_tropas);
        }
    }
    // ------- Fim da MODIFICAÇÃO para concorrência de dados-------
}
}


// Checar vencedor
int checar_vencedor(struct Exercito total[], int n_tropas_cadastrado) {
    int vivos = 0, ultimo = -1;
    for (int i = 0; i < n_tropas_cadastrado; i++) {
        if (total[i].n_de_tropas > 0) { vivos++; ultimo = i; }
    }
    if (vivos == 1) return ultimo;
    return -1;
}


// ======== MAIN ========
int main() {
    setlocale(LC_ALL, "pt_BR.UTF-8");

    struct Exercito *mapamundi; //iniciando construção do vetor dinâmico
    mapamundi = (struct Exercito *) calloc(MAX_EXERCITOS, sizeof(struct Exercito));  // total_exercitos renomeado para mapamundi
    if (mapamundi == NULL) {
        printf("Erro ao alocar memória!\n");
        return 1;
    }

    int n_tropas_cadastrado = 0;
    int opcao;
    int ultimo;
    char jogar_novamente;
    srand(time(NULL));



    do {
        printf("\n--- Menu do Jogo War ---\n");
        printf("1. Cadastrar Exercitos\n"); 
        printf("2. Exibir mapa\n");
        printf("3. Realizar um ataque\n");
        printf("4. Lista tropas restantes\n");
        printf("0. Sair\n");    
        printf("Escolha uma opcao: ");

        char entrada[TAM_STRING];
        fgets(entrada, sizeof(entrada), stdin);
        entrada[strcspn(entrada, "\n")] = '\0';
        opcao = atoi(entrada);

        switch(opcao) {
            case 1:
                cadastrar_exercito(mapamundi, &n_tropas_cadastrado);
                break;

            case 2:
                mostrar_mapa(mapamundi, n_tropas_cadastrado);
                break;

            case 3:
                
            while(1) { //loop permite múltiplos ataques até o usuário sair manualmente
                realizar_ataque(mapamundi, n_tropas_cadastrado);
                // checagem mínima de vitória
                ultimo = checar_vencedor(mapamundi, n_tropas_cadastrado);
                if (ultimo != -1) { 
                    printf("\nVitoria do exército %s! Parabêns comandante, você conquistou o mundo!!!\n", mapamundi[ultimo].cor);

                    do {
                        printf("Deseja jogar novamente? (s/n): ");
                        fgets(entrada, sizeof(entrada), stdin);
                        entrada[strcspn(entrada, "\n")] = '\0';
                        jogar_novamente = tolower(entrada[0]);
                    } while (jogar_novamente != 's' && jogar_novamente != 'n');

                    if (jogar_novamente == 'n') {
                        opcao = 0;
                        break; // encerra jogo
                    } else {
                        for (int i = 0; i < n_tropas_cadastrado; i++)
                            mapamundi[i].n_de_tropas = 10; 
                        printf("\nO jogo reiniciou! Todos os exércitos restaurados.\n");
                    }
                }
                 // saída manual do loop de ataque
                char continuar;
                printf("\nDeseja realizar outro ataque? (s/n): ");
                fgets(entrada, sizeof(entrada), stdin);
                entrada[strcspn(entrada, "\n")] = '\0';
                continuar = tolower(entrada[0]);

                if (continuar == 'n') {
                    printf("\nSaindo do modo de ataque...\n");
                    break; // tira usuário do while(1)
                }

                } 

            break; // tira usuário do case 3

            

            case 4:
                listar_tropas_restantes(mapamundi, n_tropas_cadastrado);
                break;

            case 0:
                printf("Saindo do jogo...\n");
                break;

            default:
                printf("Opção inválida. Tente novamente.\n");
        }

    } while(opcao != 0);
    free(mapamundi); 
    
return 0;
}
