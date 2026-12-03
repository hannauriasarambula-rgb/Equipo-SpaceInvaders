// LENGUAJE C PROYECTO FINAL
// jugadorDosLibreria.h

#ifndef MODO1_H
#define MODO1_H

// #include "spaceLibreria.h"
#include "enemigosLibreria.h"
#include "jugadorDosLibreria.h"

void crear_bala_jugador1(datosJuego *juego, float x, float y, float ancho, float alto, float vx, float vy, int dano, Color color);
void generar_powerup(datosJuego *juego);
void iniciar_nivel(datosJuego *juego, int nivel);
void actualizar_partida(datosJuego *juego, float dt);
void dibujar_partida(const datosJuego *juego);
void actualizar_jugador1(datosJuego *juego, float dt);
void actu_colisiones_explosiones(datosJuego *juego);
void actu_powerups(datosJuego *juego, float dt);
void tiempo_partida(datosJuego *juego, float dt);
void actu_balas_enemigos(datosJuego *juego, float dt);
void actualizar_enemigos(datosJuego *juego, float dt);
void colision_enemigo_escudo(datosJuego *juego);

void crear_bala_jugador1(datosJuego *juego, float x, float y, float ancho, float alto, float vx, float vy, int dano, Color color)
{
    for (int i = 0; i < MAX_BALAS_JUGADOR; i++)
    {
        if (!juego->balasP1[i].activa)
        {
            juego->balasP1[i].rect = (Rectangle){x, y, ancho, alto};
            juego->balasP1[i].vx = vx;
            juego->balasP1[i].vy = vy;
            juego->balasP1[i].dano = dano;
            juego->balasP1[i].color = color;
            juego->balasP1[i].activa = true;
            break;
        }
    }
}

void generar_powerup(datosJuego *juego)
{
    for (int i = 0; i < MAX_POWERUPS; i++)
    {
        if (!juego->powerups[i].activo)
        {
            float posX = 40.0f + (float)(rand() % (ANCHO_PANTALLA - 100));
            juego->powerups[i].rect = (Rectangle){posX, 65.0f, 24.0f, 24.0f};
            juego->powerups[i].tipo = (TipoDisparo)(1 + rand() % 4);
            juego->powerups[i].activo = true;
            break;
        }
    }
}

