// LENGUAJE C PROYECTO FINAL
// enemigosLibreria.h
#ifndef ENEMIGOSLIBRERIA_H
#define ENEMIGOSLIBRERIA_H

#include "spaceLibreria.h"

void dibujar_enemigos(const datosJuego *juego);
void configurar_enemigo(datosJuego *juego, int indice, int nivel);
void explosion(datosJuego *juego, Vector2 centro);
void dibujar_explosiones(const datosJuego *juego);
void actualizar_explosiones(datosJuego *juego, float dt);
void dividir_enemigo(datosJuego *juego, int indice);

void dibujar_enemigos(const datosJuego *juego)
{
    for (int i = 0; i < juego->totalEnemigos; i++)
    {
        if (!juego->enemigos[i].activo)
        {
            continue;
        }

        Texture2D textura;

        switch (juego->enemigos[i].tipo)
        {
        case ENEMIGO_BASICO:
            textura = juego->texturaEnemigoBasico;
            break;

        case ENEMIGO_RAPIDO:
            textura = juego->texturaEnemigoRapido;
            break;

        case ENEMIGO_OFENSIVO:
            textura = juego->texturaEnemigoOfensivo;
            break;

        case ENEMIGO_EXPLOSIVO:
            textura = juego->texturaEnemigoExplosivo;
            break;

        case ENEMIGO_DIVISIBLE:
            textura = juego->texturaEnemigoDivisible;
            break;

        default:
            continue;
        }

        DrawTexturePro(textura, (Rectangle){0, 0, (float)textura.width, (float)textura.height}, juego->enemigos[i].rect, (Vector2){0, 0}, 0.0f, WHITE);
    }
}

void configurar_enemigo(datosJuego *juego, int indice, int nivel)
{
    Enemigo *enemigo = &juego->enemigos[indice];

    enemigo->activo = true;
    enemigo->pequeno = false;

    if (nivel == 1)
    {
        if (indice < 10)
        {
            enemigo->tipo = ENEMIGO_BASICO;
        }
        else
        {
            enemigo->tipo = ENEMIGO_RAPIDO;
        }
    }
    else if (nivel == 2)
    {

        if (indice < 10)
        {
            enemigo->tipo = ENEMIGO_BASICO;
        }
        else
        {
            if (indice < 20)
            {
                enemigo->tipo = ENEMIGO_RAPIDO;
            }
            else
            {
                enemigo->tipo = ENEMIGO_OFENSIVO;
            }
        }
    }
    else
    {
        if (indice < 10)
        {
            enemigo->tipo = ENEMIGO_BASICO;
        }
        else
        {
            if (indice < 20)
            {
                enemigo->tipo = ENEMIGO_RAPIDO;
            }
            else
            {
                if (indice < 30)
                {

                    enemigo->tipo = ENEMIGO_OFENSIVO;
                }
                else
                {
                    if (indice < 40)
                    {
                        enemigo->tipo = ENEMIGO_EXPLOSIVO;
                    }
                    else
                    {
                        enemigo->tipo = ENEMIGO_DIVISIBLE;
                    }
                }
            }
        }
    }

    switch (enemigo->tipo)
    {
    case ENEMIGO_BASICO:
        enemigo->vida = 1;
        enemigo->velocidad = juego->velocidadEnemigos;
        enemigo->dano = 1;
        break;

    case ENEMIGO_RAPIDO:
        enemigo->vida = 1;
        enemigo->velocidad = juego->velocidadEnemigos * 1.5f;
        enemigo->dano = 1;
        break;

    case ENEMIGO_OFENSIVO:
        enemigo->vida = 3;
        enemigo->velocidad = juego->velocidadEnemigos;
        enemigo->dano = 2;
        break;

    case ENEMIGO_EXPLOSIVO:
        enemigo->vida = 3;
        enemigo->velocidad = juego->velocidadEnemigos;
        enemigo->dano = 2;
        break;

    case ENEMIGO_DIVISIBLE:
        enemigo->vida = 1;
        enemigo->velocidad = juego->velocidadEnemigos * 1.5f;
        enemigo->dano = 2;
        break;
    }
}

void explosion(datosJuego *juego, Vector2 centro)
{
    for (int i = 0; i < MAX_ENEMIGOS; i++)
    {
        if (!juego->explosiones[i].activa)
        {
            juego->explosiones[i].centro = centro;
            juego->explosiones[i].radio = 80.0f;
            juego->explosiones[i].tiempoRestante = 0.5f;
            juego->explosiones[i].activa = true;

            break;
        }
    }
}

void dibujar_explosiones(const datosJuego *juego)
{

    float radio, capacidad, progreso;

    for (int i = 0; i < MAX_ENEMIGOS; i++)
    {
        if (!juego->explosiones[i].activa)
            continue;

        Vector2 centro = juego->explosiones[i].centro;

        progreso = 1.0f - (juego->explosiones[i].tiempoRestante / 0.5f);

        if (progreso < 0.0f)
        {
            progreso = 0.0f;
        }
        if (progreso > 1.0f)
        {
            progreso = 1.0f;
        }

        radio = 15.0f + progreso * 65.0f;
        capacidad = 1.0f - progreso;

        DrawCircleV(centro, radio, Fade(RED, capacidad * 0.35f));

        DrawCircleLinesV(centro, radio, Fade(ORANGE, capacidad));

        DrawCircleV(centro, radio * 0.55f, Fade(ORANGE, capacidad * 0.8f));

        DrawCircleV(centro, radio * 0.30f, Fade(YELLOW, capacidad));

        DrawCircleV(centro, radio * 0.12f, Fade(WHITE, capacidad));
    }
}

void actualizar_explosiones(datosJuego *juego, float dt)
{
    for (int i = 0; i < MAX_ENEMIGOS; i++)
    {
        if (juego->explosiones[i].activa)
        {
            juego->explosiones[i].tiempoRestante -= dt;

            if (juego->explosiones[i].tiempoRestante <= 0.0f)
            {
                juego->explosiones[i].activa = false;
            }
        }
    }
}

void dividir_enemigo(datosJuego *juego, int indice)
{
    Enemigo original = juego->enemigos[indice];

    int espacios[2], encontrados = 0;

    for (int i = 0; i < MAX_ENEMIGOS; i++)
    {
        if (!juego->enemigos[i].activo)
        {
            espacios[encontrados] = i;
            encontrados++;

            if (encontrados == 2)
                break;
        }
    }

    if (encontrados < 2)
        return;

    for (int i = 0; i < 2; i++)
    {
        Enemigo *nuevo = &juego->enemigos[espacios[i]];

        nuevo->activo = true;
        nuevo->tipo = ENEMIGO_DIVISIBLE;
        nuevo->pequeno = true;
        nuevo->vida = 1;
        nuevo->velocidad = original.velocidad;
        nuevo->dano = original.dano;

        nuevo->rect.width = 18.0f;
        nuevo->rect.height = 12.0f;
        nuevo->rect.y = original.rect.y + 38.0f;
        if (i == 0)
        {
            nuevo->rect.x = original.rect.x - 2.0f;
        }
        else
        {
            nuevo->rect.x = original.rect.x + original.rect.width + 2.0f;
        }
    }

    for (int i = 0; i < 2; i++)
    {
        if (espacios[i] >= juego->totalEnemigos)
        {
            juego->totalEnemigos = espacios[i] + 1;
        }
    }
}

#endif