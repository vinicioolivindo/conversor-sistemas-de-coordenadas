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

    int *pontosX = (int*)malloc(quantidade * sizeof(int));
    int *pontosY = (int*)malloc(quantidade * sizeof(int));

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

        pontosX[k] = coordX;
        pontosY[k] = coordY;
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

    printf("\nCoordenadas Normalizadas:\n");

    float *normX = (float*)malloc(quantidade * sizeof(float));
    float *normY = (float*)malloc(quantidade * sizeof(float));

    for (int i = 0; i < quantidade; i++) {

        normX[i] = (float)pontosX[i] / (minX - 1);
        normY[i] = (float)pontosY[i] / (maxY - 1);

        printf("P%d Normalizado: (%.2f, %.2f)\n",
               i + 1, normX[i], normY[i]);
    }

    int dispMinX, dispMaxX, dispMinY, dispMaxY;

    printf("\nDigite o limite minimo do dispositivo (X): ");
    scanf("%d", &dispMinX);

    printf("Digite o limite maximo do dispositivo (X): ");
    scanf("%d", &dispMaxX);

    printf("Digite o limite minimo do dispositivo (Y): ");
    scanf("%d", &dispMinY);

    printf("Digite o limite maximo do dispositivo (Y): ");
    scanf("%d", &dispMaxY);


    printf("\nCoordenadas no Dispositivo (SRD):\n");

    for (int i = 0; i < quantidade; i++) {

        float x_srd = dispMinX + normX[i] * (dispMaxX - dispMinX);
        float y_srd = dispMinY + normY[i] * (dispMaxY - dispMinY);

        printf("P%d no SRD: (%.2f, %.2f)\n",
               i + 1, x_srd, y_srd);
    }

    for (int i = 0; i < minX; i++) {
        free(SRU[i]);
    }
    free(SRU);

    free(pontosX);
    free(pontosY);
    free(normX);
    free(normY);

    return 0;
}