void iniciar_nivel(datosJuego *juego, int nivel)
{
    if (nivel == 1)
    {
        juego->puntosP1 = 0;
        juego->vidasP1 = 3;

        juego->puntosP2 = 0;
        juego->vidasP2 = 3;

        iniciar_escudo(juego);
    }
    else
    {
        if (nivel == 2)
        {
            juego->vidasP1 = 3;
            juego->vidasP2 = 3;
            iniciar_escudo(juego);
        }
        else
        {
            juego->vidasP1 = 3;
            juego->vidasP2 = 3;
            iniciar_escudo(juego);
        }
    }

    juego->nivelActual = nivel;
    juego->tiempoRestante = 90.0f;
    juego->direccEnemigos = 1.0f;
    switch (nivel)
    {
    case 1:
        juego->velocidadEnemigos = 60.0f;
        break;

    case 2:
        juego->velocidadEnemigos = 75.0f;
        break;

    case 3:
        juego->velocidadEnemigos = 45.0f;
        break;
    }

    juego->temporizadorDisparoEnemigo = 1.2f;

    if (juego->modoJugadores == 2)
    {
        // P2
        juego->naveP2 = (Rectangle){250.0f, 520.0f, 50.0f, 50.0f};
        juego->tipoDisparoP2 = DISPARO_NORMAL;
        juego->tiempoPowerUpP2 = 0.0f;
        juego->cooldownDisparoP2 = 0.0f;

        // P1
        juego->nave = (Rectangle){500.0f, 520.0f, 50.0f, 50.0f};
        juego->tipoDisparoP1 = DISPARO_NORMAL;
        juego->tiempoPowerUpP1 = 0.0f;
        juego->cooldownDisparoP1 = 0.0f;

        for (int i = 0; i < MAX_BALAS_JUGADOR; i++)
        {
            juego->balasP1[i].activa = false;
            juego->balasP2[i].activa = false;
        }
    }
    else
    {
        juego->nave = (Rectangle){375.0f, 520.0f, 50.0f, 50.0f};
        juego->tipoDisparoP1 = DISPARO_NORMAL;
        juego->tiempoPowerUpP1 = 0.0f;
        juego->cooldownDisparoP1 = 0.0f;

        for (int i = 0; i < MAX_BALAS_JUGADOR; i++)
        {
            juego->balasP1[i].activa = false;
        }
    }

    juego->temporizadorSpawnPowerUp = 6.0f;

    for (int i = 0; i < MAX_POWERUPS; i++)
    {
        juego->powerups[i].activo = false;
    }

    for (int i = 0; i < MAX_BALAS_ENEMIGAS; i++)
    {
        juego->balasEnemigas[i].activa = false;
    }

    for (int i = 0; i < MAX_ENEMIGOS; i++)
    {
        juego->explosiones[i].activa = false;
    }

    int filas, columnas;
    float inicioX, espaciadoX;

    switch (nivel)
    {
    case 1:
        filas = 3;
        columnas = 5;
        inicioX = 120.0f;
        espaciadoX = 75.0f;
        break;

    case 2:
        filas = 3;
        columnas = 10;
        inicioX = 60.0f;
        espaciadoX = 65.0f;
        juego->velocidadBala = 750.0f;
        break;

    case 3:
        filas = 5;
        columnas = 10;
        inicioX = 60.0f;
        espaciadoX = 65.0f;
        juego->velocidadBala = 1000.0f;
        break;
    }

    juego->totalEnemigos = filas * columnas;

    for (int i = 0; i < MAX_ENEMIGOS; i++)
    {
        juego->enemigos[i].activo = false;
    }

    int indice = 0;
    float fj;

    for (int j = 0; j < filas; j++)
    {
        fj = j;

        for (int l = 0; l < columnas; l++)
        {
            juego->enemigos[indice].rect = (Rectangle){inicioX + l * espaciadoX, 85 + fj * 38, 36, 24};
            configurar_enemigo(juego, indice, nivel);
            indice++;
        }
    }
}

void actualizar_partida(datosJuego *juego, float dt)
{

    actualizar_jugador1(juego, dt);

    if (juego->modoJugadores == 2)
    {
        actualizar_jugador2(juego, dt);
    }

    actu_colisiones_explosiones(juego);

    actualizar_explosiones(juego, dt);

    actu_powerups(juego, dt);

    tiempo_partida(juego, dt);

    if (juego->estadoActual != PANTALLA_JUEGO)
        return;

    actualizar_enemigos(juego, dt);

    if (juego->estadoActual != PANTALLA_JUEGO)
        return;

    actu_balas_enemigos(juego, dt);

    if (juego->estadoActual != PANTALLA_JUEGO)
        return;

    if (juego->vidasP1 <= 0 && (juego->modoJugadores == 1 || juego->vidasP2 <= 0))
    {
        juego->estadoActual = PANTALLA_GAMEOVER;
        StopMusicStream(juego->musicaFondo);
        PlaySound(juego->sonidogameover);
        return;
    }

    if (IsKeyPressed(KEY_BACKSPACE))
    {
        PlaySound(juego->sonidoboton);
        juego->estadoActual = PANTALLA_INICIO;
    }
}

