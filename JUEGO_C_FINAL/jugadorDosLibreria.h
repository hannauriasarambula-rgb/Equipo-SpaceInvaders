// LENGUAJE C PROYECTO FINAL
// jugadorDosLibreria.h

#ifndef MODO2_H
#define MODO2_H

#include "spaceLibreria.h"

void crear_bala_jugador2(datosJuego *juego, float x, float y, float ancho, float alto, float vx, float vy, int dano, Color color);
void actualizar_jugador2(datosJuego *juego, float dt);
void dibujar_jugador2(const datosJuego *juego);

void crear_bala_jugador2(datosJuego *juego, float x, float y, float ancho, float alto, float vx, float vy, int dano, Color color)
{
    for (int i = 0; i < MAX_BALAS_JUGADOR; i++)
    {
        if (!juego->balasP2[i].activa)
        {
            juego->balasP2[i].rect = (Rectangle){x, y, ancho, alto};
            juego->balasP2[i].vx = vx;
            juego->balasP2[i].vy = vy;
            juego->balasP2[i].dano = dano;
            juego->balasP2[i].color = color;
            juego->balasP2[i].activa = true;
            break;
        }
    }
}

void actualizar_jugador2(datosJuego *juego, float dt)
{
    if (juego->modoJugadores != 2)
    {
        return;
    }

    if (juego->vidasP2 > 0)
    {
        if (IsKeyDown(KEY_A))
        {
            juego->naveP2.x -= juego->velocidadNave * dt;
        }

        if (IsKeyDown(KEY_D))
        {
            juego->naveP2.x += juego->velocidadNave * dt;
        }

        if (juego->naveP2.x < 10)
        {
            juego->naveP2.x = 10;
        }

        if (juego->naveP2.x > ANCHO_PANTALLA - 60)
        {
            juego->naveP2.x = ANCHO_PANTALLA - 60;
        }

        if (juego->tipoDisparoP2 != DISPARO_NORMAL)
        {
            juego->tiempoPowerUpP2 -= dt;

            if (juego->tiempoPowerUpP2 <= 0.0f)
            {
                juego->tipoDisparoP2 = DISPARO_NORMAL;
                juego->tiempoPowerUpP2 = 0.0f;
            }
        }

        if (juego->cooldownDisparoP2 > 0.0f)
        {
            juego->cooldownDisparoP2 -= dt;
        }

        if (IsKeyDown(KEY_W) && juego->cooldownDisparoP2 <= 0.0f)
        {
            float centroX, posY;
            centroX = juego->naveP2.x + (juego->naveP2.width / 2.0f) - 2.0f;

            posY = juego->naveP2.y - 12.0f;

            PlaySound(juego->sonidoDisparo);

            switch (juego->tipoDisparoP2)
            {
            case DISPARO_DOBLE:
                crear_bala_jugador2(juego, centroX - 14.0f, posY, 4.0f, 12.0f, 0.0f, -juego->velocidadBala, 1, YELLOW);
                crear_bala_jugador2(juego, centroX + 14.0f, posY, 4.0f, 12.0f, 0.0f, -juego->velocidadBala, 1, YELLOW);

                juego->cooldownDisparoP2 = 0.35f;
                break;

            case DISPARO_TRIPLE:
                crear_bala_jugador2(juego, centroX, posY, 4.0f, 12.0f, -180.0f, -juego->velocidadBala, 1, PURPLE);
                crear_bala_jugador2(juego, centroX, posY, 4.0f, 12.0f, 0.0f, -juego->velocidadBala, 1, PURPLE);
                crear_bala_jugador2(juego, centroX, posY, 4.0f, 12.0f, 180.0f, -juego->velocidadBala, 1, PURPLE);

                juego->cooldownDisparoP2 = 0.40f;
                break;

            case DISPARO_RAPIDO:
                crear_bala_jugador2(juego, centroX, posY, 4.0f, 14.0f, 0.0f, -juego->velocidadBala * 1.5f, 1, ORANGE);

                juego->cooldownDisparoP2 = 0.14f;
                break;

            case DISPARO_POTENTE:
                crear_bala_jugador2(juego, centroX - 2.0f, posY, 8.0f, 16.0f, 0.0f, -juego->velocidadBala, 3, PINK);

                juego->cooldownDisparoP2 = 0.45f;
                break;

            case DISPARO_NORMAL:
            default:
                crear_bala_jugador2(juego, centroX, posY, 4.0f, 12.0f, 0.0f, -juego->velocidadBala, 1, SKYBLUE);

                juego->cooldownDisparoP2 = 0.35f;
                break;
            }
        }
    }

    for (int b = 0; b < MAX_BALAS_JUGADOR; b++)
    {
        if (!juego->balasP2[b].activa)
        {
            continue;
        }

        juego->balasP2[b].rect.x += juego->balasP2[b].vx * dt;
        juego->balasP2[b].rect.y += juego->balasP2[b].vy * dt;

        if (juego->balasP2[b].rect.y < 62.0f || juego->balasP2[b].rect.x < 0 || juego->balasP2[b].rect.x > ANCHO_PANTALLA)
        {
            juego->balasP2[b].activa = false;
            continue;
        }

        /* for (int s = 0; s < MAX_ESCUDOS; s++)
         {
             if (juego->escudos[s].vida > 0 && CheckCollisionRecs(juego->balasP2[b].rect, juego->escudos[s].rect))
             {
                 juego->balasP2[b].activa = false;
                 juego->escudos[s].vida--;
                 break;
             }
         }*/

        if (!juego->balasP2[b].activa)
        {
            continue;
        }

        for (int i = 0; i < juego->totalEnemigos; i++)
        {
            if (juego->enemigos[i].activo && CheckCollisionRecs(juego->balasP2[b].rect, juego->enemigos[i].rect))
            {

                if (juego->enemigos[i].tipo == ENEMIGO_EXPLOSIVO)
                {
                    if (juego->enemigos[i].vida - juego->balasP2[b].dano <= 0)
                    {

                        Vector2 centro = {juego->enemigos[i].rect.x + juego->enemigos[i].rect.width / 2.0f, juego->enemigos[i].rect.y + juego->enemigos[i].rect.height / 2.0f};
                        explosion(juego, centro);
                    }
                }

                juego->balasP2[b].activa = false;
                juego->enemigos[i].vida -= juego->balasP2[b].dano;

                if (juego->enemigos[i].vida <= 0)
                {
                    PlaySound(juego->sonidoExplosion);

                    if (juego->enemigos[i].tipo == ENEMIGO_DIVISIBLE && !juego->enemigos[i].pequeno)
                    {
                        dividir_enemigo(juego, i);
                    }

                    juego->enemigos[i].activo = false;

                    switch (juego->enemigos[i].tipo)
                    {
                    case ENEMIGO_BASICO:
                        juego->puntosP2 += 100;
                        break;

                    case ENEMIGO_RAPIDO:
                        juego->puntosP2 += 150;
                        break;

                    case ENEMIGO_OFENSIVO:
                        juego->puntosP2 += 200;
                        break;

                    case ENEMIGO_EXPLOSIVO:
                        juego->puntosP2 += 250;
                        break;

                    case ENEMIGO_DIVISIBLE:
                        juego->puntosP2 += 300;
                        break;
                    }

                    if (juego->puntosP2 > juego->puntuacionMax)
                    {
                        juego->puntuacionMax = juego->puntosP2;
                    }
                }

                break;
            }
        }
    }
}

