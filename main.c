#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct {
    int vetor[MAX];
    int tamanho;
} MinHeap;

// Inserir elemento
void inserir(MinHeap *heap, int valor) {
    if (heap->tamanho == MAX) {
        printf("Heap cheia!\n");
        return;
    }

    int i = heap->tamanho;
    heap->vetor[i] = valor;
    heap->tamanho++;

    while (i > 0) {
        int pai = (i - 1) / 2;

        if (heap->vetor[i] < heap->vetor[pai]) {
            int temp = heap->vetor[i];
            heap->vetor[i] = heap->vetor[pai];
            heap->vetor[pai] = temp;

            i = pai;
        } else {
            break;
        }
    }
}

// Remover o menor elemento
int removerMenor(MinHeap *heap) {
    int menor = heap->vetor[0];

    heap->vetor[0] = heap->vetor[heap->tamanho - 1];
    heap->tamanho--;

    int i = 0;

    while (1) {
        int esquerda = 2 * i + 1;
        int direita = 2 * i + 2;
        int menorFilho = i;

        if (esquerda < heap->tamanho &&
            heap->vetor[esquerda] < heap->vetor[menorFilho]) {
            menorFilho = esquerda;
        }

        if (direita < heap->tamanho &&
            heap->vetor[direita] < heap->vetor[menorFilho]) {
            menorFilho = direita;
        }

        if (menorFilho == i) {
            break;
        }

        int temp = heap->vetor[i];
        heap->vetor[i] = heap->vetor[menorFilho];
        heap->vetor[menorFilho] = temp;

        i = menorFilho;
    }

    return menor;
}

// Consultar o menor elemento
int consultarMenor(MinHeap *heap) {
    return heap->vetor[0];
}

// Exibir a Min Heap
void exibirHeap(MinHeap *heap) {
    if (heap->tamanho == 0) {
        printf("Heap vazia!\n");
        return;
    }

    printf("Elementos da Min Heap: ");

    for (int i = 0; i < heap->tamanho; i++) {
        printf("%d ", heap->vetor[i]);
    }

    printf("\n");
}

// Programa principal
int main() {
    MinHeap heap;
    heap.tamanho = 0;

    int opcao, valor;

    do {
        printf("\n===== MIN HEAP =====\n");
        printf("1 - Inserir elemento\n");
        printf("2 - Remover menor elemento\n");
        printf("3 - Consultar menor elemento\n");
        printf("4 - Exibir Min Heap\n");
        printf("0 - Sair\n");

        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {

            case 1:
                printf("Digite um valor: ");
                scanf("%d", &valor);
                inserir(&heap, valor);
                break;

            case 2:
                if (heap.tamanho > 0) {
                    valor = removerMenor(&heap);
                    printf("Elemento removido: %d\n", valor);
                } else {
                    printf("Heap vazia!\n");
                }
                break;

            case 3:
                if (heap.tamanho > 0) {
                    valor = consultarMenor(&heap);
                    printf("Menor elemento: %d\n", valor);
                } else {
                    printf("Heap vazia!\n");
                }
                break;

            case 4:
                exibirHeap(&heap);
                break;

            case 0:
                printf("Encerrando programa...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 0);

    return 0;
}