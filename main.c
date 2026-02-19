#include <stdio.h>
#include <stdlib.h>

int** criarMatrizSRU(int x, int y) {
    int **matriz = (int**)malloc(x * sizeof(int*));

    for (int i = 0; i < x; i++) {
        matriz[i] = (int*)malloc(y * sizeof(int));
    }

    return matriz;
}

int main() {
    int minX, maxY;
    int coordX, coordY;
    int quantidade;

    printf("Digite o limite MIN (eixo X): ");
    scanf("%d", &minX);

    printf("Digite o limite MAX (eixo Y): ");
    scanf("%d", &maxY);

    int **SRU = criarMatrizSRU(minX, maxY);

    for (int i = 0; i < minX; i++) {
        for (int j = 0; j < maxY; j++) {
            SRU[i][j] = 0;
        }
    }

    printf("\nSeu SRU [%dx%d] foi criado!\n", minX, maxY);
    printf("Origem do SRU esta em (0,0) no canto superior esquerdo.\n");

    do {
        printf("\nQuantos pontos deseja inserir? ");
        scanf("%d", &quantidade);
    } while (quantidade < 2);

    for (int k = 0; k < quantidade; k++) {
        printf("\nPonto %d - X: ", k + 1);
        scanf("%d", &coordX);

        printf("Ponto %d - Y: ", k + 1);
        scanf("%d", &coordY);

      while (coordX < 0 || coordX >= minX ||
       coordY < 0 || coordY >= maxY) {

    printf("Coordenada fora dos limites! Digite novamente.\n");

    printf("Ponto %d - X: ", k + 1);
    scanf("%d", &coordX);

    printf("Ponto %d - Y: ", k + 1);
    scanf("%d", &coordY);
}

SRU[coordX][coordY] = 1;
    }

    printf("\nRepresentacao do SRU:\n");

    for (int i = 0; i < minX; i++) {
        for (int j = 0; j < maxY; j++) {
            if (SRU[i][j] == 1)
                printf("X ");
            else
                printf(". ");
        }
        printf("\n");
    }

    for (int i = 0; i < minX; i++) {
        free(SRU[i]);
    }
    free(SRU);

    return 0;
}