void dibujar_jugador2(const datosJuego *juego)
{
    if (juego->modoJugadores != 2 || juego->vidasP2 <= 0)
    {
        return;
    }

    DrawTexturePro(
        juego->texturaNaveP2,
        (Rectangle){0, 0, (float)juego->texturaNaveP2.width, (float)juego->texturaNaveP2.height},
        juego->naveP2,
        (Vector2){0, 0},
        0.0f,
        WHITE);

    for (int b = 0; b < MAX_BALAS_JUGADOR; b++)
    {
        if (juego->balasP2[b].activa)
        {
            DrawRectangleRec(juego->balasP2[b].rect, juego->balasP2[b].color);
        }
    }

    if (juego->tipoDisparoP2 != DISPARO_NORMAL)
    {
        const char *nombrePower = "";

        if (juego->tipoDisparoP2 == DISPARO_DOBLE)
            nombrePower = "DOBLE";
        else if (juego->tipoDisparoP2 == DISPARO_TRIPLE)
            nombrePower = "TRIPLE";
        else if (juego->tipoDisparoP2 == DISPARO_RAPIDO)
            nombrePower = "RAPIDO";
        else if (juego->tipoDisparoP2 == DISPARO_POTENTE)
            nombrePower = "POTENTE";

        DrawText(
            TextFormat("POWER P2: %s (%.1fs)", nombrePower, juego->tiempoPowerUpP2),
            ANCHO_PANTALLA - 250,
            ALTO_PANTALLA - 30,
            18,
            SKYBLUE);
    }
}

#endif
