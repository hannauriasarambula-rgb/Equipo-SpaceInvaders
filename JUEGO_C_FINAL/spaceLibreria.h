#ifndef JUEGO_H
#define JUEGO_H

#include <stdbool.h>
#include <time.h>
#include <stdlib.h>

#include "raylib.h"

#define ANCHO_PANTALLA 800
#define ALTO_PANTALLA 600
#define MAX_ENEMIGOS 100
#define MAX_BALAS_ENEMIGAS 10
#define MAX_ESCUDOS 4

#define MAX_BALAS_JUGADOR 30
#define MAX_POWERUPS 7

typedef enum
{
    PANTALLA_GAMEOVER,
    PANTALLA_NIVEL,
    PANTALLA_VICTORIA,
    PANTALLA_NOMBRE,
    PANTALLA_INICIO,
    PANTALLA_JUEGO,
    PANTALLA_RECORDS,
} EstadoJuego;

typedef struct
{

    char nombre[20];
    int puntos;
} registroRecord;

typedef enum
{
    DISPARO_NORMAL,
    DISPARO_DOBLE,
    DISPARO_TRIPLE,
    DISPARO_RAPIDO,
    DISPARO_POTENTE,
} TipoDisparo;

typedef enum
{
    ENEMIGO_BASICO,
    ENEMIGO_RAPIDO,
    ENEMIGO_OFENSIVO,
    ENEMIGO_EXPLOSIVO,
    ENEMIGO_DIVISIBLE
} TipoEnemigo;

typedef struct
{
    Rectangle rect;
    float vx;
    float vy;
    int dano;
    bool activa;
    Color color;
} BalaJugador;

typedef struct
{
    Rectangle rect;
    TipoDisparo tipo;
    bool activo;
} PowerUp;

typedef struct
{
    Rectangle rect;
    int vida;
    bool activo;

    TipoEnemigo tipo;
    float velocidad;
    int dano;
    bool pequeno;
} Enemigo;

typedef struct
{
    Rectangle rect;
    bool activa;
    int dano;
} BalaEnemiga;

typedef struct
{
    Rectangle rect;
    int vida;
} Escudo;

typedef struct
{
    Vector2 centro;
    float radio;
    float tiempoRestante;
    bool activa;
} Explosion;

typedef struct
{
    EstadoJuego estadoActual;
    EstadoJuego estadoFinal;
    int modoJugadores;
    int puntuacionMax;

    Rectangle areaModo1;
    Rectangle areaModo2;
    Rectangle botonPlay;
    Rectangle botonSalir;
    Rectangle botonRecords;

    // Texturas
    Texture2D texturaNave;
    Texture2D texturaNaveP2;
    Texture2D texturaPulpo;
    Texture2D texturaCangrejo;
    Texture2D texturaLogo;
    Texture2D texturaEscudo;
    Texture2D texturaEscudo2;
    Texture2D texturaEscudo3;

    Texture2D texturaEnemigoBasico;
    Texture2D texturaEnemigoRapido;
    Texture2D texturaEnemigoOfensivo;
    Texture2D texturaEnemigoExplosivo;
    Texture2D texturaEnemigoDivisible;

    // Jugador 1
    Rectangle nave;
    BalaJugador balasP1[MAX_BALAS_JUGADOR];
    TipoDisparo tipoDisparoP1;
    float tiempoPowerUpP1;
    float cooldownDisparoP1;
    int puntosP1;
    char nombreP1[30];
    int vidasP1;

    PowerUp powerups[MAX_POWERUPS];
    float temporizadorSpawnPowerUp;

    // Jugador 2
    Rectangle naveP2;
    BalaJugador balasP2[MAX_BALAS_JUGADOR];
    TipoDisparo tipoDisparoP2;
    float tiempoPowerUpP2;
    float cooldownDisparoP2;
    int puntosP2;
    char nombreP2[30];
    int vidasP2;

    int jugadornombre;

    float velocidadNave;
    float velocidadBala;

    int nivelActual;
    float tiempoRestante;

    Enemigo enemigos[MAX_ENEMIGOS];
    int totalEnemigos;
    float direccEnemigos;
    float velocidadEnemigos;

    BalaEnemiga balasEnemigas[MAX_BALAS_ENEMIGAS];
    float temporizadorDisparoEnemigo;

    Escudo escudos[MAX_ESCUDOS];
    Explosion explosiones[MAX_ENEMIGOS];

    float tiempoTrans;

    // Audio
    Music musicaFondo;
    Sound sonidoDisparo;
    Sound sonidoExplosion;
    Sound sonidoDanio;
    Sound sonidoboton;
    Sound sonidocambionivel;
    Sound sonidogameover;
    Sound sonidopotenciador;
    Sound sonidovictoria;
    Sound sonidoenemigo;
    bool muteado;

    // records
    bool nombrescapturados;
    bool salir;

} datosJuego;

typedef struct
{
    char nombre[30];
    int score;
} sTregistro;

void iniciar_escudo(datosJuego *juego);
void disparar_bala_enemiga(datosJuego *juego);

#endif