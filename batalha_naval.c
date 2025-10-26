#include <stdio.h>

#define TAM_TABULEIRO 10
#define TAM_HABILIDADE 5 

void exibirTabuleiro(int tabuleiro[TAM_TABULEIRO][TAM_TABULEIRO]) {
    for (int i = 0; i < TAM_TABULEIRO; i++) {
        for (int j = 0; j < TAM_TABULEIRO; j++) {
            if (tabuleiro[i][j] == 0)
                printf(" 0 "); 
            else if (tabuleiro[i][j] == 3)
                printf(" 3 "); 
            else if (tabuleiro[i][j] == 5)
                printf(" 5 "); 
        }
        printf("\n");
    }
}

// Função para gerar a matriz de Cone
void gerarCone(int cone[TAM_HABILIDADE][TAM_HABILIDADE]) {
    for (int i = 0; i < TAM_HABILIDADE; i++) {
        for (int j = 0; j < TAM_HABILIDADE; j++) {
            if (i >= j)
                cone[i][j] = 1;  
            else
                cone[i][j] = 0;  
        }
    }
}

// Função para gerar a matriz de Cruz
void gerarCruz(int cruz[TAM_HABILIDADE][TAM_HABILIDADE]) {
    for (int i = 0; i < TAM_HABILIDADE; i++) {
        for (int j = 0; j < TAM_HABILIDADE; j++) {
            if (i == TAM_HABILIDADE / 2 || j == TAM_HABILIDADE / 2)
                cruz[i][j] = 1;  
            else
                cruz[i][j] = 0;  
        }
    }
}

// Função para gerar a matriz de Octaedro
void gerarOctaedro(int octaedro[TAM_HABILIDADE][TAM_HABILIDADE]) {
    for (int i = 0; i < TAM_HABILIDADE; i++) {
        for (int j = 0; j < TAM_HABILIDADE; j++) {
            if (abs(i - TAM_HABILIDADE / 2) + abs(j - TAM_HABILIDADE / 2) <= TAM_HABILIDADE / 2)
                octaedro[i][j] = 1;  
            else
                octaedro[i][j] = 0;  
        }
    }
}

// Função para sobrepor a habilidade no tabuleiro
void sobreporHabilidade(int tabuleiro[TAM_TABULEIRO][TAM_TABULEIRO], int habilidade[TAM_HABILIDADE][TAM_HABILIDADE], int origemX, int origemY) {
    for (int i = 0; i < TAM_HABILIDADE; i++) {
        for (int j = 0; j < TAM_HABILIDADE; j++) {
            
            if (origemX + i >= 0 && origemX + i < TAM_TABULEIRO && origemY + j >= 0 && origemY + j < TAM_TABULEIRO) {
                
                if (habilidade[i][j] == 1)
                    tabuleiro[origemX + i][origemY + j] = 5;
            }
        }
    }
}

int main() {
    int tabuleiro[TAM_TABULEIRO][TAM_TABULEIRO] = {0}; 
    
    // Matriz para representar as áreas de efeito das habilidades
    int cone[TAM_HABILIDADE][TAM_HABILIDADE];
    int cruz[TAM_HABILIDADE][TAM_HABILIDADE];
    int octaedro[TAM_HABILIDADE][TAM_HABILIDADE];

    // Gerar as matrizes de habilidades
    gerarCone(cone);
    gerarCruz(cruz);
    gerarOctaedro(octaedro);

    // Posição de origem para cada habilidade (exemplo de posições no tabuleiro)
    int origemConeX = 2, origemConeY = 3;
    int origemCruzX = 5, origemCruzY = 5;
    int origemOctaedroX = 7, origemOctaedroY = 7;

    // Posicionar navios no tabuleiro (para demonstrar a sobreposição com as habilidades)
    tabuleiro[1][2] = 3; 
    tabuleiro[3][5] = 3; 

    // Sobrepor as habilidades no tabuleiro
    sobreporHabilidade(tabuleiro, cone, origemConeX, origemConeY);
    sobreporHabilidade(tabuleiro, cruz, origemCruzX, origemCruzY);
    sobreporHabilidade(tabuleiro, octaedro, origemOctaedroX, origemOctaedroY);

    // Exibir o tabuleiro final com as habilidades e navios
    printf("Tabuleiro com as habilidades e navios:\n");
    exibirTabuleiro(tabuleiro);

    return 0;
}
