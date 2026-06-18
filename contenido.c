#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contenido.h"

//desarrollo
void limpiarbuffer()
{
    int c;
    while ((c=getchar())!= '\n' && c != EOF);
}

void mostrarMenuContenido ()
{
    printf("ELIJA:\n\n");
    printf("1-DAR ALTA CONTENIDO\n");
    printf("2-DAR BAJA CONTENIDO\n");
    printf("3-REACTIVAR CONTENIDO\n");
    printf("4-MODIFICAR CONTENIDO\n");
    printf("5-BUSCAR TITULO\n");
    printf("6-BUSCAR GENERO\n");
    printf("7-BUSCAR TIPO\n");
    printf("8-MOSTRAR LISTA COMPLETA\n");
    printf("0-SALIR\n");


}

void darAltaContenido () //falta genero
{
    stContenido contenido;

    stContenido auxiliar;

    int tipo, condicion = 0, idGenero;

    char titulo [60];

    FILE * archivo = fopen(ARCHI_CONTENIDO, "a+b");

    if (archivo!= NULL)
    {

        printf("Ingrese el titulo: \n");
        fgets(titulo, sizeof (char)*60, stdin);

        rewind(archivo);
        while (!condicion && fread(&auxiliar, sizeof (stContenido), 1, archivo) > 0)
        {
            if (strcmpi(titulo, auxiliar.titulo) == 0)
            {
                condicion = 1;
                printf("El titulo ingresado ya existe\n");
            }
        }
        if (condicion == 0)
        {
            contenido.idContenido = generarIdContenido()+1;

            strcpy(contenido.titulo, titulo);
            printf("TITULO: %s\n", contenido.titulo);

            printf("Ingrese el tipo de contenido (1 para serie, 2 para pelicula): \n");
            scanf("%i", &tipo);
            limpiarbuffer();
            while (tipo < 1 || tipo > 2)
            {

                printf("ERROR, ingrese el tipo de contenido (1 para serie, 2 para pelicula): \n");
                scanf("%i", &tipo);
                limpiarbuffer();
            }

            if (tipo == 1)
            {
                strcpy(contenido.tipo, "serie");
            }
            if (tipo == 2)
            {
                strcpy(contenido.tipo, "pelicula");
            }

            /* printf("Ingrese el genero: \n");
             listadoGenero();
             scanf("%i", &contenido.idGenero);
             limpiarbuffer();

             idGenero = generarIdGenero ();
             while (contenido.idGenero <1 || contenido.idGenero > idGenero)
             {
                 printf("Ingrese genero valido: \n");
                 listadoGenero();
                 scanf("%i", &contenido.idGenero);
                 limpiarbuffer();
             }*/
            printf("Ingrese el anio: \n");
            scanf("%i", &contenido.anio);
            limpiarbuffer();

            if (tipo == 2)
            {
                printf("Ingrese la duracion en minutos (entre 40 y 300): \n");
                scanf("%i", &contenido.duracion);
                limpiarbuffer();

                while (contenido.duracion < 40 || contenido.duracion > 300)
                {
                    printf("ERROR, ingrese la duracion en minutos (entre 40 y 300): \n");
                    scanf("%i", &contenido.duracion);
                    limpiarbuffer();
                }
            }


            printf("Ingrese la sinopsis: \n");
            fgets(contenido.sinopsis, sizeof (contenido.sinopsis), stdin);

            if (tipo == 1)
            {
                printf("Ingrese si se encuentra en emision (1) o si ha finalizado (0): \n");
                scanf("%i", &contenido.estado);
                limpiarbuffer();

                while (contenido.estado < 0 || contenido.estado > 1)
                {
                    printf("ERROR, ingrese si se encuentra en emision (1) o si ha finalizado (0): \n");
                    scanf("%i", &contenido.estado);
                    limpiarbuffer();
                }
            }


            contenido.activo = 1;

            printf("Contenido agregado con exito!\n");
            fwrite(&contenido, sizeof(stContenido), 1, archivo);
        }

        fclose(archivo);
    }

}

int generarIdContenido ()
{
    long tamanio;

    int cant_registros;

    FILE * archivo = fopen(ARCHI_CONTENIDO, "rb");

    if (archivo != NULL)
    {
        fseek(archivo, 0, SEEK_END);
        tamanio = ftell(archivo);
        cant_registros = tamanio / sizeof(stContenido);
        fclose(archivo);
    }
    return cant_registros;

}


