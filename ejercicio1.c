/*
 * Universidad de Costa Rica
 * IE-0117 Programación Bajo Plataformas Abiertas
 * Ejercicio 1 - Laboratorio #3
 * Jean Carlo Chinchilla Mora, C02276
 *
 * Este programa calcula la potencia entera de un número.
 * El usuario ingresa una base y un exponente, y el programa
 * valida que la base sea distinta de cero y que el exponente
 * sea no negativo.
 *
 * Además, el programa indica si el resultado obtenido es par
 * o impar.
 */

#include <stdio.h>

/*
 * Función: potencia
 * -----------------
 * Calcula la potencia entera de un número mediante
 * multiplicaciones sucesivas.
 *
 * Parámetros:
 * base: número entero que se desea elevar.
 * exp: exponente entero no negativo.
 *
 * Retorna:
 * El resultado de base elevado a exp.
 */
int potencia(int base, int exp) {
    int resultado = 1;

    /*
     * Mientras el exponente sea mayor que cero,
     * se multiplica el resultado por la base.
     */
    while (exp > 0) {
        resultado = resultado * base;

        /*
         * Se disminuye el exponente en cada iteración.
         * En el código original se escribía "int exp = exp - 1;",
         * lo cual era incorrecto porque declaraba una nueva variable
         * local dentro del ciclo.
         */
        exp = exp - 1;
    }

    return resultado;
}

/*
 * Función: es_par
 * ---------------
 * Determina si un número entero es par o impar.
 *
 * Parámetro:
 * n: número entero que se desea evaluar.
 *
 * Retorna:
 * 1 si el número es par.
 * 0 si el número es impar.
 */
int es_par(int n) {
    /*
     * El operador módulo (%) permite obtener el residuo
     * de una división. Si el residuo de dividir entre 2
     * es cero, el número es par.
     */
    if (n % 2 == 0) {
        return 1;
    }

    /*
     * Si la condición anterior no se cumple,
     * el número es impar.
     */
    return 0;
}

int main(void) {
    int base;
    int exp;
    int resultado;

    /*
     * Solicitud y validación de la base.
     * Se utiliza un ciclo do-while porque el dato debe
     * solicitarse al menos una vez antes de verificarlo.
     */
    do {
        printf("Ingrese la base, debe ser distinta de cero: ");
        scanf("%d", &base);

        if (base == 0) {
            printf("Error: la base no puede ser cero.\n");
        }

    } while (base == 0);

    /*
     * Solicitud y validación del exponente.
     * El exponente debe ser un número entero no negativo.
     */
    do {
        printf("Ingrese el exponente, debe ser no negativo: ");
        scanf("%d", &exp);

        if (exp < 0) {
            printf("Error: el exponente no puede ser negativo.\n");
        }

    } while (exp < 0);

    /*
     * Cálculo de la potencia utilizando la función definida.
     */
    resultado = potencia(base, exp);

    /*
     * Impresión del resultado de la potencia.
     */
    printf("%d^%d = %d\n", base, exp, resultado);

    /*
     * Evaluación del resultado para determinar si es par o impar.
     */
    if (es_par(resultado) == 1) {
        printf("El resultado es par.\n");
    } else {
        printf("El resultado es impar.\n");
    }

    return 0;
}
