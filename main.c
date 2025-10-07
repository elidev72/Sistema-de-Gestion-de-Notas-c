#include <stdio.h>
#include "materia.h"
#include "alumno.h"
#include "resumen.h"
#include "consts.h"

int mostrarMenu(Materia materias[], int cantidad_materias_actual);

int main() {
    Materia materias[MAX_MATERIAS_TOTAL];
    int cantidad_materias_actual = 0;

    Materia m1 = crearMateria("Bases de Datos");

    // Carga de 11 alumnos (1 más que el límite de 10)
    agregarAlumnoAprobado(&m1, crearAlumno(12, 7.2));
    agregarAlumnoAprobado(&m1, crearAlumno(3, 8.5));
    agregarAlumnoAprobado(&m1, crearAlumno(1, 8.0));
    agregarAlumnoAprobado(&m1, crearAlumno(11, 6.5));
    agregarAlumnoAprobado(&m1, crearAlumno(5, 9.0));
    agregarAlumnoAprobado(&m1, crearAlumno(4, 7.5));
    agregarAlumnoAprobado(&m1, crearAlumno(13, 8.8));
    agregarAlumnoAprobado(&m1, crearAlumno(7, 9.0));
    agregarAlumnoAprobado(&m1, crearAlumno(6, 8.0));
    agregarAlumnoAprobado(&m1, crearAlumno(2, 7.0));

    // Intento de cargar el alumno N° 11: ESTO FALLARÁ e imprimirá ERROR
    agregarAlumnoAprobado(&m1, crearAlumno(14, 9.5));

    materias[cantidad_materias_actual++] = m1;

    Materia m2 = crearMateria("Programacion C");

    agregarAlumnoAprobado(&m2, crearAlumno(9, 7.8));
    agregarAlumnoAprobado(&m2, crearAlumno(2, 9.0));
    agregarAlumnoAprobado(&m2, crearAlumno(5, 9.9));
    agregarAlumnoAprobado(&m2, crearAlumno(8, 8.2));
    agregarAlumnoAprobado(&m2, crearAlumno(3, 7.0));

    materias[cantidad_materias_actual++] = m2;

    Materia m3 = crearMateria("Algoritmos");

    agregarAlumnoAprobado(&m3, crearAlumno(10, 8.8));
    agregarAlumnoAprobado(&m3, crearAlumno(1, 7.0));
    agregarAlumnoAprobado(&m3, crearAlumno(4, 9.5));
    agregarAlumnoAprobado(&m3, crearAlumno(7, 10.0));

    materias[cantidad_materias_actual++] = m3;

    int opcion;
    do {
        opcion = mostrarMenu(materias, cantidad_materias_actual);
    } while (opcion != 3);

    return 0;
}

int mostrarMenu(Materia materias[], int cantidad_materias_actual) {
    printf("\n=========================================\n");
    printf("        MENU PRINCIPAL DE GESTION\n");
    printf("=========================================\n");
    printf("1. Ver Detalle de Ordenamiento por Materia\n");
    printf("2. Generar Matriz de Resumen Final\n");
    printf("3. Salir del Programa\n");
    printf("-----------------------------------------\n");
    printf("Seleccione una opcion: ");

    int opcion;

    // Esto lo que asegura es que se ingrese un valor numerico, si se ingresa una letra o una cadena lo toma como si se ingresara un 0
    // De esta forma se evita que se rompa el programa.
    if (scanf("%d", &opcion) != true) {
        while (getchar() != '\n');
        opcion = 0;
    }

    switch (opcion) {
        case 1:
            printf("\n==================================================\n");
            printf("--- Listado y Ordenamiento por Legajo ---\n");
            for (int i = 0; i < cantidad_materias_actual; i++) {
                printf("\n[Antes de ordenar %s]:\n", materias[i].nombre_materia);
                mostrarMateria(&materias[i]);

                ordenarAlumnosPorLegajo(&materias[i]);

                printf("\n[DESPUES de ordenar %s - Ordenado por Legajo Ascendente]:\n", materias[i].nombre_materia);
                mostrarMateria(&materias[i]);
            }
            break;

        case 2:
            printf("\n\n==================================================\n");
            printf("\n\n*** GENERANDO MATRIZ DE RESUMEN (%d Materias) ***\n", cantidad_materias_actual);
            mostrarMatrizResumen(materias, cantidad_materias_actual);
            break;

        case 3:
            printf("\nSaliendo del programa. ¡Hasta luego!\n");
            break;

        default:
            printf("\nOpcion invalida. Por favor, ingrese 1, 2 o 3.\n");
            break;
    }

    return opcion;
}

