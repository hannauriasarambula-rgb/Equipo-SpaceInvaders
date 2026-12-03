// LENGUAJE C PROYECTO FINAL
// spaceinvaders.cpp

#include "spaceLibreria.h"
#include "jugadorUnoLibreria.h"
#include "jugadorDosLibreria.h"
#include "recordsLibreria.h"

void iniciar_escudo(datosJuego *juego);
void disparar_bala_enemiga(datosJuego *juego);
Texture2D cargar_sprite_limpio(const char *ruta, int ancho, int alto);
void iniciar_juego(datosJuego *juego);
void dibujar_alien_deco(const char *sprite[8], int posX, int posY, int escala, Color color);
void dibujar_menu(const datosJuego *juego);
void actualizar_menu(datosJuego *juego);

int main(void)
{

    srand((unsigned int)time(NULL));

    SetConfigFlags(FLAG_FULLSCREEN_MODE);
    InitWindow(ANCHO_PANTALLA, ALTO_PANTALLA, "Space Invaders");

    SetTargetFPS(60);
    InitAudioDevice();

    int ancho = GetScreenWidth();
    int alto = GetScreenHeight();

    SetMouseScale((float)ANCHO_PANTALLA / ancho, (float)ALTO_PANTALLA / alto);

    datosJuego juego;
    iniciar_juego(&juego);

    RenderTexture2D pantallaVirtual = LoadRenderTexture(ANCHO_PANTALLA, ALTO_PANTALLA);

    while (!WindowShouldClose())
    {
        float tiempoFps = GetFrameTime();
        UpdateMusicStream(juego.musicaFondo);

        if (IsKeyPressed(KEY_M))
        {
            juego.muteado = !juego.muteado;
            SetMasterVolume(juego.muteado ? 0.0f : 1.0f);
        }

        switch (juego.estadoActual)
        {
        case PANTALLA_INICIO:
            actualizar_menu(&juego);
            break;

        case PANTALLA_JUEGO:
            actualizar_partida(&juego, tiempoFps);
            break;

        case PANTALLA_NIVEL:

            juego.tiempoTrans -= tiempoFps;
            if (juego.tiempoTrans <= 0)
            {
                iniciar_nivel(&juego, juego.nivelActual + 1);
                StopMusicStream(juego.musicaFondo);
                PlayMusicStream(juego.musicaFondo);
                juego.estadoActual = PANTALLA_JUEGO;
            }
            break;

        case PANTALLA_GAMEOVER:
            if (!juego.nombrescapturados)
            {
                juego.estadoFinal = PANTALLA_GAMEOVER;
                juego.jugadornombre = 1;
                juego.nombreP1[0] = '\0';
                juego.nombreP2[0] = '\0';
                juego.estadoActual = PANTALLA_NOMBRE;
            }
            else if (IsKeyPressed(KEY_ENTER))
            {
                PlaySound(juego.sonidoboton);
                StopMusicStream(juego.musicaFondo);
                PlayMusicStream(juego.musicaFondo);

                juego.nombrescapturados = false;
                juego.estadoActual = PANTALLA_INICIO;
            }
            break;

        case PANTALLA_VICTORIA:
            if (!juego.nombrescapturados)
            {
                juego.estadoFinal = PANTALLA_VICTORIA;
                juego.jugadornombre = 1;
                juego.nombreP1[0] = '\0';
                juego.nombreP2[0] = '\0';
                juego.estadoActual = PANTALLA_NOMBRE;
            }
            else if (IsKeyPressed(KEY_ENTER))
            {
                PlaySound(juego.sonidoboton);
                StopMusicStream(juego.musicaFondo);
                PlayMusicStream(juego.musicaFondo);

                juego.nombrescapturados = false;
                juego.estadoActual = PANTALLA_INICIO;
            }
            break;
        case PANTALLA_RECORDS:
            if (IsKeyPressed(KEY_ENTER))
            {
                PlaySound(juego.sonidoboton);
                juego.estadoActual = PANTALLA_INICIO;
            }
            break;
        case PANTALLA_NOMBRE:
            nombre_records(&juego);
            if (IsKeyPressed(KEY_ENTER))
            {

                PlaySound(juego.sonidoboton);

                if (juego.jugadornombre == 1)
                {
                    if (juego.nombreP1[0] != '\0')
                    {
                        if (juego.modoJugadores == 2)
                        {
                            juego.jugadornombre = 2;
                        }
                        else
                        {
                            actualizar_registros(juego.nombreP1, juego.puntosP1, &juego);

                            juego.nombrescapturados = true;
                            juego.estadoActual = juego.estadoFinal;
                        }
                    }
                }
                else
                {
                    if (juego.nombreP2[0] != '\0')
                    {
                        actualizar_registros(juego.nombreP1, juego.puntosP1, &juego);
                        actualizar_registros(juego.nombreP2, juego.puntosP2, &juego);

                        juego.nombrescapturados = true;
                        juego.estadoActual = juego.estadoFinal;
                    }
                }
            }
            break;
        }

        BeginDrawing();
        BeginTextureMode(pantallaVirtual);
        ClearBackground(BLACK);

        switch (juego.estadoActual)
        {
        case PANTALLA_INICIO:

            dibujar_menu(&juego);
            break;

        case PANTALLA_JUEGO:

            dibujar_partida(&juego);
            dibujar_jugador2(&juego);

            break;

        case PANTALLA_NIVEL:

            DrawText(TextFormat("NIVEL %d", juego.nivelActual + 1), 320, 280, 40, YELLOW);
            break;

        case PANTALLA_GAMEOVER:

            DrawText("GAME OVER", 270, 210, 45, RED);

            DrawText(TextFormat("JUGADOR 1: %d", juego.puntosP1), (ANCHO_PANTALLA - MeasureText(TextFormat("JUGADOR 1: %d", juego.puntosP1), 25)) / 2, 280, 25, WHITE);

            if (juego.modoJugadores == 2)
            {

                DrawText(TextFormat("JUGADOR 2: %d", juego.puntosP2),
                         (ANCHO_PANTALLA - MeasureText(TextFormat("JUGADOR 2: %d", juego.puntosP2), 25)) / 2,
                         325, 25, WHITE);

                DrawText("Presiona ENTER para volver al menu",
                         (ANCHO_PANTALLA - MeasureText("Presiona ENTER para volver al menu", 20)) / 2,
                         390, 20, WHITE);
            }
            else
            {
                DrawText("Presiona ENTER para volver al menu", 210, 320, 20, WHITE);
            }
            break;

        case PANTALLA_VICTORIA:

            DrawText("VICTORIA!", 290, 210, 45, GREEN);

            DrawText(TextFormat("JUGADOR 1: %d", juego.puntosP1), (ANCHO_PANTALLA - MeasureText(TextFormat("JUGADOR 1: %d", juego.puntosP1), 25)) / 2, 280, 25, WHITE);

            if (juego.modoJugadores == 2)
            {
                /* DrawText(TextFormat("JUGADOR 2: %d", juego.puntosP2),
                          (ANCHO_PANTALLA - MeasureText(TextFormat("JUGADOR 2: %d", juego.puntosP2), 25)) / 2, 325, 25, WHITE);

                 DrawText("Presiona ENTER para volver al menu", 210, 320, 20, WHITE);*/

                DrawText(TextFormat("JUGADOR 2: %d", juego.puntosP2),
                         (ANCHO_PANTALLA - MeasureText(TextFormat("JUGADOR 2: %d", juego.puntosP2), 25)) / 2,
                         325, 25, WHITE);

                DrawText("Presiona ENTER para volver al menu",
                         (ANCHO_PANTALLA - MeasureText("Presiona ENTER para volver al menu", 20)) / 2,
                         390, 20, WHITE);
            }
            else
            {
                DrawText("Presiona ENTER para volver al menu", 210, 320, 20, WHITE);
            }
            break;
        case PANTALLA_RECORDS:
            dibujar_records(&juego);
            break;
        case PANTALLA_NOMBRE:
            ClearBackground(BLACK);

            if (juego.jugadornombre == 1)
            {
                DrawText("JUGADOR 1", (ANCHO_PANTALLA - MeasureText("JUGADOR 1", 35)) / 2, 180, 35, YELLOW);
                DrawText(juego.nombreP1, (ANCHO_PANTALLA - MeasureText(juego.nombreP1, 30)) / 2, 250, 30, WHITE);
            }
            else
            {
                DrawText("JUGADOR 2", (ANCHO_PANTALLA - MeasureText("JUGADOR 2", 35)) / 2, 180, 35, YELLOW);
                DrawText(juego.nombreP2, (ANCHO_PANTALLA - MeasureText(juego.nombreP2, 30)) / 2, 250, 30, WHITE);
            }

            DrawText("Escribe tu nombre", (ANCHO_PANTALLA - MeasureText("Escribe tu nombre", 20)) / 2, 320, 20, WHITE);

            DrawText("Presiona ENTER para continuar", (ANCHO_PANTALLA - MeasureText("Presiona ENTER para continuar", 20)) / 2, 400, 20, WHITE);
            break;
        }

        EndTextureMode();
        ClearBackground(BLACK);

        DrawTexturePro(
            pantallaVirtual.texture,
            (Rectangle){0, 0, ANCHO_PANTALLA, -ALTO_PANTALLA},
            (Rectangle){0, 0, (float)ancho, (float)alto},
            (Vector2){0, 0},
            0.0f,
            WHITE);

        EndDrawing();
    }

    UnloadRenderTexture(pantallaVirtual);

    UnloadTexture(juego.texturaNave);
    UnloadTexture(juego.texturaNaveP2);
    UnloadTexture(juego.texturaPulpo);
    UnloadTexture(juego.texturaCangrejo);
    UnloadTexture(juego.texturaEscudo);
    UnloadTexture(juego.texturaEscudo2);
    UnloadTexture(juego.texturaEscudo3);
    UnloadTexture(juego.texturaEnemigoBasico);
    UnloadTexture(juego.texturaEnemigoRapido);
    UnloadTexture(juego.texturaEnemigoOfensivo);
    UnloadTexture(juego.texturaEnemigoExplosivo);
    UnloadTexture(juego.texturaEnemigoDivisible);

    UnloadMusicStream(juego.musicaFondo);
    UnloadSound(juego.sonidoExplosion);
    UnloadSound(juego.sonidoDisparo);
    UnloadSound(juego.sonidoDanio);
    UnloadSound(juego.sonidoboton);
    UnloadSound(juego.sonidocambionivel);
    UnloadSound(juego.sonidogameover);
    UnloadSound(juego.sonidopotenciador);
    UnloadSound(juego.sonidovictoria);
    UnloadSound(juego.sonidoenemigo);

    CloseAudioDevice();
    CloseWindow();
    return 0;
}

