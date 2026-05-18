/*
 * Universidad de Costa Rica
 * IE-0117 Programación Bajo Plataformas Abiertas
 * Ejercicio 2 - Laboratorio #3
 * Jean Carlo Chinchilla Mora, C02276
 *
 * Este programa analiza matrices binarias cuadradas.
 * Una matriz binaria contiene únicamente valores 0 y 1.
 *
 * Se verifica si la matriz es identidad, si tiene alguna fila
 * completa de unos y si tiene alguna columna completa de unos.
 * Además, se genera una matriz aleatoria usando rand() % 2.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*
 * SIZE define el tamaño de la matriz.
 * Si se cambia este valor, el programa trabaja con otra matriz
 * cuadrada sin cambiar los ciclos internos.
 */
#define SIZE 4

/*
 * Prototipos de funciones.
 * Se colocan antes del main para poder usarlas aunque estén
 * implementadas más abajo.
 */
int contar_unos_fila(int m[][SIZE], int fila);
int contar_unos_columna(int m[][SIZE], int col);
int es_identidad(int m[][SIZE]);
int tiene_fila_completa(int m[][SIZE]);
int tiene_columna_completa(int m[][SIZE]);
void imprimir_matriz(int m[][SIZE]);
void llenar_matriz_aleatoria(int m[][SIZE]);
void llenar_matriz_identidad(int m[][SIZE]);

/*
 * Cuenta cuántos unos hay en una fila específica.
 * La fila queda fija y se recorren todas sus columnas.
 */
int contar_unos_fila(int m[][SIZE], int fila) {
    int contador = 0;
    int col;

    for (col = 0; col < SIZE; col++) {
        if (m[fila][col] == 1) {
            contador = contador + 1;
        }
    }

    return contador;
}

/*
 * Cuenta cuántos unos hay en una columna específica.
 * En este caso la columna queda fija y se recorren las filas.
 */
int contar_unos_columna(int m[][SIZE], int col) {
    int contador = 0;
    int fila;

    for (fila = 0; fila < SIZE; fila++) {
        if (m[fila][col] == 1) {
            contador = contador + 1;
        }
    }

    return contador;
}

/*
 * Revisa si la matriz es identidad.
 * En la diagonal principal debe haber unos y fuera de ella ceros.
 */
int es_identidad(int m[][SIZE]) {
    int fila;
    int col;

    for (fila = 0; fila < SIZE; fila++) {
        for (col = 0; col < SIZE; col++) {

            /*
             * Cuando fila y columna son iguales, estamos en la
             * diagonal principal.
             */
            if (fila == col && m[fila][col] != 1) {
                return 0;
            }

            /*
             * Fuera de la diagonal principal, todos los valores
             * deben ser cero.
             */
            if (fila != col && m[fila][col] != 0) {
                return 0;
            }
        }
    }

    return 1;
}

/*
 * Verifica si existe al menos una fila completa de unos.
 * Para eso reutiliza la función contar_unos_fila.
 */
int tiene_fila_completa(int m[][SIZE]) {
    int fila;

    for (fila = 0; fila < SIZE; fila++) {
        if (contar_unos_fila(m, fila) == SIZE) {
            return 1;
        }
    }

    return 0;
}

/*
 * Verifica si existe al menos una columna completa de unos.
 * Se usa la función contar_unos_columna para no repetir lógica.
 */
int tiene_columna_completa(int m[][SIZE]) {
    int col;

    for (col = 0; col < SIZE; col++) {
        if (contar_unos_columna(m, col) == SIZE) {
            return 1;
        }
    }

    return 0;
}

/*
 * Imprime la matriz en pantalla.
 * Cada fila se imprime en una línea diferente para que se vea ordenada.
 */
void imprimir_matriz(int m[][SIZE]) {
    int fila;
    int col;

    for (fila = 0; fila < SIZE; fila++) {
        for (col = 0; col < SIZE; col++) {
            printf("%d ", m[fila][col]);
        }
        printf("\n");
    }
}

/*
 * Llena una matriz con valores aleatorios 0 o 1.
 * rand() % 2 sirve porque el residuo solo puede ser 0 o 1.
 */
void llenar_matriz_aleatoria(int m[][SIZE]) {
    int fila;
    int col;

    for (fila = 0; fila < SIZE; fila++) {
        for (col = 0; col < SIZE; col++) {
            m[fila][col] = rand() % 2;
        }
    }
}

/*
 * Llena una matriz como identidad.
 * Si fila == columna, se coloca 1; en los demás casos, se coloca 0.
 */
void llenar_matriz_identidad(int m[][SIZE]) {
    int fila;
    int col;

    for (fila = 0; fila < SIZE; fila++) {
        for (col = 0; col < SIZE; col++) {
            if (fila == col) {
                m[fila][col] = 1;
            } else {
                m[fila][col] = 0;
            }
        }
    }
}

int main(void) {
    /*
     * Se usan dos matrices:
     * una para probar el caso identidad y otra generada aleatoriamente.
     */
    int matriz_identidad[SIZE][SIZE];
    int matriz_aleatoria[SIZE][SIZE];

    /*
     * Inicializa la semilla para que la matriz aleatoria cambie
     * en cada ejecución del programa.
     */
    srand(time(NULL));

    /*
     * Primero se genera y analiza una matriz identidad.
     */
    llenar_matriz_identidad(matriz_identidad);

    printf("Matriz ingresada:\n");
    imprimir_matriz(matriz_identidad);

    printf("Es matriz identidad: %s\n",
           es_identidad(matriz_identidad) ? "si" : "no");
    printf("Tiene fila completa de unos: %s\n",
           tiene_fila_completa(matriz_identidad) ? "si" : "no");
    printf("Tiene columna completa de unos: %s\n",
           tiene_columna_completa(matriz_identidad) ? "si" : "no");

    /*
     * Luego se genera una matriz aleatoria y se le aplica
     * el mismo análisis.
     */
    llenar_matriz_aleatoria(matriz_aleatoria);

    printf("\nMatriz aleatoria:\n");
    imprimir_matriz(matriz_aleatoria);

    printf("Es matriz identidad: %s\n",
           es_identidad(matriz_aleatoria) ? "si" : "no");
    printf("Tiene fila completa de unos: %s\n",
           tiene_fila_completa(matriz_aleatoria) ? "si" : "no");
    printf("Tiene columna completa de unos: %s\n",
           tiene_columna_completa(matriz_aleatoria) ? "si" : "no");

    return 0;
}