void actualizar_jugador1(datosJuego *juego, float dt)
{

    if (juego->vidasP1 > 0)
    {
        if (IsKeyDown(KEY_LEFT))
            juego->nave.x -= juego->velocidadNave * dt;

        if (IsKeyDown(KEY_RIGHT))
            juego->nave.x += juego->velocidadNave * dt;

        if (juego->nave.x < 10)
        {
            juego->nave.x = 10;
        }
        if (juego->nave.x > ANCHO_PANTALLA - 60)
        {
            juego->nave.x = ANCHO_PANTALLA - 60;
        }

        if (juego->tipoDisparoP1 != DISPARO_NORMAL)
        {
            juego->tiempoPowerUpP1 -= dt;

            if (juego->tiempoPowerUpP1 <= 0.0f)
            {
                juego->tipoDisparoP1 = DISPARO_NORMAL;
                juego->tiempoPowerUpP1 = 0.0f;
            }
        }

        if (juego->cooldownDisparoP1 > 0.0f)
        {
            juego->cooldownDisparoP1 -= dt;
        }

        if (IsKeyPressed(KEY_UP) && juego->cooldownDisparoP1 <= 0.0f)
        {
            float centroX, posY;

            centroX = juego->nave.x + (juego->nave.width / 2.0f) - 2.0f;
            posY = juego->nave.y - 12.0f;

            PlaySound(juego->sonidoDisparo);

            switch (juego->tipoDisparoP1)
            {
            case DISPARO_DOBLE:
                crear_bala_jugador1(juego, centroX - 14.0f, posY, 4.0f, 12.0f, 0.0f, -juego->velocidadBala, 1, YELLOW);
                crear_bala_jugador1(juego, centroX + 14.0f, posY, 4.0f, 12.0f, 0.0f, -juego->velocidadBala, 1, YELLOW);
                juego->cooldownDisparoP1 = 0.35f;
                break;

            case DISPARO_TRIPLE:
                crear_bala_jugador1(juego, centroX, posY, 4.0f, 12.0f, -180.0f, -juego->velocidadBala, 1, PURPLE);
                crear_bala_jugador1(juego, centroX, posY, 4.0f, 12.0f, 0.0f, -juego->velocidadBala, 1, PURPLE);
                crear_bala_jugador1(juego, centroX, posY, 4.0f, 12.0f, 180.0f, -juego->velocidadBala, 1, PURPLE);
                juego->cooldownDisparoP1 = 0.40f;
                break;

            case DISPARO_RAPIDO:
                crear_bala_jugador1(juego, centroX, posY, 4.0f, 14.0f, 0.0f, -juego->velocidadBala * 1.5f, 1, ORANGE);
                juego->cooldownDisparoP1 = 0.14f;
                break;

            case DISPARO_POTENTE:
                crear_bala_jugador1(juego, centroX - 2.0f, posY, 8.0f, 16.0f, 0.0f, -juego->velocidadBala, 3, PINK);
                juego->cooldownDisparoP1 = 0.45f;
                break;

            case DISPARO_NORMAL:
            default:
                crear_bala_jugador1(juego, centroX, posY, 4.0f, 12.0f, 0.0f, -juego->velocidadBala, 1, GREEN);
                juego->cooldownDisparoP1 = 0.35f;
                break;
            }
        }
    }

    for (int b = 0; b < MAX_BALAS_JUGADOR; b++)
    {
        if (!juego->balasP1[b].activa)
        {
            continue;
        }

        juego->balasP1[b].rect.x += juego->balasP1[b].vx * dt;
        juego->balasP1[b].rect.y += juego->balasP1[b].vy * dt;

        if (juego->balasP1[b].rect.y < 62.0f || juego->balasP1[b].rect.x < 0 || juego->balasP1[b].rect.x > ANCHO_PANTALLA)
        {
            juego->balasP1[b].activa = false;
            continue;
        }

        if (!juego->balasP1[b].activa)
        {
            continue;
        }

        for (int i = 0; i < juego->totalEnemigos; i++)
        {
            if (juego->enemigos[i].activo && CheckCollisionRecs(juego->balasP1[b].rect, juego->enemigos[i].rect))
            {

                if (juego->enemigos[i].tipo == ENEMIGO_EXPLOSIVO)
                {
                    if (juego->enemigos[i].vida - juego->balasP1[b].dano <= 0)
                    {

                        Vector2 centro = {juego->enemigos[i].rect.x + juego->enemigos[i].rect.width / 2.0f, juego->enemigos[i].rect.y + juego->enemigos[i].rect.height / 2.0f};
                        explosion(juego, centro);
                    }
                }

                juego->balasP1[b].activa = false;
                juego->enemigos[i].vida -= juego->balasP1[b].dano;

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
                        juego->puntosP1 += 100;
                        break;

                    case ENEMIGO_RAPIDO:
                        juego->puntosP1 += 150;
                        break;

                    case ENEMIGO_OFENSIVO:
                        juego->puntosP1 += 200;
                        break;

                    case ENEMIGO_EXPLOSIVO:
                        juego->puntosP1 += 250;
                        break;

                    case ENEMIGO_DIVISIBLE:
                        juego->puntosP1 += 300;
                        break;
                    }

                    if (juego->puntosP1 > juego->puntuacionMax)
                    {
                        juego->puntuacionMax = juego->puntosP1;
                    }
                }
                break;
            }
        }
    }
}