void darBajaContenido() ///falta chequear visualizacion
{
    int idContenido, cant_registros, condicion;

    stContenido auxiliar;

    char opcion;

    FILE * archivo = fopen(ARCHI_CONTENIDO, "r+b");

    cant_registros = generarIdContenido();

    if (archivo != NULL)
    {
        do
        {
            printf("Ingrese el id del contenido que desea dar de baja: \n");
            scanf("%i", &idContenido);
            limpiarbuffer();

            while (idContenido > cant_registros || idContenido < 1)
            {
                printf("ERROR, ingrese un id valido: \n");
                scanf("%i", &idContenido);
                limpiarbuffer();
            }

            fseek(archivo, sizeof(stContenido)* (idContenido - 1), SEEK_SET);

            fread(&auxiliar, sizeof (stContenido), 1, archivo);

            printf("Usted desea dar de baja el contenido? S/N\n%s\n", auxiliar.titulo);
            scanf(" %c", &opcion);
            limpiarbuffer();
        }
        while (opcion != 's' && opcion != 'S');

        if (auxiliar.activo == 1)
        {
            auxiliar.activo = 0;
            printf("Contenido dado de baja con exito\n");
        }
        else
        {
            printf("El contenido seleccionado ya se encuentra dado de baja\n");

        }

        fseek(archivo, sizeof(stContenido)* (idContenido - 1), SEEK_SET);

        fwrite(&auxiliar, sizeof (stContenido), 1, archivo);

        fclose(archivo);
    }
}


void reactivarContenido()
{
    int idContenido, cant_registros, condicion = 0;

    stContenido auxiliar;

    char opcion;

    FILE * archivo = fopen(ARCHI_CONTENIDO, "r+b");

    cant_registros = generarIdContenido();

    if (archivo != NULL)
    {
        do
        {
            printf("Ingrese el id del contenido que desea reactivar: \n");
            scanf("%i", &idContenido);
            limpiarbuffer();

            while (idContenido > cant_registros || idContenido < 1)
            {
                printf("ERROR, ingrese un id valido: \n");
                scanf("%i", &idContenido);
                limpiarbuffer();
            }


            fseek(archivo, sizeof(stContenido)* (idContenido - 1), SEEK_SET);

            fread(&auxiliar, sizeof (stContenido), 1, archivo);

            printf("Usted desea reactivar este contenido? S/N\n%s\n", auxiliar.titulo);
            scanf(" %c", &opcion);
        }
        while (opcion != 's' && opcion != 'S');

        if (auxiliar.activo == 0)
        {
            auxiliar.activo = 1;
            printf("Contenido reactivado con exito\n");
        }
        else
        {
            printf("El contenido seleccionado ya se encuentra activo\n");

        }


        fseek(archivo, sizeof(stContenido)* (idContenido - 1), SEEK_SET);

        fwrite(&auxiliar, sizeof (stContenido), 1, archivo);

        fclose(archivo);
    }
}

void mostrarUnContenido (stContenido contenido)
{
     printf("-----------------------------\n");
    //char genero [60];

    //int condicion = 0;

    // stGenero auxiliar;

    // FILE *archivoGenero = fopen(ARCHI_GENERO, "rb")

    /* if(archivoGenero != NULL)
     {
         while (!condicion && fread(&auxiliar, sizeof(stGenero), 1, archivo) > 0)
         {
             if (contenido.idGenero == auxiliar.idGenero)
             {
                 condicion = 1;
             }
         }*/
    printf("ID CONTENIDO: %i\n", contenido.idContenido);
    printf("TITULO: %s", contenido.titulo);
    printf("TIPO: %s\n", contenido.tipo);
    //  printf("GENERO: %s\n", auxiliar.nombre);
    printf("ANIO: %i\n", contenido.anio);
    if (strcmpi(contenido.tipo, "pelicula") == 0)
    {
        printf("DURACION: %i min\n", contenido.duracion);
    }
    if (strcmpi(contenido.tipo, "serie") == 0)
    {
        if (contenido.estado == 0)
        {
            printf("ESTADO: Finalizado\n");
        }
        else
        {
            printf("ESTADO: En emisión\n");
        }

    }

    if (contenido.activo == 1)
    {
        printf("ACTIVO: 1\n");
    }
    if (contenido.activo == 0)
    {
        printf("ACTIVO: 0\n");
    }
    printf("SINOPSIS: %s\n", contenido.sinopsis);

     printf("-----------------------------\n\n");
    // }
    //  fclose(archivoGenero);
}

