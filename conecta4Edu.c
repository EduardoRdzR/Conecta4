#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    char nombre[50];
    char ficha;
}Jugador;

typedef struct
{
    char matriz[6][7];
}Tablero;

void inicializarTablero(Tablero *t);
void mostrarTablero(Tablero t);
void hacerMovimiento(int columna, char ficha, Tablero *t);
void verificarGanador(char ficha, Tablero t);
void guardarPartida(Tablero t, Jugador j1, Jugador j2, int turno);
void cargarPartida(Tablero *t, Jugador j1, Jugador j2, int turno);

int main(){
    Jugador j1,j2;
    Tablero t;
    j1.ficha='X';
    j2.ficha='O';
    int op=0;
    while(op!=3){
        system("cls");
        printf("\n1. Nueva partida\n2. Cargar partida\n3. Salir\n");
        printf("Elige una opcion: ");
        scanf("%d",&op);
        switch(op){
            case 1:
                    printf("Dame el nombre del jugador 1: ");
                    scanf("%s",j1.nombre);
                    printf("Dame el nombre del jugador 2: ");
                    scanf("%s",j2.nombre);
                    system("cls");

                    inicializarTablero(&t);
                    mostrarTablero(t);
                break;
            case 2:
                break;
            case 3:
                printf("Saliendo...\n");
                system("pause");
                break;
            default:
                printf("Opcion no valida\n");
        }
    }

    system("pause");
    return 0;
}

void inicializarTablero(Tablero *t){
    int i,j;
    for(i=0 ; i<6 ; i++){
        for(j=0 ; j<7 ; j++){
            t->matriz[i][j]='_';
        }
    }
}

void mostrarTablero(Tablero t){
    int i,j;
    for (i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            printf("%3c ",t.matriz[i][j]);  
        }
        printf("\n"); 
    }
    printf("\n\n"); 
}
void hacerMovimiento(int columna, char ficha, Tablero *t);
void verificarGanador(char ficha, Tablero t);
void guardarPartida(Tablero t, Jugador j1, Jugador j2, int turno);
void cargarPartida(Tablero *t, Jugador j1, Jugador j2, int turno);