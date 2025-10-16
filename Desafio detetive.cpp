/*
 * Detective Quest - Versão corrigida
 *
 * Compilar: gcc -o detective detective.c
 * Executar: ./detective
 *
 * Corrigido: remoção de atribuição inválida a ponteiro de função e
 * organização de protótipos/implementações para evitar erro de compilação.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NOME 64
#define MAX_PISTA 150
#define HASH_SIZE 101  // tamanho da tabela hash (primo recomendado)

/* ===================== ESTRUTURAS ===================== */

typedef struct Sala {
    char nome[MAX_NOME];
    char pista[MAX_PISTA];
    struct Sala* esquerda;
    struct Sala* direita;
} Sala;

typedef struct PistaNode {
    char pista[MAX_PISTA];
    struct PistaNode* esquerda;
    struct PistaNode* direita;
} PistaNode;

typedef struct HashNode {
    char pista[MAX_PISTA];
    char suspeito[MAX_NOME];
    struct HashNode* next;
} HashNode;

typedef struct HashTable {
    HashNode* buckets[HASH_SIZE];
} HashTable;

/* ===================== PROTÓTIPOS ===================== */

/* Funções principais solicitadas pelo enunciado */
Sala* criarSala(const char* nome, const char* pista);
PistaNode* criarPistaNode(const char* pista);
HashTable* criarHash();
unsigned int hashString(const char* str);
PistaNode* inserirPista(PistaNode* raiz, const char* pista);
void exibirPistas(PistaNode* raiz);
void explorarSalas(Sala* salaAtual, PistaNode** arvorePistas, HashTable* ht);
void inserirNaHash(HashTable* ht, const char* pista, const char* suspeito);
char* encontrarSuspeito(HashTable* ht, const char* pista);
int contarPistasParaSuspeito(PistaNode* raiz, HashTable* ht, const char* suspeitoProcurado);
void verificarSuspeitoFinal(PistaNode* arvorePistas, HashTable* ht);
void liberarPistasBST(PistaNode* raiz);
void liberarHash(HashTable* ht);

/* Função auxiliar usada para exibir pistas com o suspeito correspondente */
void exibirPistasComSuspeito_global(PistaNode* raiz, HashTable* ht);

/* ===================== IMPLEMENTAÇÕES ===================== */

/* criarSala() */
Sala* criarSala(const char* nome, const char* pista) {
    Sala* s = (Sala*) malloc(sizeof(Sala));
    if (!s) {
        fprintf(stderr, "Erro: falha na alocação de memória para Sala.\n");
        exit(EXIT_FAILURE);
    }
    strncpy(s->nome, nome, MAX_NOME-1);
    s->nome[MAX_NOME-1] = '\0';
    if (pista) {
        strncpy(s->pista, pista, MAX_PISTA-1);
        s->pista[MAX_PISTA-1] = '\0';
    } else {
        s->pista[0] = '\0';
    }
    s->esquerda = s->direita = NULL;
    return s;
}

/* criarPistaNode() */
PistaNode* criarPistaNode(const char* pista) {
    PistaNode* p = (PistaNode*) malloc(sizeof(PistaNode));
    if (!p) {
        fprintf(stderr, "Erro: falha na alocação de memória para PistaNode.\n");
        exit(EXIT_FAILURE);
    }
    strncpy(p->pista, pista, MAX_PISTA-1);
    p->pista[MAX_PISTA-1] = '\0';
    p->esquerda = p->direita = NULL;
    return p;
}

