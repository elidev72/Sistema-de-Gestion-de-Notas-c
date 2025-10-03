// Interfaz para trabajar con la estructura Alumno.

#ifndef ALUMNO_H_INCLUDED
#define ALUMNO_H_INCLUDED

// Estructura del Alumno
typedef struct {
    int legajo;
    float nota;
} Alumno;

// Crea y devuelve una struct Alumno.
Alumno crearAlumno(int legajo, float nota);

// Muestra la información de un alumno.
// Recibe un puntero CONST para no modificar los datos
void mostrarAlumno(const Alumno *a);

#endif // ALUMNO_H_INCLUDED