void actu_colisiones_explosiones(datosJuego *juego)
{
    for (int i = 0; i < MAX_ENEMIGOS; i++)
    {
        if (!juego->explosiones[i].activa)
            continue;

        if (juego->vidasP1 > 0 && CheckCollisionCircleRec(juego->explosiones[i].centro, juego->explosiones[i].radio, juego->nave))
        {
            juego->vidasP1--;
            PlaySound(juego->sonidoDanio);

            if (juego->vidasP1 <= 0)
            {
                juego->vidasP1 = 0;
                juego->tipoDisparoP1 = DISPARO_NORMAL;
                juego->tiempoPowerUpP1 = 0.0f;
            }
        }

        if (juego->modoJugadores == 2 && juego->vidasP2 > 0 && CheckCollisionCircleRec(juego->explosiones[i].centro, juego->explosiones[i].radio, juego->naveP2))
        {
            juego->vidasP2--;
            PlaySound(juego->sonidoDanio);

            if (juego->vidasP2 <= 0)
            {
                juego->vidasP2 = 0;
                juego->tipoDisparoP2 = DISPARO_NORMAL;
                juego->tiempoPowerUpP2 = 0.0f;
            }
        }
    }
}

void actu_powerups(datosJuego *juego, float dt)
{
    juego->temporizadorSpawnPowerUp -= dt;
    if (juego->temporizadorSpawnPowerUp <= 0.0f)
    {
        generar_powerup(juego);
        juego->temporizadorSpawnPowerUp = 8.0f + (float)(rand() % 5);
    }

    for (int p = 0; p < MAX_POWERUPS; p++)
    {
        if (!juego->powerups[p].activo)
            continue;

        juego->powerups[p].rect.y += 140.0f * dt;

        if (juego->vidasP1 > 0 && CheckCollisionRecs(juego->powerups[p].rect, juego->nave))
        {
            PlaySound(juego->sonidopotenciador);
            juego->tipoDisparoP1 = juego->powerups[p].tipo;
            juego->tiempoPowerUpP1 = 7.0f;
            juego->powerups[p].activo = false;
        }
        else
        {
            if (juego->modoJugadores == 2 && juego->vidasP2 > 0 && CheckCollisionRecs(juego->powerups[p].rect, juego->naveP2))
            {
                PlaySound(juego->sonidopotenciador);
                juego->tipoDisparoP2 = juego->powerups[p].tipo;
                juego->tiempoPowerUpP2 = 7.0f;
                juego->powerups[p].activo = false;
            }
            else
            {
                if (juego->powerups[p].rect.y > ALTO_PANTALLA)
                {
                    juego->powerups[p].activo = false;
                }
            }
        }
    }
}

void tiempo_partida(datosJuego *juego, float dt)
{
    juego->tiempoRestante -= dt;
    if (juego->tiempoRestante <= 0.0f)
    {
        juego->tiempoRestante = 0.0f;
        juego->estadoActual = PANTALLA_GAMEOVER;
        StopMusicStream(juego->musicaFondo);
        PlaySound(juego->sonidogameover);
    }
}