void iniciar_escudo(datosJuego *juego)
{
    float anchoEscudo, altoEscudo, espacio, posX;

    anchoEscudo = 70.0f;
    altoEscudo = 22.0f;
    espacio = (ANCHO_PANTALLA - (MAX_ESCUDOS * anchoEscudo)) / (MAX_ESCUDOS + 1);

    for (int i = 0; i < MAX_ESCUDOS; i++)
    {
        posX = espacio + i * (anchoEscudo + espacio);
        juego->escudos[i].rect = (Rectangle){posX, 465.0f, anchoEscudo, altoEscudo};
        juego->escudos[i].vida = 4;
    }
}

void disparar_bala_enemiga(datosJuego *juego)
{
    int indicesVivos[MAX_ENEMIGOS];
    int cantidadVivos = 0;

    for (int i = 0; i < juego->totalEnemigos; i++)
    {
        if (juego->enemigos[i].activo)
        {
            indicesVivos[cantidadVivos] = i;
            cantidadVivos++;
        }
    }

    if (cantidadVivos == 0)
        return;

    for (int b = 0; b < MAX_BALAS_ENEMIGAS; b++)
    {
        if (!juego->balasEnemigas[b].activa)
        {
            int elegido = indicesVivos[rand() % cantidadVivos];
            Rectangle rEnemigo = juego->enemigos[elegido].rect;

            juego->balasEnemigas[b].activa = true;
            PlaySound(juego->sonidoenemigo);
            juego->balasEnemigas[b].rect = (Rectangle){rEnemigo.x + (rEnemigo.width / 2.0f) - 2.0f, rEnemigo.y + rEnemigo.height, 4.0f, 12.0f};
            break;
        }
    }
}

