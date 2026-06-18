#ifndef CONTENIDO_H_INCLUDED
#define CONTENIDO_H_INCLUDED

//constantes

#define ARCHI_CONTENIDO "contenido.dat"

//estructura

typedef struct {
    int  idContenido;
    char titulo[60];     // unico
    char tipo[10];       // "pelicula" o "serie"
    int  anio;
    int  idGenero;       // referencia a stGenero.idGenero
    char sinopsis[300];
    int  duracion;       // minutos (solo para peliculas, entre 40 y 300)
    int  estado;         // 0=finalizada, 1=en emision (solo para series)
    int  activo;
} stContenido;

//prototipado

void limpiarbuffer();

void mostrarTodo ();

void mostrarMenuContenido ();

void darAltaContenido ();

int generarIdContenido ();

void darBajaContenido ();

void reactivarContenido ();

void mostrarUnContenido (stContenido contenido);

void buscarPorTitulo ();

void buscarPorTipo ();

void modificarContenido ();

stContenido modificarSerie(stContenido serieActual);

stContenido modificarPelicula (stContenido peliculaActual);

void listarTodoElContenido ();




#endif // CONTENIDO_H_INCLUDED