void actualizar_enemigos(datosJuego *juego, float dt)
{
    bool tocaronBorde = false;
    int vivos = 0;

    for (int i = 0; i < juego->totalEnemigos; i++)
    {
        if (juego->enemigos[i].activo)
        {
            vivos++;
        }
    }

    for (int i = 0; i < juego->totalEnemigos; i++)
    {
        if (!juego->enemigos[i].activo)
            continue;

        float incrementoVelocidad = (juego->totalEnemigos - vivos) * 2.0f;

        juego->enemigos[i].rect.x += (juego->enemigos[i].velocidad + incrementoVelocidad) * juego->direccEnemigos * dt;

        if (juego->enemigos[i].rect.x <= 20.0f || juego->enemigos[i].rect.x + juego->enemigos[i].rect.width >= ANCHO_PANTALLA - 20.0f)
        {
            tocaronBorde = true;
        }
    }

    if (vivos == 0)
    {
        if (juego->nivelActual < 3)
        {
            StopMusicStream(juego->musicaFondo);
            juego->tiempoTrans = 2.0f;
            PlaySound(juego->sonidocambionivel);
            juego->estadoActual = PANTALLA_NIVEL;
        }
        else
        {
            StopMusicStream(juego->musicaFondo);
            PlaySound(juego->sonidovictoria);
            juego->estadoActual = PANTALLA_VICTORIA;
        }
        return;
    }

    if (tocaronBorde)
    {
        juego->direccEnemigos *= -1.0f;

        for (int i = 0; i < juego->totalEnemigos; i++)
        {
            if (juego->enemigos[i].activo)
            {
                juego->enemigos[i].rect.y += 10.0f;

                if ((juego->vidasP1 > 0 && juego->enemigos[i].rect.y + juego->enemigos[i].rect.height >= juego->nave.y) || (juego->modoJugadores == 2 && juego->vidasP2 > 0 && juego->enemigos[i].rect.y + juego->enemigos[i].rect.height >= juego->naveP2.y))
                {
                    juego->estadoActual = PANTALLA_GAMEOVER;
                    StopMusicStream(juego->musicaFondo);
                    PlaySound(juego->sonidogameover);
                    return;
                }
                if (juego->enemigos[i].rect.y + juego->enemigos[i].rect.height >= ALTO_PANTALLA)
                {
                    juego->estadoActual = PANTALLA_GAMEOVER;
                    StopMusicStream(juego->musicaFondo);
                    PlaySound(juego->sonidogameover);
                    return;
                }
            }
        }
    }
}