Texture2D cargar_sprite_limpio(const char *ruta, int ancho, int alto)
{
    Texture2D tex = {0};
    Image img = LoadImage(ruta);
    if (img.data != NULL)
    {
        ImageFormat(&img, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
        ImageColorReplace(&img, WHITE, BLANK);
        ImageAlphaCrop(&img, 0.0f);
        ImageResizeNN(&img, ancho, alto);
        tex = LoadTextureFromImage(img);
        UnloadImage(img);
    }
    return tex;
}

void cargar_puntuacion_maxima(datosJuego *juego)
{
    sTregistro top[MAX_REGISTROS];

    cargar_records(top);

    juego->puntuacionMax = top[0].score;
}

void iniciar_juego(datosJuego *juego)
{
    juego->estadoActual = PANTALLA_INICIO;
    juego->modoJugadores = 1;

    cargar_puntuacion_maxima(juego);

    juego->areaModo1 = (Rectangle){240.0f, 325.0f, 320.0f, 35.0f};
    juego->areaModo2 = (Rectangle){240.0f, 370.0f, 320.0f, 35.0f};
    juego->botonPlay = (Rectangle){305.0f, 465.0f, 190.0f, 55.0f};
    juego->botonSalir = (Rectangle){300.0f, 535.0f, 200.0f, 45.0f};
    juego->botonRecords = (Rectangle){300.0f, 410.0f, 200.0f, 35.0f};

    juego->texturaNave = cargar_sprite_limpio("imagenesJuego/nave_p1.png", 36, 32);
    juego->texturaNaveP2 = cargar_sprite_limpio("imagenesJuego/nave_p2.png", 36, 32);
    juego->texturaEscudo = cargar_sprite_limpio("imagenesJuego/escudo1.png", 36, 32);
    juego->texturaEscudo2 = cargar_sprite_limpio("imagenesJuego/escudo2.png", 36, 32);
    juego->texturaEscudo3 = cargar_sprite_limpio("imagenesJuego/escudo3.png", 36, 32);
    juego->texturaEnemigoBasico = cargar_sprite_limpio("imagenesJuego/enemigoBasico.png", 36, 32);
    juego->texturaEnemigoRapido = cargar_sprite_limpio("imagenesJuego/enemigoRapido.png", 36, 32);
    juego->texturaEnemigoOfensivo = cargar_sprite_limpio("imagenesJuego/enemigoOfensivo.png", 36, 32);
    juego->texturaEnemigoExplosivo = cargar_sprite_limpio("imagenesJuego/enemigoExplosivo.png", 36, 32);
    juego->texturaEnemigoDivisible = cargar_sprite_limpio("imagenesJuego/enemigoDivisible.png", 36, 32);

    juego->nave = (Rectangle){375.0f, 520.0f, 50.0f, 50.0f};
    juego->velocidadNave = 400.0f;
    juego->velocidadBala = 600.0f;
    juego->tipoDisparoP1 = DISPARO_NORMAL;
    juego->tiempoPowerUpP1 = 0.0f;
    juego->cooldownDisparoP1 = 0.0f;
    juego->temporizadorSpawnPowerUp = 6.0f;

    for (int i = 0; i < MAX_BALAS_JUGADOR; i++)
    {
        juego->balasP1[i].activa = false;
    }

    for (int i = 0; i < MAX_POWERUPS; i++)
    {
        juego->powerups[i].activo = false;
    }

    juego->muteado = false;
    juego->musicaFondo = LoadMusicStream("musicaJuego/musicaAmbiente.wav");
    SetMusicVolume(juego->musicaFondo, 0.4f); // Volumen al 40% para no tapar los efectos
    PlayMusicStream(juego->musicaFondo);
    juego->sonidoDisparo = LoadSound("musicaJuego/disparolaser.wav");
    juego->sonidoExplosion = LoadSound("musicaJuego/explosionEnemigo.wav");
    juego->sonidoDanio = LoadSound("musicaJuego/danoJugador.wav");
    juego->sonidoboton = LoadSound("musicaJuego/clickboton.wav");
    juego->sonidocambionivel = LoadSound("musicaJuego/nivelcompletado.wav");
    juego->sonidogameover = LoadSound("musicaJuego/gameOver.wav");
    juego->sonidopotenciador = LoadSound("musicaJuego/potenciador.wav");
    juego->sonidovictoria = LoadSound("musicaJuego/victoria.wav");
    juego->sonidoenemigo = LoadSound("musicaJuego/disparolaserenemigos.wav");

    // RECORDS
    juego->nombreP1[0] = '\0';
    juego->nombreP2[0] = '\0';
    juego->jugadornombre = 1;
    ;
    juego->nombrescapturados = false;
    juego->estadoFinal = PANTALLA_INICIO;
}

void dibujar_alien_deco(const char *sprite[8], int posX, int posY, int escala, Color color)
{
    for (int fila = 0; fila < 8; fila++)
    {
        for (int col = 0; col < 11; col++)
        {
            if (sprite[fila][col] == 'X')
            {
                DrawRectangle(posX + col * escala, posY + fila * escala, escala, escala, color);
            }
        }
    }
}

void dibujar_menu(const datosJuego *juego)
{

    const char *textoEncabezado = "MENU INICIO";
    DrawText(textoEncabezado, (ANCHO_PANTALLA - MeasureText(textoEncabezado, 24)) / 2, 15, 24, GREEN);
    DrawLine(30, 48, ANCHO_PANTALLA - 30, 48, DARKGREEN);

    const char *txtAudio = juego->muteado ? "[M] SONIDO: OFF" : "[M] SONIDO: ON";
    Color colorAudio = juego->muteado ? RED : GRAY;
    DrawText(txtAudio, ANCHO_PANTALLA - MeasureText(txtAudio, 16) - 20, 65, 16, colorAudio);

    const char *txtRecord = "PUNTUACION MAXIMA";
    const char *txtPuntos = TextFormat("<%05d>", juego->puntuacionMax);
    DrawText(txtRecord, (ANCHO_PANTALLA - MeasureText(txtRecord, 20)) / 2, 65, 20, LIGHTGRAY);
    DrawText(txtPuntos, (ANCHO_PANTALLA - MeasureText(txtPuntos, 22)) / 2, 92, 22, WHITE);

    const char *titulo1 = "SPACE";
    int xSpace = (ANCHO_PANTALLA - MeasureText(titulo1, 72)) / 2;
    DrawText(titulo1, xSpace + 4, 144, 72, MAROON);
    DrawText(titulo1, xSpace, 140, 72, RED);

    const char *titulo2 = "INVADERS";
    int xInvaders = (ANCHO_PANTALLA - MeasureText(titulo2, 66)) / 2;
    DrawText(titulo2, xInvaders + 4, 219, 66, ORANGE);
    DrawText(titulo2, xInvaders, 215, 66, YELLOW);

    Color colorModo1 = (juego->modoJugadores == 1) ? YELLOW : LIGHTGRAY;
    Color colorModo2 = (juego->modoJugadores == 2) ? YELLOW : LIGHTGRAY;
    DrawText("> MODO 1 JUGADOR", 255, 330, 24, colorModo1);
    DrawText("> MODO 2 JUGADORES", 255, 375, 24, colorModo2);

    bool sobreRecords = CheckCollisionPointRec(GetMousePosition(), juego->botonRecords);
    const char *txtRecords = "RECORDS";
    DrawRectangleRounded(juego->botonRecords, 0.25f, 10, DARKGRAY);
    int xRecords = juego->botonRecords.x + (juego->botonRecords.width - MeasureText(txtRecords, 24)) / 2;
    DrawText(txtRecords, xRecords, juego->botonRecords.y + 10, 24, sobreRecords ? YELLOW : WHITE);

    bool sobrePlay = CheckCollisionPointRec(GetMousePosition(), juego->botonPlay);
    Rectangle brilloExterior = {juego->botonPlay.x - 6, juego->botonPlay.y - 6, juego->botonPlay.width + 12, juego->botonPlay.height + 12};
    Rectangle rellenoInterior = {juego->botonPlay.x + 5, juego->botonPlay.y + 5, juego->botonPlay.width - 10, juego->botonPlay.height - 10};

    DrawRectangleRounded(brilloExterior, 0.3f, 10, Fade(SKYBLUE, 0.35f));
    DrawRectangleRounded(juego->botonPlay, 0.25f, 10, SKYBLUE);
    DrawRectangleRounded(rellenoInterior, 0.2f, 10, sobrePlay ? SKYBLUE : BLUE);

    const char *txtPlay = "PLAY";
    int xPlay = (ANCHO_PANTALLA - MeasureText(txtPlay, 42)) / 2;
    DrawText(txtPlay, xPlay, 470, 42, DARKBLUE);

    bool sobreSalir = CheckCollisionPointRec(GetMousePosition(), juego->botonSalir);
    DrawRectangleRounded(juego->botonSalir, 0.25f, 10, DARKGRAY);
    const char *txtSalir = "SALIR";
    int xSalir = (ANCHO_PANTALLA - MeasureText(txtSalir, 24)) / 2;
    DrawText(txtSalir, xSalir, 545, 24, sobreSalir ? YELLOW : WHITE);

    DrawTextureEx(juego->texturaEnemigoBasico, (Vector2){65, 115}, 0.0f, 1.8f, WHITE);
    DrawTextureEx(juego->texturaEnemigoRapido, (Vector2){145, 295}, 0.0f, 1.0f, WHITE);
    DrawTextureEx(juego->texturaEnemigoOfensivo, (Vector2){55, 410}, 0.0f, 1.4f, WHITE);

    DrawTextureEx(juego->texturaEnemigoExplosivo, (Vector2){ANCHO_PANTALLA - 165, 105}, 0.0f, 1.1f, WHITE);
    DrawTextureEx(juego->texturaEnemigoDivisible, (Vector2){ANCHO_PANTALLA - 115, 245}, 0.0f, 1.9f, WHITE);

    DrawTextureEx(juego->texturaNave, (Vector2){185, 465}, 0.0f, 1.6f, WHITE);
    DrawTextureEx(juego->texturaNaveP2, (Vector2){ANCHO_PANTALLA - 245, 465}, 0.0f, 1.6f, WHITE);
    DrawTextureEx(juego->texturaEnemigoBasico, (Vector2){ANCHO_PANTALLA - 115, 390}, 0.0f, 1.5f, WHITE);
}

void actualizar_menu(datosJuego *juego)
{
    Vector2 posMouse = GetMousePosition();

    if ((CheckCollisionPointRec(posMouse, juego->areaModo1) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) || IsKeyPressed(KEY_UP))
    {
        PlaySound(juego->sonidoboton);
        juego->modoJugadores = 1;
    }

    if ((CheckCollisionPointRec(posMouse, juego->areaModo2) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) || IsKeyPressed(KEY_DOWN))
    {
        PlaySound(juego->sonidoboton);
        juego->modoJugadores = 2;
    }

    if ((CheckCollisionPointRec(posMouse, juego->botonPlay) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) || IsKeyPressed(KEY_ENTER))
    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    if (CheckCollisionPointRec(posMouse, juego->botonSalir) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsKeyPressed(KEY_ESCAPE))
    {
        PlaySound(juego->sonidoboton);
        CloseWindow();
    }

    if (CheckCollisionPointRec(posMouse, juego->botonRecords) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsKeyPressed(KEY_ESCAPE))
    {
        PlaySound(juego->sonidoboton);
        juego->estadoActual = PANTALLA_RECORDS;
    }
}