/* criarHash() */
HashTable* criarHash() {
    HashTable* ht = (HashTable*) malloc(sizeof(HashTable));
    if (!ht) {
        fprintf(stderr, "Erro: falha na alocação de memória para HashTable.\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < HASH_SIZE; ++i) ht->buckets[i] = NULL;
    return ht;
}

/* hashString (djb2) */
unsigned int hashString(const char* str) {
    unsigned long hash = 5381;
    int c;
    while ((c = (unsigned char) *str++))
        hash = ((hash << 5) + hash) + c;
    return (unsigned int)(hash % HASH_SIZE);
}

/* inserirPista() */
PistaNode* inserirPista(PistaNode* raiz, const char* pista) {
    if (pista == NULL || strlen(pista) == 0) return raiz;
    if (raiz == NULL) {
        return criarPistaNode(pista);
    }
    int cmp = strcmp(pista, raiz->pista);
    if (cmp < 0) {
        raiz->esquerda = inserirPista(raiz->esquerda, pista);
    } else if (cmp > 0) {
        raiz->direita = inserirPista(raiz->direita, pista);
    }
    return raiz;
}

/* exibirPistas() */
void exibirPistas(PistaNode* raiz) {
    if (!raiz) return;
    exibirPistas(raiz->esquerda);
    printf("- %s\n", raiz->pista);
    exibirPistas(raiz->direita);
}

/* inserirNaHash() */
void inserirNaHash(HashTable* ht, const char* pista, const char* suspeito) {
    if (!ht || !pista || !suspeito) return;
    unsigned int idx = hashString(pista);
    HashNode* cur = ht->buckets[idx];
    while (cur) {
        if (strcmp(cur->pista, pista) == 0) {
            strncpy(cur->suspeito, suspeito, MAX_NOME-1);
            cur->suspeito[MAX_NOME-1] = '\0';
            return;
        }
        cur = cur->next;
    }
    HashNode* novo = (HashNode*) malloc(sizeof(HashNode));
    if (!novo) {
        fprintf(stderr, "Erro: falha na alocação de memória para HashNode.\n");
        exit(EXIT_FAILURE);
    }
    strncpy(novo->pista, pista, MAX_PISTA-1);
    novo->pista[MAX_PISTA-1] = '\0';
    strncpy(novo->suspeito, suspeito, MAX_NOME-1);
    novo->suspeito[MAX_NOME-1] = '\0';
    novo->next = ht->buckets[idx];
    ht->buckets[idx] = novo;
}

/* encontrarSuspeito() */
char* encontrarSuspeito(HashTable* ht, const char* pista) {
    if (!ht || !pista) return NULL;
    unsigned int idx = hashString(pista);
    HashNode* cur = ht->buckets[idx];
    while (cur) {
        if (strcmp(cur->pista, pista) == 0) {
            return cur->suspeito;
        }
        cur = cur->next;
    }
    return NULL;
}

/* contarPistasParaSuspeito() */
int contarPistasParaSuspeito(PistaNode* raiz, HashTable* ht, const char* suspeitoProcurado) {
    if (!raiz) return 0;
    int total = 0;
    total += contarPistasParaSuspeito(raiz->esquerda, ht, suspeitoProcurado);
    char* s = encontrarSuspeito(ht, raiz->pista);
    if (s != NULL && strcmp(s, suspeitoProcurado) == 0) total++;
    total += contarPistasParaSuspeito(raiz->direita, ht, suspeitoProcurado);
    return total;
}

/* explorarSalas() */
void explorarSalas(Sala* salaAtual, PistaNode** arvorePistas, HashTable* ht) {
    if (!salaAtual) return;
    char escolha;
    while (1) {
        printf("\nVocê está no(a): %s\n", salaAtual->nome);

        if (strlen(salaAtual->pista) > 0) {
            printf("Pista encontrada: \"%s\"\n", salaAtual->pista);
            *arvorePistas = inserirPista(*arvorePistas, salaAtual->pista);
            char* s = encontrarSuspeito(ht, salaAtual->pista);
            if (s) {
                printf("-> Essa pista está associada ao suspeito: %s\n", s);
            } else {
                printf("-> Essa pista ainda não está associada a nenhum suspeito.\n");
            }
        } else {
            printf("Nenhuma pista nesta sala.\n");
        }

        printf("\nEscolha o caminho:\n");
        if (salaAtual->esquerda) printf(" (e) Ir para a esquerda -> %s\n", salaAtual->esquerda->nome);
        if (salaAtual->direita)  printf(" (d) Ir para a direita  -> %s\n", salaAtual->direita->nome);
        printf(" (s) Sair da exploração\n");
        printf("Sua escolha: ");
        if (scanf(" %c", &escolha) != 1) {
            while (getchar() != '\n');
            printf("Entrada inválida. Tente novamente.\n");
            continue;
        }

        if (escolha == 'e' || escolha == 'E') {
            if (salaAtual->esquerda) salaAtual = salaAtual->esquerda;
            else printf("Não há caminho à esquerda. Tente outra opção.\n");
        } else if (escolha == 'd' || escolha == 'D') {
            if (salaAtual->direita) salaAtual = salaAtual->direita;
            else printf("Não há caminho à direita. Tente outra opção.\n");
        } else if (escolha == 's' || escolha == 'S') {
            printf("Você decidiu encerrar a exploração.\n");
            break;
        } else {
            printf("Opção inválida. Use 'e', 'd' ou 's'.\n");
        }
    }
}

/* verificarSuspeitoFinal() */
void verificarSuspeitoFinal(PistaNode* arvorePistas, HashTable* ht) {
    char acusado[MAX_NOME];
    while (getchar() != '\n' && !feof(stdin));
    printf("\n=== Fase de Acusação ===\n");
    printf("Digite o nome do suspeito que você deseja acusar: ");
    if (!fgets(acusado, sizeof(acusado), stdin)) {
        printf("Erro na leitura. Abortando verificação.\n");
        return;
    }
    acusado[strcspn(acusado, "\r\n")] = '\0';
    if (strlen(acusado) == 0) {
        printf("Nenhum nome inserido. Encerrando verificação.\n");
        return;
    }
    int total = contarPistasParaSuspeito(arvorePistas, ht, acusado);
    printf("\nO acusado: %s\n", acusado);
    printf("Pistas coletadas que apontam para %s: %d\n", acusado, total);
    if (total >= 2) {
        printf("\nDesfecho: Acusação SUSTENTADA!\n");
        printf("Há evidências suficientes (%d pistas) para justificar a prisão do suspeito %s.\n", total, acusado);
    } else {
        printf("\nDesfecho: Acusação INSUFICIENTE.\n");
        printf("Apenas %d pista(s) apontam para %s. É recomendável coletar mais evidências.\n", total, acusado);
    }
}

/* liberarPistasBST() */
void liberarPistasBST(PistaNode* raiz) {
    if (!raiz) return;
    liberarPistasBST(raiz->esquerda);
    liberarPistasBST(raiz->direita);
    free(raiz);
}

/* liberarHash() */
void liberarHash(HashTable* ht) {
    if (!ht) return;
    for (int i = 0; i < HASH_SIZE; ++i) {
        HashNode* cur = ht->buckets[i];
        while (cur) {
            HashNode* tmp = cur;
            cur = cur->next;
            free(tmp);
        }
    }
    free(ht);
}

/* exibirPistasComSuspeito_global() */
void exibirPistasComSuspeito_global(PistaNode* raiz, HashTable* ht) {
    if (!raiz) return;
    exibirPistasComSuspeito_global(raiz->esquerda, ht);
    char* s = encontrarSuspeito(ht, raiz->pista);
    if (s) {
        printf("- \"%s\"  -> %s\n", raiz->pista, s);
    } else {
        printf("- \"%s\"  -> (sem suspeito associado)\n", raiz->pista);
    }
    exibirPistasComSuspeito_global(raiz->direita, ht);
}

/* ===================== MAIN ===================== */

int main() {
    printf("=== Detective Quest - Capítulo Final: Acusação (corrigido) ===\n");

    Sala* hall = criarSala("Hall de Entrada", "pegadas molhadas no tapete");
    Sala* salaEstar = criarSala("Sala de Estar", "retrato torto na parede");
    Sala* cozinha = criarSala("Cozinha", "ferramenta com manchas de tinta");
    Sala* biblioteca = criarSala("Biblioteca", "marcador de livro com iniciais R.S.");
    Sala* jardim = criarSala("Jardim", "pegadas levando ao portão do fundo");
    Sala* quarto = criarSala("Quarto Principal", "carta rasgada com assinatura incompleta");
    Sala* porao = criarSala("Porão", "alicate com restos de tecido vermelho");
    Sala* atelier = criarSala("Atelier", "tinta fresca no avental");
    Sala* salaMusica = criarSala("Sala de Música", "corda quebrada e notas musicais rabiscadas");

    hall->esquerda = salaEstar;
    hall->direita = cozinha;
    salaEstar->esquerda = biblioteca;
    salaEstar->direita = jardim;
    cozinha->esquerda = quarto;
    cozinha->direita = porao;
    biblioteca->esquerda = atelier;
    jardim->direita = salaMusica;

    HashTable* ht = criarHash();
    inserirNaHash(ht, "pegadas molhadas no tapete", "Roberto Silva");
    inserirNaHash(ht, "retrato torto na parede", "Mariana Costa");
    inserirNaHash(ht, "ferramenta com manchas de tinta", "André Souza");
    inserirNaHash(ht, "marcador de livro com iniciais R.S.", "Roberto Silva");
    inserirNaHash(ht, "pegadas levando ao portão do fundo", "André Souza");
    inserirNaHash(ht, "carta rasgada com assinatura incompleta", "Mariana Costa");
    inserirNaHash(ht, "alicate com restos de tecido vermelho", "Roberto Silva");
    inserirNaHash(ht, "tinta fresca no avental", "André Souza");
    inserirNaHash(ht, "corda quebrada e notas musicais rabiscadas", "Mariana Costa");

    PistaNode* arvorePistas = NULL;

    explorarSalas(hall, &arvorePistas, ht);

    printf("\n===== PISTAS COLETADAS (ordem alfabética) =====\n");
    if (arvorePistas == NULL) {
        printf("Nenhuma pista foi coletada durante a exploração.\n");
    } else {
        exibirPistas(arvorePistas);
        printf("\nAssociações pista -> suspeito (apenas para pistas coletadas):\n");
        exibirPistasComSuspeito_global(arvorePistas, ht);
    }

    verificarSuspeitoFinal(arvorePistas, ht);

    liberarPistasBST(arvorePistas);
    liberarHash(ht);

    free(atelier);
    free(salaMusica);
    free(biblioteca);
    free(jardim);
    free(salaEstar);
    free(quarto);
    free(porao);
    free(cozinha);
    free(hall);

    printf("\nObrigado por jogar Detective Quest - Capítulo Final.\n");
    return 0;
}

