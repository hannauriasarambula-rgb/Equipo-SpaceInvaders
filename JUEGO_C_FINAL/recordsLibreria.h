#ifndef RECORDS_H
#define RECORDS_H
#define MAX_REGISTROS 3

#include "spaceLibreria.h"
#include <stdio.h>
#include <string.h>

static inline void cargar_records(sTregistro top[]);
static inline void guardar_record(sTregistro top[]);
static inline void actualizar_registros(const char nombre[], int puntuacion, datosJuego *juego);
void dibujar_records(datosJuego *juego);
void nombre_records(datosJuego *juego);

static inline void cargar_records(sTregistro top[])
{
    FILE *archivo;
    int i;

    for (i = 0; i < MAX_REGISTROS; i++)
    {
        top[i].nombre[0] = '\0';
        top[i].score = 0;
    }

    archivo = fopen("topregistros.txt", "r");
    if (archivo != NULL)
    {
        for (i = 0; i < MAX_REGISTROS; i++)
        {
            fscanf(archivo, "%29s %d", top[i].nombre, &top[i].score);
        }
        fclose(archivo);
    }
}

static inline void guardar_record(sTregistro top[])
{
    FILE *archivo;
    int i;

    archivo = fopen("topregistros.txt", "w");

    if (archivo != NULL)
    {
        for (i = 0; i < MAX_REGISTROS; i++)
        {
            if (top[i].nombre[0] != '\0')
            {
                fprintf(archivo, "%s %d\n", top[i].nombre, top[i].score);
            }
        }

        fclose(archivo);
    }
}

static inline void actualizar_registros(const char nombre[], int score, datosJuego *juego)
{
    sTregistro top[MAX_REGISTROS];
    sTregistro nuevo;
    int i, posicion;

    cargar_records(top);

    for (i = 0; i < MAX_REGISTROS; i++)
    {
        if (strcmp(top[i].nombre, nombre) == 0)
        {
            if (score > top[i].score)
            {
                top[i].score = score;
            }

            break;
        }
    }

    if (i == MAX_REGISTROS)
    {
        posicion = 0;

        while (posicion < MAX_REGISTROS && top[posicion].nombre[0] != '\0' &&
               top[posicion].score >= score)
        {
            posicion++;
        }

        if (posicion < MAX_REGISTROS)
        {
            for (i = MAX_REGISTROS - 1; i > posicion; i--)
            {
                top[i] = top[i - 1];
            }

            strcpy(nuevo.nombre, nombre);
            nuevo.score = score;

            top[posicion] = nuevo;
        }
    }

    for (i = 0; i < MAX_REGISTROS - 1; i++)
    {
        int j;

        for (j = 0; j < MAX_REGISTROS - 1 - i; j++)
        {
            if (top[j].score < top[j + 1].score)
            {
                nuevo = top[j];
                top[j] = top[j + 1];
                top[j + 1] = nuevo;
            }
        }
    }

    juego->puntuacionMax = top[0].score;
    guardar_record(top);
}

void nombre_records(datosJuego *juego)
{
    int tecla;
    int longitud;
    char *nombreActual;

    if (juego->jugadornombre == 1)
    {
        nombreActual = juego->nombreP1;
    }
    else
    {
        nombreActual = juego->nombreP2;
    }

    longitud = strlen(nombreActual);
    while ((tecla = GetCharPressed()) > 0)
    {
        if (tecla >= 32 && tecla <= 125 && longitud < 29)
        {
            nombreActual[longitud] = (char)tecla;
            longitud++;

            nombreActual[longitud] = '\0';
        }
    }

    if (IsKeyPressed(KEY_BACKSPACE) && longitud > 0)
    {
        longitud--;
        nombreActual[longitud] = '\0';
    }
}

void dibujar_records(datosJuego *juego)
{
    sTregistro top[MAX_REGISTROS];
    int i;
    int y = 210;

    int centro = (ANCHO_PANTALLA / 2) - 50;

    int xPosicion = centro - 250;
    int xJugador = centro - 50;
    int xPuntuacion = centro + 170;

    ClearBackground(BLACK);

    cargar_records(top);
    const char *titulo = "RECORDS";

    DrawText(titulo, (ANCHO_PANTALLA - MeasureText(titulo, 50)) / 2, 60, 50, GOLD);

    const char *col1 = "POSICION";
    const char *col2 = "JUGADOR";
    const char *col3 = "PUNTUACION";

    DrawText(col1, xPosicion, 160, 25, WHITE);
    DrawText(col2, xJugador, 160, 25, WHITE);
    DrawText(col3, xPuntuacion, 160, 25, WHITE);

    for (i = 0; i < MAX_REGISTROS; i++)
    {
        if (top[i].nombre[0] != '\0')
        {
            const char *posicion = TextFormat("%d", i + 1);
            const char *puntos = TextFormat("%d", top[i].score);

            DrawText(posicion, xPosicion + 30, y, 25, WHITE);

            DrawText(top[i].nombre, xJugador, y, 25, WHITE);

            DrawText(puntos, xPuntuacion + 20, y, 25, WHITE);

            y += 40;
        }
    }

    const char *mensaje = "Presiona ENTER para volver al menu";

    DrawText(mensaje,
             (ANCHO_PANTALLA - MeasureText(mensaje, 20)) / 2,
             420, 20, WHITE);
}

#endif