void actu_balas_enemigos(datosJuego *juego, float dt)
{
    juego->temporizadorDisparoEnemigo -= dt;
    if (juego->temporizadorDisparoEnemigo <= 0)
    {
        disparar_bala_enemiga(juego);
        juego->temporizadorDisparoEnemigo = 1.4f - (juego->nivelActual * 0.25f);
    }

    for (int b = 0; b < MAX_BALAS_ENEMIGAS; b++)
    {
        if (!juego->balasEnemigas[b].activa)
            continue;

        juego->balasEnemigas[b].rect.y += 300.0f * dt;

        if (juego->balasEnemigas[b].rect.y > ALTO_PANTALLA)
        {
            juego->balasEnemigas[b].activa = false;
            continue;
        }

        for (int s = 0; s < MAX_ESCUDOS; s++)
        {
            if (juego->escudos[s].vida > 0 && CheckCollisionRecs(juego->balasEnemigas[b].rect, juego->escudos[s].rect))
            {
                PlaySound(juego->sonidoDanio);
                juego->balasEnemigas[b].activa = false;
                juego->escudos[s].vida--;
                break;
            }
        }

        colision_enemigo_escudo(juego);

        if (juego->modoJugadores == 1 && juego->vidasP1 > 0 && juego->balasEnemigas[b].activa && CheckCollisionRecs(juego->balasEnemigas[b].rect, juego->nave))
        {
            juego->balasEnemigas[b].activa = false;
            //  juego->vidasP1--;
            juego->vidasP1 -= juego->balasEnemigas[b].dano;

            PlaySound(juego->sonidoDanio);

            if (juego->vidasP1 <= 0)
            {
                juego->vidasP1 = 0;
                juego->estadoActual = PANTALLA_GAMEOVER;
                StopMusicStream(juego->musicaFondo);
                PlaySound(juego->sonidogameover);
                return;
            }
        }
        else
        {
            if (juego->modoJugadores == 2 && juego->vidasP1 > 0 && juego->balasEnemigas[b].activa && CheckCollisionRecs(juego->balasEnemigas[b].rect, juego->nave))
            {
                juego->balasEnemigas[b].activa = false;
                // juego->vidasP1--;
                juego->vidasP1 -= juego->balasEnemigas[b].dano;

                PlaySound(juego->sonidoDanio);

                if (juego->vidasP1 <= 0)
                {
                    juego->vidasP1 = 0;
                    juego->tipoDisparoP1 = DISPARO_NORMAL;
                    juego->tiempoPowerUpP1 = 0.0f;
                }
            }
            else
            {
                if (juego->modoJugadores == 2 && juego->vidasP2 > 0 && juego->balasEnemigas[b].activa && CheckCollisionRecs(juego->balasEnemigas[b].rect, juego->naveP2))
                {
                    juego->balasEnemigas[b].activa = false;
                    //  juego->vidasP2--;
                    juego->vidasP2 -= juego->balasEnemigas[b].dano;

                    PlaySound(juego->sonidoDanio);

                    if (juego->vidasP2 <= 0)
                    {
                        juego->vidasP2 = 0;
                        juego->tipoDisparoP2 = DISPARO_NORMAL;
                        juego->tiempoPowerUpP2 = 0.0f;
                    }
                }
            }
        }

        if (juego->modoJugadores == 2 && juego->vidasP1 <= 0 && juego->vidasP2 <= 0)
        {
            juego->estadoActual = PANTALLA_GAMEOVER;
            StopMusicStream(juego->musicaFondo);
            PlaySound(juego->sonidogameover);
            return;
        }
    }
}