void buscarPorTitulo ()
{
    int condicion = 0;

    char tituloBuscado [60];

    stContenido auxiliar;

    FILE * archivo = fopen(ARCHI_CONTENIDO, "rb");

    if (archivo != NULL)
    {
        printf("Que titulo desea buscar? \n");
        fgets(tituloBuscado, sizeof(char)*60, stdin);

        while (!condicion && fread(&auxiliar, sizeof (stContenido), 1, archivo) > 0)
        {
            if (strcmpi(auxiliar.titulo, tituloBuscado) == 0)
            {
                condicion = 1;
            }
        }
        fclose(archivo);
    }
    if (condicion == 1)
    {
        if (auxiliar.activo == 1)
        {
            mostrarUnContenido(auxiliar);
        }
        else
        {
            printf("///CONTENIDO DADO DE BAJA///\n");
            mostrarUnContenido(auxiliar);
        }
    }
    else
    {
        printf("El titulo no se ha encontrado\n");
    }
}


void buscarPorTipo ()
{
    int tipo;

    stContenido auxiliar;

    FILE * archivo = fopen(ARCHI_CONTENIDO, "rb");

    if (archivo != NULL)
    {
        printf("Que desea mostrar? 1 para series o 2 para peliculas \n");
        scanf("%i", &tipo);
        limpiarbuffer();

        while (tipo < 1 || tipo > 2)
        {
            printf("Opcion invalida, 1 para series o 2 para peliculas \n");
            scanf("%i", &tipo);
            limpiarbuffer();
        }
        if (tipo == 1) //muestra series
        {

            while (fread(&auxiliar, sizeof (stContenido), 1, archivo) > 0)
            {
                if (strcmpi(auxiliar.tipo, "serie") == 0)
                {
                    if (auxiliar.activo == 1)
                    {
                        mostrarUnContenido(auxiliar);
                    }
                    else
                    {
                        printf("///CONTENIDO DADO DE BAJA///\n");
                        mostrarUnContenido(auxiliar);

                    }
                }
            }
        }
        if (tipo == 2) //muestra pelis
        {
            while (fread(&auxiliar, sizeof (stContenido), 1, archivo) > 0)
            {
                if (strcmpi(auxiliar.tipo, "pelicula") == 0)
                {
                    if (auxiliar.activo == 1)
                    {
                        mostrarUnContenido(auxiliar);
                    }
                    else
                    {
                        printf("///CONTENIDO DADO DE BAJA///\n");
                        mostrarUnContenido(auxiliar);

                    }
                }
            }
        }
    }
}

/*void buscarPorGenero ()
{
    int idGenero, cant_genero;


    cant_genero = generarIdGenero ();

    stContenido auxiliar;

    FILE * archivo = fopen(ARCHI_CONTENIDO, "rb");

    if (archivo != NULL)
    {
        printf("Que genero desea mostrar? Elija: \n");
        listadoGenero ();
        scanf("%i", &idGenero);
        limpiarbuffer();

        while (idGenero < 0 || idGenero > cant_genero)
        {
            printf("Ingrese una opcion valida: \n");
            listadoGenero ();
            scanf("%i", &idGenero);
            limpiarbuffer();
        }

        while (fread(&auxiliar, sizeof (stContenido), 1, archivo) > 0)
        {
            if (idGenero == auxiliar.idGenero)
            {
                mostrarUnContenido(auxiliar);
            }
        }
    }



    fclose(archivo);
}*/

