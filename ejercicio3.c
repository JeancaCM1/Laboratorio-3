/*
 * Universidad de Costa Rica
 * IE-0117 Programación Bajo Plataformas Abiertas
 * Ejercicio 3 - Laboratorio #3
 * Jean Carlo Chinchilla Mora, C02276
 *
 * Este programa lee lecturas de sensores, clasifica cada lectura
 * según su valor, imprime una tabla de resultados, cuenta cuántas
 * lecturas hay en cada estado y determina cuál lectura está más
 * alejada del centro del rango normal.
 */

#include <stdio.h>

/*
 * Cantidad de sensores que se van a leer.
 * El enunciado solicita trabajar con 10 lecturas.
 */
#define MAX_SENSORES 10

/*
 * Enum para representar los tres estados posibles de un sensor.
 * Esto permite usar nombres como NORMAL, ALERTA y FALLO en vez
 * de números sin significado claro.
 */
typedef enum { NORMAL, ALERTA, FALLO } EstadoSensor;

/*
 * Struct para guardar toda la información de una lectura.
 * Cada sensor tiene un identificador, un valor medido y un estado
 * asignado después de clasificarlo.
 */
typedef struct {
    int id;
    float valor;
    EstadoSensor estado;
} Lectura;

/*
 * Prototipos de funciones.
 * Se colocan antes de main para poder usar las funciones aunque
 * estén implementadas más abajo.
 */
EstadoSensor clasificar(float valor);
int contar_estado(Lectura s[], int n, EstadoSensor e);
int lectura_extrema(Lectura s[], int n);
const char *nombre_estado(EstadoSensor estado);
float valor_absoluto(float x);

/*
 * Clasifica una lectura según los rangos dados en el enunciado.
 *
 * NORMAL: de 40.0 a 60.0, incluyendo ambos extremos.
 * ALERTA: de 20.0 a menos de 40.0, o más de 60.0 hasta 80.0.
 * FALLO: menor que 20.0 o mayor que 80.0.
 */
EstadoSensor clasificar(float valor) {
    if (valor >= 40.0f && valor <= 60.0f) {
        return NORMAL;
    }

    if ((valor >= 20.0f && valor < 40.0f) ||
        (valor > 60.0f && valor <= 80.0f)) {
        return ALERTA;
    }

    return FALLO;
}

/*
 * Cuenta cuántas lecturas tienen un estado específico.
 * La misma función sirve para contar NORMAL, ALERTA o FALLO,
 * dependiendo del estado que se le pase como parámetro.
 */
int contar_estado(Lectura s[], int n, EstadoSensor e) {
    int contador = 0;
    int i;

    for (i = 0; i < n; i++) {
        if (s[i].estado == e) {
            contador = contador + 1;
        }
    }

    return contador;
}

/*
 * Calcula el valor absoluto de un número flotante.
 * Se usa para medir qué tan lejos está una lectura de 50.0.
 *
 * Se hizo esta función para evitar depender de math.h y poder
 * compilar directamente con el comando solicitado en el laboratorio.
 */
float valor_absoluto(float x) {
    if (x < 0.0f) {
        return -x;
    }

    return x;
}

/*
 * Busca la lectura más alejada del centro del rango normal.
 * El centro del rango normal se toma como 50.0.
 *
 * La función retorna el índice de la lectura extrema dentro del arreglo.
 */
int lectura_extrema(Lectura s[], int n) {
    int i;
    int indice_extremo = 0;
    float distancia_actual;
    float distancia_maxima;

    /*
     * Se toma la primera lectura como referencia inicial.
     */
    distancia_maxima = valor_absoluto(s[0].valor - 50.0f);

    /*
     * Se revisan las demás lecturas para ver si alguna está más
     * alejada de 50.0 que la primera.
     */
    for (i = 1; i < n; i++) {
        distancia_actual = valor_absoluto(s[i].valor - 50.0f);

        if (distancia_actual > distancia_maxima) {
            distancia_maxima = distancia_actual;
            indice_extremo = i;
        }
    }

    return indice_extremo;
}

/*
 * Convierte el estado del sensor a texto.
 * Esto se usa para imprimir NORMAL, ALERTA o FALLO en la tabla,
 * en lugar de mostrar el valor numérico del enum.
 */
const char *nombre_estado(EstadoSensor estado) {
    if (estado == NORMAL) {
        return "NORMAL";
    }

    if (estado == ALERTA) {
        return "ALERTA";
    }

    return "FALLO";
}

int main(void) {
    /*
     * Arreglo donde se guardan las lecturas de todos los sensores.
     * Cada posición almacena el id, el valor y el estado de un sensor.
     */
    Lectura sensores[MAX_SENSORES];

    int i;
    int total_normal;
    int total_alerta;
    int total_fallo;
    int indice_extremo;

    /*
     * Lectura de datos.
     * Para cada sensor se pide el identificador y el valor medido.
     * Después de leer el valor, se clasifica inmediatamente.
     */
    for (i = 0; i < MAX_SENSORES; i++) {
        printf("Ingrese el identificador del sensor %d: ", i + 1);
        scanf("%d", &sensores[i].id);

        printf("Ingrese el valor del sensor %d: ", i + 1);
        scanf("%f", &sensores[i].valor);

        sensores[i].estado = clasificar(sensores[i].valor);

        printf("\n");
    }

    /*
     * Impresión de la tabla de resultados.
     * Se muestran los datos ya almacenados y clasificados.
     */
    printf("Tabla de lecturas:\n");
    printf("%-15s %-15s %-15s\n", "ID", "Valor", "Estado");
    printf("---------------------------------------------\n");

    for (i = 0; i < MAX_SENSORES; i++) {
        printf("%-15d %-15.2f %-15s\n",
               sensores[i].id,
               sensores[i].valor,
               nombre_estado(sensores[i].estado));
    }

    /*
     * Se cuenta cuántas lecturas quedaron en cada estado.
     * Para esto se reutiliza la función contar_estado.
     */
    total_normal = contar_estado(sensores, MAX_SENSORES, NORMAL);
    total_alerta = contar_estado(sensores, MAX_SENSORES, ALERTA);
    total_fallo = contar_estado(sensores, MAX_SENSORES, FALLO);

    printf("\nConteo por estado:\n");
    printf("NORMAL: %d\n", total_normal);
    printf("ALERTA: %d\n", total_alerta);
    printf("FALLO: %d\n", total_fallo);

    /*
     * Se busca cuál lectura está más alejada de 50.0.
     * La función devuelve el índice, y con ese índice se accede
     * nuevamente al arreglo para imprimir la información completa.
     */
    indice_extremo = lectura_extrema(sensores, MAX_SENSORES);

    printf("\nLectura más extrema respecto a 50.0:\n");
    printf("ID: %d\n", sensores[indice_extremo].id);
    printf("Valor: %.2f\n", sensores[indice_extremo].valor);
    printf("Estado: %s\n", nombre_estado(sensores[indice_extremo].estado));

    return 0;
}