void dibujar_partida(const datosJuego *juego)
{
    DrawText("SCORE P1", 30, 12, 18, WHITE);
    DrawText(TextFormat("<%05d>", juego->puntosP1), 30, 34, 20, GREEN);

    if (juego->modoJugadores == 2)
    {
        DrawText("SCORE P2", 160, 12, 18, WHITE);
        DrawText(TextFormat("<%05d>", juego->puntosP2), 160, 34, 20, SKYBLUE);
    }

    const char *textoMax = "MAX";
    DrawText(textoMax, (ANCHO_PANTALLA - MeasureText(textoMax, 18)) / 2, 12, 18, WHITE);
    const char *valMax = TextFormat("<%05d>", juego->puntuacionMax);
    DrawText(valMax, (ANCHO_PANTALLA - MeasureText(valMax, 20)) / 2, 34, 20, YELLOW);

    int min = (int)juego->tiempoRestante / 60;
    int seg = (int)juego->tiempoRestante % 60;

    DrawText("TIEMPO", ANCHO_PANTALLA - 120, 12, 18, WHITE);
    DrawText(TextFormat("%02d:%02d", min, seg), ANCHO_PANTALLA - 120, 34, 20, WHITE);
    DrawLine(20, 62, ANCHO_PANTALLA - 20, 62, DARKGREEN);

    const char *txtAudio = juego->muteado ? "[M] SONIDO: OFF" : "[M] SONIDO: ON";
    Color colorAudio = juego->muteado ? RED : GRAY;
    DrawText(txtAudio, ANCHO_PANTALLA - MeasureText(txtAudio, 16) - 20, 65, 16, colorAudio);

    const char *mensajeBACKSPACE = "[BACKSPACE] MENU";
    DrawText(mensajeBACKSPACE, 20, 65, 16, LIGHTGRAY);
    dibujar_enemigos(juego);
    dibujar_explosiones(juego);

    for (int i = 0; i < MAX_ESCUDOS; i++)
    {
        if (juego->escudos[i].vida > 0)
        {
            Texture2D textura;

            switch (juego->escudos[i].vida)
            {
            case 4:
                textura = juego->texturaEscudo;
                break;

            case 3:
                textura = juego->texturaEscudo;
                break;

            case 2:
                textura = juego->texturaEscudo2;
                break;

            case 1:
                textura = juego->texturaEscudo3;
                break;

            default:
                continue;
            }

            DrawTexturePro(textura, (Rectangle){0, 0, (float)textura.width, (float)textura.height}, juego->escudos[i].rect, (Vector2){0, 0}, 0.0f, WHITE);
        }
    }

    for (int b = 0; b < MAX_BALAS_ENEMIGAS; b++)
    {
        if (juego->balasEnemigas[b].activa)
        {
            DrawRectangleRec(juego->balasEnemigas[b].rect, ORANGE);
        }
    }

    for (int p = 0; p < MAX_POWERUPS; p++)
    {
        if (!juego->powerups[p].activo)
            continue;

        Color cPower = WHITE;
        const char *letra = "?";

        if (juego->powerups[p].tipo == DISPARO_DOBLE)
        {
            cPower = YELLOW;
            letra = "D";
        }
        else if (juego->powerups[p].tipo == DISPARO_TRIPLE)
        {
            cPower = PURPLE;
            letra = "T";
        }
        else if (juego->powerups[p].tipo == DISPARO_RAPIDO)
        {
            cPower = ORANGE;
            letra = "R";
        }
        else if (juego->powerups[p].tipo == DISPARO_POTENTE)
        {
            cPower = PINK;
            letra = "P";
        }

        DrawRectangleRounded(juego->powerups[p].rect, 0.3f, 6, cPower);
        DrawText(letra, (int)juego->powerups[p].rect.x + 6, (int)juego->powerups[p].rect.y + 3, 18, BLACK);
    }

    if (juego->vidasP1 > 0)
    {
        DrawTexturePro(juego->texturaNave, (Rectangle){0, 0, (float)juego->texturaNave.width, (float)juego->texturaNave.height}, juego->nave, (Vector2){0, 0}, 0.0f, WHITE);
    }

    for (int b = 0; b < MAX_BALAS_JUGADOR; b++)
    {
        if (juego->balasP1[b].activa)
        {
            DrawRectangleRec(juego->balasP1[b].rect, juego->balasP1[b].color);
        }
    }

    DrawText(TextFormat("P1 V %d", juego->vidasP1), 30, ALTO_PANTALLA - 30, 20, GREEN);

    if (juego->modoJugadores == 2)
    {
        DrawText(TextFormat("P2 V %d", juego->vidasP2), 130, ALTO_PANTALLA - 30, 20, SKYBLUE);
    }

    if (juego->tipoDisparoP1 != DISPARO_NORMAL)
    {
        const char *nombrePower = "";
        if (juego->tipoDisparoP1 == DISPARO_DOBLE)
            nombrePower = "DOBLE";
        else if (juego->tipoDisparoP1 == DISPARO_TRIPLE)
            nombrePower = "TRIPLE";
        else if (juego->tipoDisparoP1 == DISPARO_RAPIDO)
            nombrePower = "RAPIDO";
        else if (juego->tipoDisparoP1 == DISPARO_POTENTE)
            nombrePower = "POTENTE";

        DrawText(TextFormat("POWER P1: %s (%.1fs)", nombrePower, juego->tiempoPowerUpP1), ANCHO_PANTALLA - 430, ALTO_PANTALLA - 30, 18, GREEN);
    }
}

void colision_enemigo_escudo(datosJuego *juego)
{
    for (int i = 0; i < juego->totalEnemigos; i++)
    {
        if (!juego->enemigos[i].activo)
        {
            continue;
        }

        for (int s = 0; s < MAX_ESCUDOS; s++)
        {
            if (juego->escudos[s].vida > 0 &&
                CheckCollisionRecs(juego->enemigos[i].rect, juego->escudos[s].rect))
            {
                juego->escudos[s].vida = 0;
            }
        }
    }
}

#endif