void modificarContenido()
{

    int idContenido, cant_registros;

    stContenido auxiliar;

    char opcion;

    cant_registros = generarIdContenido();

    if (cant_registros > 0)
    {
        FILE * archivo = fopen(ARCHI_CONTENIDO, "r+b");

        if (archivo != NULL)
        {
            do
            {
                printf("Ingrese el id del contenido que desea modificar: \n");
                scanf("%i", &idContenido);
                limpiarbuffer();

                while (idContenido > cant_registros || idContenido < 1)
                {
                    printf("ERROR, ingrese un id valido: \n");
                    scanf("%i", &idContenido);
                    limpiarbuffer();
                }


                fseek(archivo, sizeof(stContenido)* (idContenido - 1), SEEK_SET);

                fread(&auxiliar, sizeof (stContenido), 1, archivo);

                printf("Usted desea modificar este contenido? S/N\n%s\n", auxiliar.titulo);
                scanf(" %c", &opcion);
                limpiarbuffer();

            }
            while (opcion != 's' && opcion != 'S');

            printf("CONTENIDO: \n");

            mostrarUnContenido(auxiliar);

            if (strcmpi(auxiliar.tipo,"serie") == 0)
            {
                auxiliar = modificarSerie(auxiliar);
            }

            if (strcmpi(auxiliar.tipo, "pelicula") == 0)
            {
                auxiliar = modificarPelicula(auxiliar);
            }
            fseek(archivo, sizeof(stContenido)* (idContenido - 1), SEEK_SET);

            fwrite(&auxiliar, sizeof (stContenido), 1, archivo);

            fclose(archivo);
        }


    }
    else
    {
        printf("No existen contenidos registrados\n");
    }
}


stContenido modificarSerie (stContenido serieActual)
{
    int opc, /*genero*/ condicion = 0;

    float ok;

    stContenido auxiliar2;

    char opcion, titulo [60];

    FILE * archivo = fopen(ARCHI_CONTENIDO, "rb");

    if (archivo!=NULL)
    {
        printf("Que desea modificar?\n1-TITULO\n2-ANIO\n3-ESTADO\n4-SINOPSIS\n5-GENERO\n");
        scanf("%f", &ok);
        limpiarbuffer();
        opc = ok;

        switch (opc)
        {
        case 1:
            printf("Ingrese el titulo: \n");
            fgets(titulo, sizeof (char)*60, stdin);

            while (!condicion && fread(&auxiliar2, sizeof (stContenido), 1, archivo) > 0)
            {
                if (strcmpi(titulo, auxiliar2.titulo) == 0)
                {
                    condicion = 1;
                    printf("El titulo ingresado ya existe\n");
                }
            }
            if (condicion == 0)
            {
                strcpy(serieActual.titulo, titulo);
                printf("-----------------------------\n\n");
                printf("TITULO MODIFICADO: %s\n", serieActual.titulo);
                printf("-----------------------------\n\n");
            }

            break;
        case 2:
            printf("Ingrese el anio: \n");
            scanf("%i", &serieActual.anio);
            limpiarbuffer();
            printf("-----------------------------\n\n");
            printf("ANIO MODIFICADO: %i\n", serieActual.anio);
            printf("-----------------------------\n\n");
            break;
        case 3:
            printf("Ingrese si se encuentra en emision (1) o si ha finalizado (0): \n");
            scanf("%i", &serieActual.estado);
            limpiarbuffer();

            while (serieActual.estado < 0 || serieActual.estado > 1)
            {
                printf("ERROR, ingrese si se encuentra en emision (1) o si ha finalizado (0): \n");
                scanf("%i", &serieActual.estado);
                limpiarbuffer();
            }
            if (serieActual.estado == 1)
            {
                printf("-----------------------------\n\n");
                printf("ESTADO MODIFICADO: EN EMISION\n");
                printf("-----------------------------\n\n");
            }
            if (serieActual.estado == 0)
            {
                printf("-----------------------------\n\n");
                printf("ESTADO MODIFICADO: FINALIZADO\n");
                printf("-----------------------------\n\n");
            }
            break;
        case 4:
            printf("Ingrese la sinopsis: \n");
            fgets(serieActual.sinopsis, sizeof (serieActual.sinopsis), stdin);

            printf("-----------------------------\n\n");
            printf("SINOPSIS MODIFICADA:  %s\n", serieActual.sinopsis);
            printf("-----------------------------\n\n");
            break;
        case 5:

        /*  //le muestro la lista de generos con idGenero
          printf("Ingrese el genero: \n");
          scanf("%i", &serieActual.idGenero);

          while (!condicion && fread(archivo genero)>0)/// recorro el archivo de genero para buscar el nombre al que corresponde el id
          {

              if (serieActual.idGenero == genero.idgenero)
              {
                  printf("GENERO: %s", genero.nombre);
                  condicion = 1;
              }
          }
          break;*/
        default:
            printf("Opcion no valida\n");
            break;
        }

        fclose(archivo);
    }

    return serieActual;
}

