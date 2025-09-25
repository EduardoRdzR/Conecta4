#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char nombre[50];
    char ficha; 
} Jugador;

typedef struct {
    char matriz[6][7]; 
} Tablero;

/* Prototipos */
void inicializarTablero(Tablero *t);
void mostrarTablero(Tablero t);
int hacerMovimiento(int columna, char ficha, Tablero *t);
int verificarGanador(char ficha, Tablero t);
void guardarPartida(Tablero t, Jugador j1, Jugador j2, int turno);
int cargarPartida(Tablero *t, Jugador *j1, Jugador *j2, int *turno);

int main() {
    Jugador j1, j2;
    Tablero t;
    j1.ficha = 'X';
    j2.ficha = 'O';
    int op = 0;

    while (op != 3) {
        printf("\n1. Nueva partida\n2. Cargar partida\n3. Salir\n");
        printf("Elige una opcion: ");
        scanf("%d", &op);

        switch (op) {
            case 1: {
                printf("Dame el nombre del jugador 1: ");
                scanf("%s", j1.nombre);
                printf("Dame el nombre del jugador 2: ");
                scanf("%s", j2.nombre);
                system("cls");
                inicializarTablero(&t);

                int turno = 1;
                int terminado = 0;
                while (terminado==0) {
                    mostrarTablero(t);
                    printf("Turno de %s (%c). Elige columna (1-7, 0 = guardar y salir): ", (turno == 1 ? j1.nombre : j2.nombre), (turno == 1 ? j1.ficha : j2.ficha));

                    int col;
                    scanf("%d", &col);

                    if (col == 0) {
                        guardarPartida(t, j1, j2, turno);
                        printf("Partida guardada.\n");
                        break;
                    }
                    if (col < 1 || col > 7) continue;

                    if (hacerMovimiento(col - 1, (turno == 1 ? j1.ficha : j2.ficha), &t)) {
                        printf("Columna llena. Intenta otra.\n");
                        continue;
                    }

                    if (verificarGanador((turno == 1 ? j1.ficha : j2.ficha), t)) {
                        system("cls");
                        mostrarTablero(t);
                        printf("¡¡%s ha ganado!!\n", (turno == 1 ? j1.nombre : j2.nombre));
                        system("pause");
                        terminado = 1;
                    } else {
                        turno = (turno == 1 ? 2 : 1);
                    }
                }
                break;
            }
            case 2: {
                int turno;
                if (!cargarPartida(&t, &j1, &j2, &turno)) {
                    printf("No se pudo cargar la partida.\n");
                    break;
                }
                int terminado = 0;
                while (terminado==0) {
                    mostrarTablero(t);
                    printf("Turno de %s (%c). Elige columna (1-7, 0 = guardar y salir): ", (turno == 1 ? j1.nombre : j2.nombre), (turno == 1 ? j1.ficha : j2.ficha));

                    int col;
                    scanf("%d", &col);

                    if (col == 0) {
                        guardarPartida(t, j1, j2, turno);
                        printf("Partida guardada.\n");
                        system("pause");
                        break;
                    }
                    if (col < 1 || col > 7) continue;

                    if (hacerMovimiento(col - 1, (turno == 1 ? j1.ficha : j2.ficha), &t)) {
                        printf("Columna llena. Intenta otra.\n");
                        continue;
                    }

                    if (verificarGanador((turno == 1 ? j1.ficha : j2.ficha), t)) {
                        mostrarTablero(t);
                        printf("¡¡%s ha ganado!!\n", (turno == 1 ? j1.nombre : j2.nombre));
                        system("pause");
                        terminado = 1;
                    } else {
                        turno = (turno == 1 ? 2 : 1);
                    }
                }
                break;
            }
            case 3:
                printf("Saliendo...\n");
                system("pause");
                break;
            default:
                printf("Opcion no valida\n");
        }
    }
    return 0;
}


void inicializarTablero(Tablero *t) {
    for (int i = 0; i < 6; i++)
        for (int j = 0; j < 7; j++)
            t->matriz[i][j] = '_';
}

void mostrarTablero(Tablero t) {
    printf("\n  1 2 3 4 5 6 7\n");
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++)
            printf(" %c", t.matriz[i][j]);
        printf("\n");
    }
    printf("\n");
}

int hacerMovimiento(int columna, char ficha, Tablero *t) {
    int i;
    for ( i=5; i>=0; i--) {
        if (t->matriz[i][columna] == '_') {
            t->matriz[i][columna] = ficha;
            return 0;
        }
    }
    return 1;
}

int verificarGanador(char ficha, Tablero t) {
    // horizontal
    for (int i = 0; i < 6; i++)
        for (int j = 0; j < 4; j++)
            if (t.matriz[i][j] == ficha && t.matriz[i][j+1] == ficha && t.matriz[i][j+2] == ficha && t.matriz[i][j+3] == ficha) 
                return 1;

    // vertical
    for (int j = 0; j < 7; j++)
        for (int i = 0; i < 3; i++)
            if (t.matriz[i][j] == ficha && t.matriz[i+1][j] == ficha && t.matriz[i+2][j] == ficha && t.matriz[i+3][j] == ficha) 
                return 1;

    // diagonal 
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 4; j++)
            if (t.matriz[i][j] == ficha && t.matriz[i+1][j+1] == ficha && t.matriz[i+2][j+2] == ficha && t.matriz[i+3][j+3] == ficha) 
                return 1;

    // diagonal /
    for (int i = 3; i < 6; i++)
        for (int j = 0; j < 4; j++)
            if (t.matriz[i][j] == ficha && t.matriz[i-1][j+1] == ficha && t.matriz[i-2][j+2] == ficha && t.matriz[i-3][j+3] == ficha) return 1;

    return 0;
}

void guardarPartida(Tablero t, Jugador j1, Jugador j2, int turno) {
    FILE *f = fopen("partida_guardada.txt", "w");
    if (!f) return;
    fprintf(f, "%s\n", j1.nombre);
    fprintf(f, "%c\n", j1.ficha);
    fprintf(f, "%s\n", j2.nombre);
    fprintf(f, "%c\n", j2.ficha);
    fprintf(f, "%d\n", turno);
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++)
            fputc(t.matriz[i][j], f);
        fputc('\n', f);
    }
    fclose(f);
}

int cargarPartida(Tablero *t, Jugador *j1, Jugador *j2, int *turno) {
    FILE *f = fopen("partida_guardada.txt", "r");
    if (f==NULL) return 0;

    fscanf(f, "%s", j1->nombre);
    fgetc(f); // salto de línea
    fscanf(f, "%c", &j1->ficha);
    fgetc(f);
    fscanf(f, "%s", j2->nombre);
    fgetc(f);
    fscanf(f, "%c", &j2->ficha);
    fgetc(f);
    fscanf(f, "%d", turno);

    for (int i = 0; i < 6; i++) {
        fgetc(f); // salto de línea pendiente
        for (int j = 0; j < 7; j++) {
            t->matriz[i][j] = fgetc(f);
        }
    }

    fclose(f);
    return 1;
}