stContenido modificarPelicula (stContenido peliculaActual)
{
    int opc, /*genero*/ condicion = 0;

    float ok;

    stContenido auxiliar2;

    char opcion, titulo [60];

    FILE * archivo = fopen(ARCHI_CONTENIDO, "rb");

    if (archivo != NULL)
    {
        printf("Que desea modificar?\n1-TITULO\n2-ANIO\n3-DURACION\n4-SINOPSIS\n5-GENERO\n");
        scanf("%f", &ok);
        limpiarbuffer();
        opc = ok;

        switch (opc)
        {
        case 1:
            printf("Ingrese el titulo: \n");
            fgets(titulo, sizeof (char)*60, stdin);

            while (!condicion && fread(&auxiliar2, sizeof (stContenido), 1, archivo) > 0)
            {
                if (strcmpi(titulo, auxiliar2.titulo) == 0)
                {
                    condicion = 1;
                    printf("El titulo ingresado ya existe\n");
                }
            }
            if (condicion == 0)
            {
                strcpy(peliculaActual.titulo, titulo);
                printf("TITULO MODIFICADO: %s\n", peliculaActual.titulo);
            }
            break;
        case 2:
            printf("Ingrese el anio: \n");
            scanf("%i", &peliculaActual.anio);
            limpiarbuffer();

            printf("ANIO MODIFICADO: %i\n", peliculaActual.anio);
            break;
        case 3:
            printf("Ingrese la duracion en minutos (entre 40 y 300): \n");
            scanf("%i", &peliculaActual.duracion);
            limpiarbuffer();

            while (peliculaActual.duracion < 40 || peliculaActual.duracion > 300)
            {
                printf("ERROR, ingrese la duracion en minutos (entre 40 y 300): \n");
                scanf("%i", &peliculaActual.duracion);
                limpiarbuffer();
            }

             printf("-----------------------------\n\n");
            printf("DURACION: %i min", peliculaActual.duracion);
             printf("-----------------------------\n\n");

            break;
        case 4:
            printf("Ingrese la sinopsis: \n");
            fgets(peliculaActual.sinopsis, sizeof (peliculaActual.sinopsis), stdin);

             printf("-----------------------------\n\n");
            printf("SINOPSIS MODIFICADA:  %s\n", peliculaActual.sinopsis);
             printf("-----------------------------\n\n");
            break;
        case 5:

        /*   //le muestro la lista de generos con idGenero
           printf("Ingrese el genero: \n");
           scanf("%i", &peliculaActual.idGenero);

           while (!condicion && fread(archivo genero)>0)/// recorro el archivo de genero para buscar el nombre al que corresponde el id
           {

               if (peliculaActual.idGenero == genero.idgenero)
               {
                   printf("GENERO: %s", genero.nombre);
                   condicion = 1;
               }
           }
           break;*/
        default:
            printf("Opcion no valida\n");
            break;
        }



        fclose(archivo);

    }

    return peliculaActual;
}

void mostrarTodo()
{
    float menu;
    int ok;


    do
    {
        mostrarMenuContenido();
        scanf("%f", &menu);
        limpiarbuffer();
        ok = menu;

        switch (ok)
        {
        case 0:
            printf("SALIENDO...\n");
            break;
        case 1:
            darAltaContenido();
            break;
        case 2:
            darBajaContenido();
            break;
        case 3:
            reactivarContenido();
            break;
        case 4:
            modificarContenido();
            break;
        case 5:
            buscarPorTitulo();
            break;
        case 6:
            break;
        case 7:
            buscarPorTipo();
            break;
        case 8:
            listarTodoElContenido();
            break;
        default:
            printf("OPCION NO VALIDA\n");
            break;
        }
        system ("pause");
         system ("cls");
    }
    while (ok != 0);

}

void listarTodoElContenido ()
{
    stContenido auxiliar;

    FILE * archivo = fopen(ARCHI_CONTENIDO, "rb");

    if (archivo != NULL)
    {

        while (fread(&auxiliar, sizeof (stContenido), 1, archivo) > 0)
        {
            if (auxiliar.activo == 1)
        {

            mostrarUnContenido(auxiliar);

        }
        else
        {
            printf("-----------------------------\n\n");
            printf("///CONTENIDO DADO DE BAJA///\n");

            mostrarUnContenido(auxiliar);


        }
        }
        fclose(archivo);
    }
}
