
void guardar_record(const char *nombre, int puntosNuevos)
{
    RegistroRecord lista[100];
    int total = 0;
    bool encontrado = false;

    FILE *f = fopen("records.txt", "r");
    if (f != NULL)
    {
        while (total < 100 && fscanf(f, "%s %d", lista[total].nombre, &lista[total].puntos) == 2)
        {
            if (strcmp(lista[total].nombre, nombre) == 0)
            {
                if (puntosNuevos > lista[total].puntos)
                    lista[total].puntos = puntosNuevos;
                encontrado = true;
            }
            total++;
        }
        fclose(f);
    }

    if (!encontrado && total < 100)
    {
        strcpy(lista[total].nombre, nombre);
        lista[total].puntos = puntosNuevos;
        total++;
    }

    f = fopen("records.txt", "w");
    if (f != NULL)
    {
        for (int i = 0; i < total; i++)
            fprintf(f, "%s %d\n", lista[i].nombre, lista[i].puntos);
        fclose(f);
    }
}

int obt_top_10(registroRecords top[10])
{
    registroRecord todosPuntuaciones[100];

    FILE *f = fopen("records.txt", "r");
    if (f == NULL)
    {
        return 0;
    }

    while (total < 100 && fscanf(f, "%s %d", todos[total].nombre, &todos[total].puntos) == 2)
    {
        total++;
    }

    fclose(f);

    for (int i = 0; i < total - 1; i++)
    {
        for (int j = 0; j < total - i - 1; j++)
        {
            if (todos[j].puntos < todos[j + 1].puntos)
            {
                RegistroRecord aux = todos[j];
                todos[j] = todos[j + 1];
                todos[j + 1] = aux;
            }
        }
    }

    int limite = (total > 10) ? 10 : total;
    for (int i = 0; i < limite; i++)
        top[i] = todos[i];

    return limite;
}

void actualizar_nombre(datosJuego *juego)
{
    int tecla = GetCharPressed();
    while (tecla > 0)
    {
        if (tecla >= 33 && tecla <= 125 && juego->letrasNombre < 15)
        {
            juego->nombreJugador[juego->leratrasNombre++] = (char)tecla;
            juego->nombreJugador[juego->letrasNombre] = '\0';
        }
        tecla = GetCharPressed();
    }
    {
        juego->nombreJugador[--juego->letrasNombre] = '\0';
    }

    if (IsKeyPressed(KEY_ENTER) && juego->letrasNombre > 0)
    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    if (IsKeyPressed(KEY_SPACE))
    {
        juego->estadoActual = PANTALLA_INICIO;
    }
}

void dibujar_nombre(const datosJuego *juego)
{
    const char *titulo = "INGRESA TU NOMBRE: ";
    DrawText(titulo, ANCHO_PANTALLA - MeasureText(titulo, 32)) / 2, 190, 32, YELLOW);

    DrawRectangleLines(230, 250, 340, 50, GREEN);
    DrawText(juego->nombreJugador, 245, 262, 28, WHITE);
    const char *mensaje = "PRESIONA ENTER PARA INICIAR";
    DrawText(mensaje, (ANCHO_PANTALLA - MeasureText(mensaje, 20)) / 2, 330, 20, LIGHTGRAY);
}

void dibujar_records()
{
    const char *titulo = "TOP 10 MEJORES JUGADORES";
    DrawText(titulo, (ANCHO_PANTALLA - MeasureText(titulo, 30)) / 2, 40, 30, YELLOW);
    DrawLine(120, 80, ANCHO_PANTALLA - 120, 80, DARKGREEN);

    RegistroRecord top[10];
    int cantidad = obtener_top10(top);

    if (cantidad == 0)
    {
        const char *vacio = "Aun no hay puntuaciones registradas";
        DrawText(vacio, (ANCHO_PANTALLA - MeasureText(vacio, 22)) / 2, 250, 22, LIGHTGRAY);
    }
    else
    {
        for (int i = 0; i < cantidad; i++)
        {
            int posY = 105 + i * 38;
            Color colorFila = (i == 0) ? GOLD : (i == 1) ? SKYBLUE
                                            : (i == 2)   ? ORANGE
                                                         : WHITE;

            DrawText(TextFormat("%2d. %-15s", i + 1, top[i].nombre), 190, posY, 24, colorFila);
            DrawText(TextFormat("%05d PTS", top[i].puntos), 470, posY, 24, colorFila);
        }
    }

    const char *volver = "Presiona ENTER o ESC para volver al menu";
    DrawText(volver, (ANCHO_PANTALLA - MeasureText(volver, 20)) / 2, 520, 20, GREEN);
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
        juego->nombreJugador[0] = '\0';
        juego->letrasNombre = 0;
        juego->estadoActual = PANTALLA_NOMBRE;
    }

    if (CheckCollisionPointRec(posMouse, juego->botonRecords) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {

        PlaySound(juego->sonidoboton);
        juego->estadoActual = PANTALLA_RECORDS;
    }
}
[100];
int total = 0;
bool encontrado = false;

FILE *f = fopen("records.txt", "r");
if (f != NULL)
{
    while (total < 100 && fscanf(f, "%s %d", lista[total].nombre, &lista[total].puntos) == 2)
    {
        if (strcmp(lista[total].nombre, nombre) == 0)
        {
            if (puntosNuevos > lista[total].puntos)
                lista[total].puntos = puntosNuevos;
            encontrado = true;
        }
        total++;
    }
    fclose(f);
}

if (!encontrado && total < 100)
{
    strcpy(lista[total].nombre, nombre);
    lista[total].puntos = puntosNuevos;
    total++;
}

f = fopen("records.txt", "w");
if (f != NULL)
{
    for (int i = 0; i < total; i++)
        fprintf(f, "%s %d\n", lista[i].nombre, lista[i].puntos);
    fclose(f);
}
}

int obt_top_10(registroRecords top[10])
{
    registroRecord todosPuntuaciones[100];

    FILE *f = fopen("records.txt", "r");
    if (f == NULL)
    {
        return 0;
    }

    while (total < 100 && fscanf(f, "%s %d", todos[total].nombre, &todos[total].puntos) == 2)
    {
        total++;
    }

    fclose(f);

    for (int i = 0; i < total - 1; i++)
    {
        for (int j = 0; j < total - i - 1; j++)
        {
            if (todos[j].puntos < todos[j + 1].puntos)
            {
                RegistroRecord aux = todos[j];
                todos[j] = todos[j + 1];
                todos[j + 1] = aux;
            }
        }
    }

    int limite = (total > 10) ? 10 : total;
    for (int i = 0; i < limite; i++)
        top[i] = todos[i];

    return limite;
}

void actualizar_nombre(datosJuego *juego)
{
    int tecla = GetCharPressed();
    while (tecla > 0)
    {
        if (tecla >= 33 && tecla <= 125 && juego->letrasNombre < 15)
        {
            juego->nombreJugador[juego->leratrasNombre++] = (char)tecla;
            juego->nombreJugador[juego->letrasNombre] = '\0';
        }
        tecla = GetCharPressed();
    }
    {
        juego->nombreJugador[--juego->letrasNombre] = '\0';
    }

    if (IsKeyPressed(KEY_ENTER) && juego->letrasNombre > 0)
    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    if (IsKeyPressed(KEY_SPACE))
    {
        juego->estadoActual = PANTALLA_INICIO;
    }
}

void dibujar_nombre(const datosJuego *juego)
{
    const char *titulo = "INGRESA TU NOMBRE: ";
    DrawText(titulo, ANCHO_PANTALLA - MeasureText(titulo, 32)) / 2, 190, 32, YELLOW);

    DrawRectangleLines(230, 250, 340, 50, GREEN);
    DrawText(juego->nombreJugador, 245, 262, 28, WHITE);
    const char *mensaje = "PRESIONA ENTER PARA INICIAR";
    DrawText(mensaje, (ANCHO_PANTALLA - MeasureText(mensaje, 20)) / 2, 330, 20, LIGHTGRAY);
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
        juego->nombreJugador[0] = '\0';
        juego->letrasNombre = 0;
        juego->estadoActual = PANTALLA_NOMBRE;
    }

    if (CheckCollisionPointRec(posMouse, juego->botonRecords) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {

        i PlaySound(juego->sonidoboton);
        juego->estadoActual = PANTALLA_RECORDS;
    }

    f((CheckCollisionPointRec(posMouse, juego->botonPlay) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) || IsKeyPressed(KEY_ENTER))

    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }
}
}
[100];
int total = 0;
bool encontrado = false;

FILE *f = fopen("records.txt", "r");
if (f != NULL)
{
    while (total < 100 && fscanf(f, "%s %d", lista[total].nombre, &lista[total].puntos) == 2)
    {
        if (strcmp(lista[total].nombre, nombre) == 0)
        {
            if (puntosNuevos > lista[total].puntos)
                lista[total].puntos = puntosNuevos;
            encontrado = true;
        }
        total++;
    }
    fclose(f);
}

if (!encontrado && total < 100)
{
    strcpy(lista[total].nombre, nombre);
    lista[total].puntos = puntosNuevos;
    total++;
}

f = fopen("records.txt", "w");
if (f != NULL)
{
    for (int i = 0; i < total; i++)
        fprintf(f, "%s %d\n", lista[i].nombre, lista[i].puntos);
    fclose(f);
}
}

int obt_top_10(registroRecords top[10])
{
    registroRecord todosPuntuaciones[100];

    FILE *f = fopen("records.txt", "r");
    if (f == NULL)
    {
        return 0;
    }

    while (total < 100 && fscanf(f, "%s %d", todos[total].nombre, &todos[total].puntos) == 2)
    {
        total++;
    }

    fclose(f);

    for (int i = 0; i < total - 1; i++)
    {
        for (int j = 0; j < total - i - 1; j++)
        {
            if (todos[j].puntos < todos[j + 1].puntos)
            {
                RegistroRecord aux = todos[j];
                todos[j] = todos[j + 1];
                todos[j + 1] = aux;
            }
        }
    }

    int limite = (total > 10) ? 10 : total;
    for (int i = 0; i < limite; i++)
        top[i] = todos[i];

    return limite;
}

void actualizar_nombre(datosJuego *juego)
{
    int tecla = GetCharPressed();
    while (tecla > 0)
    {
        if (tecla >= 33 && tecla <= 125 && juego->letrasNombre < 15)
        {
            juego->nombreJugador[juego->leratrasNombre++] = (char)tecla;
            juego->nombreJugador[juego->letrasNombre] = '\0';
        }
        tecla = GetCharPressed();
    }
    {
        juego->nombreJugador[--juego->letrasNombre] = '\0';
    }

    if (IsKeyPressed(KEY_ENTER) && juego->letrasNombre > 0)
    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    if (IsKeyPressed(KEY_SPACE))
    {
        juego->estadoActual = PANTALLA_INICIO;
    }
}

void dibujar_nombre(const datosJuego *juego)
{
    const char *titulo = "INGRESA TU NOMBRE: ";
    DrawText(titulo, ANCHO_PANTALLA - MeasureText(titulo, 32)) / 2, 190, 32, YELLOW);

    DrawRectangleLines(230, 250, 340, 50, GREEN);
    DrawText(juego->nombreJugador, 245, 262, 28, WHITE);
    const char *mensaje = "PRESIONA ENTER PARA INICIAR";
    DrawText(mensaje, (ANCHO_PANTALLA - MeasureText(mensaje, 20)) / 2, 330, 20, LIGHTGRAY);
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
        juego->nombreJugador[0] = '\0';
        juego->letrasNombre = 0;
        juego->estadoActual = PANTALLA_NOMBRE;
    }

    if (CheckCollisionPointRec(posMouse, juego->botonRecords) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {

        i PlaySound(juego->sonidoboton);
        juego->estadoActual = PANTALLA_RECORDS;
    }

    f((CheckCollisionPointRec(posMouse, juego->botonPlay) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) || IsKeyPressed(KEY_ENTER))

    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }
}
}
[100];
int total = 0;
bool encontrado = false;

FILE *f = fopen("records.txt", "r");
if (f != NULL)
{
    while (total < 100 && fscanf(f, "%s %d", lista[total].nombre, &lista[total].puntos) == 2)
    {
        if (strcmp(lista[total].nombre, nombre) == 0)
        {
            if (puntosNuevos > lista[total].puntos)
                lista[total].puntos = puntosNuevos;
            encontrado = true;
        }
        total++;
    }
    fclose(f);
}

if (!encontrado && total < 100)
{
    strcpy(lista[total].nombre, nombre);
    lista[total].puntos = puntosNuevos;
    total++;
}

f = fopen("records.txt", "w");
if (f != NULL)
{
    for (int i = 0; i < total; i++)
        fprintf(f, "%s %d\n", lista[i].nombre, lista[i].puntos);
    fclose(f);
}
}

int obt_top_10(registroRecords top[10])
{
    registroRecord todosPuntuaciones[100];

    FILE *f = fopen("records.txt", "r");
    if (f == NULL)
    {
        return 0;
    }

    while (total < 100 && fscanf(f, "%s %d", todos[total].nombre, &todos[total].puntos) == 2)
    {
        total++;
    }

    fclose(f);

    for (int i = 0; i < total - 1; i++)
    {
        for (int j = 0; j < total - i - 1; j++)
        {
            if (todos[j].puntos < todos[j + 1].puntos)
            {
                RegistroRecord aux = todos[j];
                todos[j] = todos[j + 1];
                todos[j + 1] = aux;
            }
        }
    }

    int limite = (total > 10) ? 10 : total;
    for (int i = 0; i < limite; i++)
        top[i] = todos[i];

    return limite;
}

void actualizar_nombre(datosJuego *juego)
{
    int tecla = GetCharPressed();
    while (tecla > 0)
    {
        if (tecla >= 33 && tecla <= 125 && juego->letrasNombre < 15)
        {
            juego->nombreJugador[juego->leratrasNombre++] = (char)tecla;
            juego->nombreJugador[juego->letrasNombre] = '\0';
        }
        tecla = GetCharPressed();
    }
    {
        juego->nombreJugador[--juego->letrasNombre] = '\0';
    }

    if (IsKeyPressed(KEY_ENTER) && juego->letrasNombre > 0)
    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    if (IsKeyPressed(KEY_SPACE))
    {
        juego->estadoActual = PANTALLA_INICIO;
    }
}

void dibujar_nombre(const datosJuego *juego)
{
    const char *titulo = "INGRESA TU NOMBRE: ";
    DrawText(titulo, ANCHO_PANTALLA - MeasureText(titulo, 32)) / 2, 190, 32, YELLOW);

    DrawRectangleLines(230, 250, 340, 50, GREEN);
    DrawText(juego->nombreJugador, 245, 262, 28, WHITE);
    const char *mensaje = "PRESIONA ENTER PARA INICIAR";
    DrawText(mensaje, (ANCHO_PANTALLA - MeasureText(mensaje, 20)) / 2, 330, 20, LIGHTGRAY);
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
        juego->nombreJugador[0] = '\0';
        juego->letrasNombre = 0;
        juego->estadoActual = PANTALLA_NOMBRE;
    }

    if (CheckCollisionPointRec(posMouse, juego->botonRecords) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {

        i PlaySound(juego->sonidoboton);
        juego->estadoActual = PANTALLA_RECORDS;
    }

    f((CheckCollisionPointRec(posMouse, juego->botonPlay) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) || IsKeyPressed(KEY_ENTER))

    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }
}
}
[100];
int total = 0;
bool encontrado = false;

FILE *f = fopen("records.txt", "r");
if (f != NULL)
{
    while (total < 100 && fscanf(f, "%s %d", lista[total].nombre, &lista[total].puntos) == 2)
    {
        if (strcmp(lista[total].nombre, nombre) == 0)
        {
            if (puntosNuevos > lista[total].puntos)
                lista[total].puntos = puntosNuevos;
            encontrado = true;
        }
        total++;
    }
    fclose(f);
}

if (!encontrado && total < 100)
{
    strcpy(lista[total].nombre, nombre);
    lista[total].puntos = puntosNuevos;
    total++;
}

f = fopen("records.txt", "w");
if (f != NULL)
{
    for (int i = 0; i < total; i++)
        fprintf(f, "%s %d\n", lista[i].nombre, lista[i].puntos);
    fclose(f);
}
}

int obt_top_10(registroRecords top[10])
{
    registroRecord todosPuntuaciones[100];

    FILE *f = fopen("records.txt", "r");
    if (f == NULL)
    {
        return 0;
    }

    while (total < 100 && fscanf(f, "%s %d", todos[total].nombre, &todos[total].puntos) == 2)
    {
        total++;
    }

    fclose(f);

    for (int i = 0; i < total - 1; i++)
    {
        for (int j = 0; j < total - i - 1; j++)
        {
            if (todos[j].puntos < todos[j + 1].puntos)
            {
                RegistroRecord aux = todos[j];
                todos[j] = todos[j + 1];
                todos[j + 1] = aux;
            }
        }
    }

    int limite = (total > 10) ? 10 : total;
    for (int i = 0; i < limite; i++)
        top[i] = todos[i];

    return limite;
}

void actualizar_nombre(datosJuego *juego)
{
    int tecla = GetCharPressed();
    while (tecla > 0)
    {
        if (tecla >= 33 && tecla <= 125 && juego->letrasNombre < 15)
        {
            juego->nombreJugador[juego->leratrasNombre++] = (char)tecla;
            juego->nombreJugador[juego->letrasNombre] = '\0';
        }
        tecla = GetCharPressed();
    }
    {
        juego->nombreJugador[--juego->letrasNombre] = '\0';
    }

    if (IsKeyPressed(KEY_ENTER) && juego->letrasNombre > 0)
    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    if (IsKeyPressed(KEY_SPACE))
    {
        juego->estadoActual = PANTALLA_INICIO;
    }
}

void dibujar_nombre(const datosJuego *juego)
{
    const char *titulo = "INGRESA TU NOMBRE: ";
    DrawText(titulo, ANCHO_PANTALLA - MeasureText(titulo, 32)) / 2, 190, 32, YELLOW);

    DrawRectangleLines(230, 250, 340, 50, GREEN);
    DrawText(juego->nombreJugador, 245, 262, 28, WHITE);
    const char *mensaje = "PRESIONA ENTER PARA INICIAR";
    DrawText(mensaje, (ANCHO_PANTALLA - MeasureText(mensaje, 20)) / 2, 330, 20, LIGHTGRAY);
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
        juego->nombreJugador[0] = '\0';
        juego->letrasNombre = 0;
        juego->estadoActual = PANTALLA_NOMBRE;
    }

    if (CheckCollisionPointRec(posMouse, juego->botonRecords) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {

        i PlaySound(juego->sonidoboton);
        juego->estadoActual = PANTALLA_RECORDS;
    }

    f((CheckCollisionPointRec(posMouse, juego->botonPlay) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) || IsKeyPressed(KEY_ENTER))

    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }
}
}
[100];
int total = 0;
bool encontrado = false;

FILE *f = fopen("records.txt", "r");
if (f != NULL)
{
    while (total < 100 && fscanf(f, "%s %d", lista[total].nombre, &lista[total].puntos) == 2)
    {
        if (strcmp(lista[total].nombre, nombre) == 0)
        {
            if (puntosNuevos > lista[total].puntos)
                lista[total].puntos = puntosNuevos;
            encontrado = true;
        }
        total++;
    }
    fclose(f);
}

if (!encontrado && total < 100)
{
    strcpy(lista[total].nombre, nombre);
    lista[total].puntos = puntosNuevos;
    total++;
}

f = fopen("records.txt", "w");
if (f != NULL)
{
    for (int i = 0; i < total; i++)
        fprintf(f, "%s %d\n", lista[i].nombre, lista[i].puntos);
    fclose(f);
}
}

int obt_top_10(registroRecords top[10])
{
    registroRecord todosPuntuaciones[100];

    FILE *f = fopen("records.txt", "r");
    if (f == NULL)
    {
        return 0;
    }

    while (total < 100 && fscanf(f, "%s %d", todos[total].nombre, &todos[total].puntos) == 2)
    {
        total++;
    }

    fclose(f);

    for (int i = 0; i < total - 1; i++)
    {
        for (int j = 0; j < total - i - 1; j++)
        {
            if (todos[j].puntos < todos[j + 1].puntos)
            {
                RegistroRecord aux = todos[j];
                todos[j] = todos[j + 1];
                todos[j + 1] = aux;
            }
        }
    }

    int limite = (total > 10) ? 10 : total;
    for (int i = 0; i < limite; i++)
        top[i] = todos[i];

    return limite;
}

void actualizar_nombre(datosJuego *juego)
{
    int tecla = GetCharPressed();
    while (tecla > 0)
    {
        if (tecla >= 33 && tecla <= 125 && juego->letrasNombre < 15)
        {
            juego->nombreJugador[juego->leratrasNombre++] = (char)tecla;
            juego->nombreJugador[juego->letrasNombre] = '\0';
        }
        tecla = GetCharPressed();
    }
    {
        juego->nombreJugador[--juego->letrasNombre] = '\0';
    }

    if (IsKeyPressed(KEY_ENTER) && juego->letrasNombre > 0)
    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    if (IsKeyPressed(KEY_SPACE))
    {
        juego->estadoActual = PANTALLA_INICIO;
    }
}

void dibujar_nombre(const datosJuego *juego)
{
    const char *titulo = "INGRESA TU NOMBRE: ";
    DrawText(titulo, ANCHO_PANTALLA - MeasureText(titulo, 32)) / 2, 190, 32, YELLOW);

    DrawRectangleLines(230, 250, 340, 50, GREEN);
    DrawText(juego->nombreJugador, 245, 262, 28, WHITE);
    const char *mensaje = "PRESIONA ENTER PARA INICIAR";
    DrawText(mensaje, (ANCHO_PANTALLA - MeasureText(mensaje, 20)) / 2, 330, 20, LIGHTGRAY);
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
        juego->nombreJugador[0] = '\0';
        juego->letrasNombre = 0;
        juego->estadoActual = PANTALLA_NOMBRE;
    }

    if (CheckCollisionPointRec(posMouse, juego->botonRecords) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {

        i PlaySound(juego->sonidoboton);
        juego->estadoActual = PANTALLA_RECORDS;
    }

    f((CheckCollisionPointRec(posMouse, juego->botonPlay) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) || IsKeyPressed(KEY_ENTER))

    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }
}[100];
    int total = 0;
    bool encontrado = false;

    FILE *f = fopen("records.txt", "r");
    if (f != NULL)
    {
        while (total < 100 && fscanf(f, "%s %d", lista[total].nombre, &lista[total].puntos) == 2)
        {
            if (strcmp(lista[total].nombre, nombre) == 0)
            {
                if (puntosNuevos > lista[total].puntos)
                    lista[total].puntos = puntosNuevos;
                encontrado = true;
            }
            total++;
        }
        fclose(f);
    }

    if (!encontrado && total < 100)
    {
        strcpy(lista[total].nombre, nombre);
        lista[total].puntos = puntosNuevos;
        total++;
    }

    f = fopen("records.txt", "w");
    if (f != NULL)
    {
        for (int i = 0; i < total; i++)
            fprintf(f, "%s %d\n", lista[i].nombre, lista[i].puntos);
        fclose(f);
    }
}

int obt_top_10(registroRecords top[10])
{
    registroRecord todosPuntuaciones[100];

    FILE *f = fopen("records.txt", "r");
    if (f == NULL)
    {
        return 0;
    }

    while (total < 100 && fscanf(f, "%s %d", todos[total].nombre, &todos[total].puntos) == 2)
    {
        total++;
    }

    fclose(f);

    for (int i = 0; i < total - 1; i++)
    {
        for (int j = 0; j < total - i - 1; j++)
        {
            if (todos[j].puntos < todos[j + 1].puntos)
            {
                RegistroRecord aux = todos[j];
                todos[j] = todos[j + 1];
                todos[j + 1] = aux;
            }
        }
    }

    int limite = (total > 10) ? 10 : total;
    for (int i = 0; i < limite; i++)
        top[i] = todos[i];

    return limite;
}

void actualizar_nombre(datosJuego *juego)
{
    int tecla = GetCharPressed();
    while (tecla > 0)
    {
        if (tecla >= 33 && tecla <= 125 && juego->letrasNombre < 15)
        {
            juego->nombreJugador[juego->leratrasNombre++] = (char)tecla;
            juego->nombreJugador[juego->letrasNombre] = '\0';
        }
        tecla = GetCharPressed();
    }
    {
        juego->nombreJugador[--juego->letrasNombre] = '\0';
    }

    if (IsKeyPressed(KEY_ENTER) && juego->letrasNombre > 0)
    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    if (IsKeyPressed(KEY_SPACE))
    {
        juego->estadoActual = PANTALLA_INICIO;
    }
}

void dibujar_nombre(const datosJuego *juego)
{
    const char *titulo = "INGRESA TU NOMBRE: ";
    DrawText(titulo, ANCHO_PANTALLA - MeasureText(titulo, 32)) / 2, 190, 32, YELLOW);

    DrawRectangleLines(230, 250, 340, 50, GREEN);
    DrawText(juego->nombreJugador, 245, 262, 28, WHITE);
    const char *mensaje = "PRESIONA ENTER PARA INICIAR";
    DrawText(mensaje, (ANCHO_PANTALLA - MeasureText(mensaje, 20)) / 2, 330, 20, LIGHTGRAY);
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
        juego->nombreJugador[0] = '\0';
    juego->letrasNombre = 0;
        juego->estadoActual = PANTALLA_NOMBRE;
        }
     
        if (CheckCollisionPointRec(posMouse, juego->botonRecords) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
  
    i    PlaySound(juego->sonidoboton);
    juego->estadoActual = PANTALLA_RECORDS;
}


if ((CheckCollisionPointRec(posMouse, juego->botonPlay) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) || IsKeyPressed(KEY_ENTER))

{
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;

}
    
{
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;

}
        
    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;

    }
        
    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;

    }
    }
}
[100];
    int total = 0;
    bool encontrado = false;

    FILE *f = fopen("records.txt", "r");
    if (f != NULL)
    {
        while (total < 100 && fscanf(f, "%s %d", lista[total].nombre, &lista[total].puntos) == 2)
        {
            if (strcmp(lista[total].nombre, nombre) == 0)
            {
                if (puntosNuevos > lista[total].puntos)
                    lista[total].puntos = puntosNuevos;
                encontrado = true;
            }
            total++;
        }
        fclose(f);
    }

    if (!encontrado && total < 100)
    {
        strcpy(lista[total].nombre, nombre);
        lista[total].puntos = puntosNuevos;
        total++;
    }

    f = fopen("records.txt", "w");
    if (f != NULL)
    {
        for (int i = 0; i < total; i++)
            fprintf(f, "%s %d\n", lista[i].nombre, lista[i].puntos);
        fclose(f);
    }
}

int obt_top_10(registroRecords top[10])
{
    registroRecord todosPuntuaciones[100];

    FILE *f = fopen("records.txt", "r");
    if (f == NULL)
    {
        return 0;
    }

    while (total < 100 && fscanf(f, "%s %d", todos[total].nombre, &todos[total].puntos) == 2)
    {
        total++;
    }

    fclose(f);

    for (int i = 0; i < total - 1; i++)
    {
        for (int j = 0; j < total - i - 1; j++)
        {
            if (todos[j].puntos < todos[j + 1].puntos)
            {
                RegistroRecord aux = todos[j];
                todos[j] = todos[j + 1];
                todos[j + 1] = aux;
            }
        }
    }

    int limite = (total > 10) ? 10 : total;
    for (int i = 0; i < limite; i++)
        top[i] = todos[i];

    return limite;
}

void actualizar_nombre(datosJuego *juego)
{
    int tecla = GetCharPressed();
    while (tecla > 0)
    {
        if (tecla >= 33 && tecla <= 125 && juego->letrasNombre < 15)
        {
            juego->nombreJugador[juego->leratrasNombre++] = (char)tecla;
            juego->nombreJugador[juego->letrasNombre] = '\0';
        }
        tecla = GetCharPressed();
    }
    {
        juego->nombreJugador[--juego->letrasNombre] = '\0';
    }

    if (IsKeyPressed(KEY_ENTER) && juego->letrasNombre > 0)
    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    if (IsKeyPressed(KEY_SPACE))
    {
        juego->estadoActual = PANTALLA_INICIO;
    }
}

void dibujar_nombre(const datosJuego *juego)
{
    const char *titulo = "INGRESA TU NOMBRE: ";
    DrawText(titulo, ANCHO_PANTALLA - MeasureText(titulo, 32)) / 2, 190, 32, YELLOW);

    DrawRectangleLines(230, 250, 340, 50, GREEN);
    DrawText(juego->nombreJugador, 245, 262, 28, WHITE);
    const char *mensaje = "PRESIONA ENTER PARA INICIAR";
    DrawText(mensaje, (ANCHO_PANTALLA - MeasureText(mensaje, 20)) / 2, 330, 20, LIGHTGRAY);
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
        juego->nombreJugador[0] = '\0';
    juego->letrasNombre = 0;
        juego->estadoActual = PANTALLA_NOMBRE;
        }
     
        if (CheckCollisionPointRec(posMouse, juego->botonRecords) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
  
    i    PlaySound(juego->sonidoboton);
    juego->estadoActual = PANTALLA_RECORDS;
}


f ((CheckCollisionPointRec(posMouse, juego->botonPlay) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) || IsKeyPressed(KEY_ENTER))

{
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;

}
    
{
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;

}
        
    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;

    }
        
    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;

    }
    }
}
[100];
    int total = 0;
    bool encontrado = false;

    FILE *f = fopen("records.txt", "r");
    if (f != NULL)
    {
        while (total < 100 && fscanf(f, "%s %d", lista[total].nombre, &lista[total].puntos) == 2)
        {
            if (strcmp(lista[total].nombre, nombre) == 0)
            {
                if (puntosNuevos > lista[total].puntos)
                    lista[total].puntos = puntosNuevos;
                encontrado = true;
            }
            total++;
        }
        fclose(f);
    }

    if (!encontrado && total < 100)
    {
        strcpy(lista[total].nombre, nombre);
        lista[total].puntos = puntosNuevos;
        total++;
    }

    f = fopen("records.txt", "w");
    if (f != NULL)
    {
        for (int i = 0; i < total; i++)
            fprintf(f, "%s %d\n", lista[i].nombre, lista[i].puntos);
        fclose(f);
    }
}

int obt_top_10(registroRecords top[10])
{
    registroRecord todosPuntuaciones[100];

    FILE *f = fopen("records.txt", "r");
    if (f == NULL)
    {
        return 0;
    }

    while (total < 100 && fscanf(f, "%s %d", todos[total].nombre, &todos[total].puntos) == 2)
    {
        total++;
    }

    fclose(f);

    for (int i = 0; i < total - 1; i++)
    {
        for (int j = 0; j < total - i - 1; j++)
        {
            if (todos[j].puntos < todos[j + 1].puntos)
            {
                RegistroRecord aux = todos[j];
                todos[j] = todos[j + 1];
                todos[j + 1] = aux;
            }
        }
    }

    int limite = (total > 10) ? 10 : total;
    for (int i = 0; i < limite; i++)
        top[i] = todos[i];

    return limite;
}

void actualizar_nombre(datosJuego *juego)
{
    int tecla = GetCharPressed();
    while (tecla > 0)
    {
        if (tecla >= 33 && tecla <= 125 && juego->letrasNombre < 15)
        {
            juego->nombreJugador[juego->leratrasNombre++] = (char)tecla;
            juego->nombreJugador[juego->letrasNombre] = '\0';
        }
        tecla = GetCharPressed();
    }
    {
        juego->nombreJugador[--juego->letrasNombre] = '\0';
    }

    if (IsKeyPressed(KEY_ENTER) && juego->letrasNombre > 0)
    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    if (IsKeyPressed(KEY_SPACE))
    {
        juego->estadoActual = PANTALLA_INICIO;
    }
}

void dibujar_nombre(const datosJuego *juego)
{
    const char *titulo = "INGRESA TU NOMBRE: ";
    DrawText(titulo, ANCHO_PANTALLA - MeasureText(titulo, 32)) / 2, 190, 32, YELLOW);

    DrawRectangleLines(230, 250, 340, 50, GREEN);
    DrawText(juego->nombreJugador, 245, 262, 28, WHITE);
    const char *mensaje = "PRESIONA ENTER PARA INICIAR";
    DrawText(mensaje, (ANCHO_PANTALLA - MeasureText(mensaje, 20)) / 2, 330, 20, LIGHTGRAY);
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
        juego->nombreJugador[0] = '\0';
    juego->letrasNombre = 0;
        juego->estadoActual = PANTALLA_NOMBRE;
        }
     
        if (CheckCollisionPointRec(posMouse, juego->botonRecords) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
  
    i    PlaySound(juego->sonidoboton);
    juego->estadoActual = PANTALLA_RECORDS;
}


f ((CheckCollisionPointRec(posMouse, juego->botonPlay) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) || IsKeyPressed(KEY_ENTER))

{
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;

}
    
{
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;

}
        
    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;

    }
        
    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;

    }
    }
}
[100];
    int total = 0;
    bool encontrado = false;

    FILE *f = fopen("records.txt", "r");
    if (f != NULL)
    {
        while (total < 100 && fscanf(f, "%s %d", lista[total].nombre, &lista[total].puntos) == 2)
        {
            if (strcmp(lista[total].nombre, nombre) == 0)
            {
                if (puntosNuevos > lista[total].puntos)
                    lista[total].puntos = puntosNuevos;
                encontrado = true;
            }
            total++;
        }
        fclose(f);
    }

    if (!encontrado && total < 100)
    {
        strcpy(lista[total].nombre, nombre);
        lista[total].puntos = puntosNuevos;
        total++;
    }

    f = fopen("records.txt", "w");
    if (f != NULL)
    {
        for (int i = 0; i < total; i++)
            fprintf(f, "%s %d\n", lista[i].nombre, lista[i].puntos);
        fclose(f);
    }
}

int obt_top_10(registroRecords top[10])
{
    registroRecord todosPuntuaciones[100];

    FILE *f = fopen("records.txt", "r");
    if (f == NULL)
    {
        return 0;
    }

    while (total < 100 && fscanf(f, "%s %d", todos[total].nombre, &todos[total].puntos) == 2)
    {
        total++;
    }

    fclose(f);

    for (int i = 0; i < total - 1; i++)
    {
        for (int j = 0; j < total - i - 1; j++)
        {
            if (todos[j].puntos < todos[j + 1].puntos)
            {
                RegistroRecord aux = todos[j];
                todos[j] = todos[j + 1];
                todos[j + 1] = aux;
            }
        }
    }

    int limite = (total > 10) ? 10 : total;
    for (int i = 0; i < limite; i++)
        top[i] = todos[i];

    return limite;
}

void actualizar_nombre(datosJuego *juego)
{
    int tecla = GetCharPressed();
    while (tecla > 0)
    {
        if (tecla >= 33 && tecla <= 125 && juego->letrasNombre < 15)
        {
            juego->nombreJugador[juego->leratrasNombre++] = (char)tecla;
            juego->nombreJugador[juego->letrasNombre] = '\0';
        }
        tecla = GetCharPressed();
    }
    {
        juego->nombreJugador[--juego->letrasNombre] = '\0';
    }

    if (IsKeyPressed(KEY_ENTER) && juego->letrasNombre > 0)
    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }

    if (IsKeyPressed(KEY_SPACE))
    {
        juego->estadoActual = PANTALLA_INICIO;
    }
}

void dibujar_nombre(const datosJuego *juego)
{
    const char *titulo = "INGRESA TU NOMBRE: ";
    DrawText(titulo, ANCHO_PANTALLA - MeasureText(titulo, 32)) / 2, 190, 32, YELLOW);

    DrawRectangleLines(230, 250, 340, 50, GREEN);
    DrawText(juego->nombreJugador, 245, 262, 28, WHITE);
    const char *mensaje = "PRESIONA ENTER PARA INICIAR";
    DrawText(mensaje, (ANCHO_PANTALLA - MeasureText(mensaje, 20)) / 2, 330, 20, LIGHTGRAY);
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
        juego->nombreJugador[0] = '\0';
    juego->letrasNombre = 0;
        juego->estadoActual = PANTALLA_NOMBRE;
        }
     
        if (CheckCollisionPointRec(posMouse, juego->botonRecords) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
  
    i    PlaySound(juego->sonidoboton);
    j


    int total = 0;
    bool encontrado = false;

    FILE *f = fopen("records.txt", "r");
    if (f != NULL)
    {
        while (total < 100 && fscanf(f, "%s %d", lista[total].nombre, &lista[total].puntos) == 2)
        {
            if (strcmp(lista[total].nombre, nombre) == 0)
            {
                if (puntosNuevos > lista[total].puntos)
                    lista[total].puntos = puntosNuevos;
                encontrado = true;
            }
            total++;
        }
        fclose(f);
    }

    if (!encontrado && total < 100)
    {
        strcpy(lista[total].nombre, nombre);
        lista[total].puntos = puntosNuevos;
        total++;
    }

    f = fopen("records.txt", "w");
    if (f != NULL)
    {
        for (int i = 0; i < total; i++)
            fprintf(f, "%s %d\n", lista[i].nombre, lista[i].puntos);
        fclose(f);
    }
}

int obt_top_10(registroRecords top[10])
{
    registroRecord todosPuntuaciones[100];

    FILE *f = fopen("records.txt", "r");
    if (f == NULL)
    {
        return 0;
    }

    while (total < 100 && fscanf(f, "%s %d", todos[total].nombre, &todos[total].puntos) == 2)
    {
        total++;
    }

    fclose(f);

    for (int i = 0; i < total - 1; i++)
    {
        for (int j = 0; j < total - i - 1; j++)
        {
            if (todos[j].puntos < todos[j + 1].puntos)
            {
                RegistroRecord aux = todos[j];
                todos[j] = todos[j + 1];
                todos[j + 1] = aux;
            }
        }
    }

    int limite = (total > 10) ? 10 : total;
    for (int i = 0; i < limite; i++)
        top[i] = todos[i];

    return limite;
}

void actualizar_nombre(datosJuego *juego)
{
    int tecla = GetCharPressed();
    while (tecla > 0)
    {
        if (tecla >= 33 && tecla <= 125 && juego->letrasNombre < 15)
        {
            juego->nombreJugador[juego->leratrasNombre++] = (char)tecla;
            juego->nombreJugador[juego->letrasNombre] = '\0';
        }
        tecla = GetCharPressed();
    }
    {
        juego->nombreJugador[--juego->letrasNombre] = '\0';
    }

        if (IsKeyPressed(KEY_ENTER) && juego->letrasNombre > 0)
    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
            }

        if (IsKeyPressed(KEY_SPACE))
    {
        juego->estadoActual = PANTALLA_INICIO;
    }
}

void dibujar_nombre(const datosJuego *juego)
{
    const char *titulo = "INGRESA TU NOMBRE: ";
    DrawText(titulo, ANCHO_PANTALLA - MeasureText(titulo, 32)) / 2, 190, 32, YELLOW);

        DrawRectangleLines(230, 250, 340, 50, GREEN);
        DrawText(juego->nombreJugador, 245, 262, 28, WHITE);
        const char *mensaje = "PRESIONA ENTER PARA INICIAR";
        DrawText(mensaje, (ANCHO_PANTALLA - MeasureText(mensaje, 20)) / 2, 330, 20, LIGHTGRAY);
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
        juego->nombreJugador[0] = '\0';
    juego->letrasNombre = 0;
        juego->estadoActual = PANTALLA_NOMBRE;
        }
     
        if (CheckCollisionPointRec(posMouse, juego->botonRecords) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
  
    i    PlaySound(juego->sonidoboton);
    juego->estadoActual = PANTALLA_RECORDS;
}


f ((CheckCollisionPointRec(posMouse, juego->botonPlay) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) || IsKeyPressed(KEY_ENTER))

{
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;

}
    
{
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;

}
        
    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;

    }
        
    {
        PlaySound(juego->sonidoboton);
        iniciar_nivel(juego, 1);
        juego->estadoActual = PANTALLA_JUEGO;
    }
    
}







void dibujar_menu(const datosJuego *juego)
{

    const char *textoEncabezado = "MENU INICIO";
    DrawText(textoEncabezado, (ANCHO_PANTALLA - MeasureText(textoEncabezado, 24)) / 2, 15, 24, GREEN);
    DrawLine(30, 48, ANCHO_PANTALLA - 30, 48, DARKGREEN);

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

    bool sobrePlay = CheckCollisionPointRec(GetMousePosition(), juego->botonPlay);
    Rectangle brilloExterior = {juego->botonPlay.x - 6, juego->botonPlay.y - 6, juego->botonPlay.width + 12, juego->botonPlay.height + 12};
    Rectangle rellenoInterior = {juego->botonPlay.x + 5, juego->botonPlay.y + 5, juego->botonPlay.width - 10, juego->botonPlay.height - 10};

    DrawRectangleRounded(brilloExterior, 0.3f, 10, Fade(SKYBLUE, 0.35f));
    DrawRectangleRounded(juego->botonPlay, 0.25f, 10, SKYBLUE);
    DrawRectangleRounded(rellenoInterior, 0.2f, 10, sobrePlay ? SKYBLUE : BLUE);

    const char *txtPlay = "PLAY";
    int xPlay = (ANCHO_PANTALLA - MeasureText(txtPlay, 42)) / 2;
    DrawText(txtPlay, xPlay, 465, 42, DARKBLUE);

    float escala = 1.5f;

       DrawTextureEx(juego->texturaEnemigoBasico, (Vector2){65, 115}, 0.0f, 1.8f, escala, WHITE);
       DrawTextureEx(juego->texturaEnemigoRapido, (Vector2){145, 295}, 0.0f, 1.0f, escala, WHITE);
       DrawTextureEx(juego->texturaEnemigoOfensivo, (Vector2){55, 410}, 0.0f, 1.4f, escala, WHITE);

       DrawTextureEx(juego->texturaEnemigoExplosivo, (Vector2){ANCHO_PANTALLA - 165, 105}, 0.0f, 1.1f, escala, WHITE);
       DrawTextureEx(juego->texturaEnemigoDivisible, (Vector2){ANCHO_PANTALLA - 115, 245}, 0.0f, 1.9f, escala, WHITE);

       DrawTextureEx(juego->texturaNave, (Vector2){185, 465}, 0.0f, 1.6f, escala, WHITE);
       DrawTextureEx(juego->texturaNaveP2, (Vector2){ANCHO_PANTALLA - 245, 465}, 0.0f, 1.6f, escala, WHITE);


    DrawTextureEx(juego->texturaEnemigoBasico, (Vector2){65, 115}, 0.0f, 1.8f, WHITE);
    DrawTextureEx(juego->texturaEnemigoRapido, (Vector2){145, 295}, 0.0f, 1.0f, WHITE);
    DrawTextureEx(juego->texturaEnemigoOfensivo, (Vector2){55, 410}, 0.0f, 1.4f, WHITE);

    DrawTextureEx(juego->texturaEnemigoExplosivo, (Vector2){ANCHO_PANTALLA - 165, 105}, 0.0f, 1.1f, WHITE);
    DrawTextureEx(juego->texturaEnemigoDivisible, (Vector2){ANCHO_PANTALLA - 115, 245}, 0.0f, 1.9f, WHITE);

    DrawTextureEx(juego->texturaNave, (Vector2){185, 465}, 0.0f, 1.6f, WHITE);
    DrawTextureEx(juego->texturaNaveP2, (Vector2){ANCHO_PANTALLA - 245, 465}, 0.0f, 1.6f, WHITE);

    bool sobreRecords = CheckCollisionPointRec(GetMousePosition(), juego->botonRecords);
    DrawRectangleRounded(juego->botonRecords, 0.25f, 10, sobreRecords ? GOLD : ORANGE);
    const char *txtRec = "RECORDS";
    DrawText(txtRec, (ANCHO_PANTALLA - MeasureText(txtRec, 26)) / 2, 515, 26, BLACK);
}









///////// MENU A PARTIR DE AQUI TODO EL CPP ////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// LENGUAJE C PROYECTO FINAL
// spaceinvaders.cpp

#include "spaceLibreria.h"
#include "jugadorUnoLibreria.h"
#include "jugadorDosLibreria.h"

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
            /*
        case PANTALLA_NOMBRE:
            actualizar_nombre(&juego);
            break;*/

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

            if (IsKeyPressed(KEY_ENTER))
            {
                PlaySound(juego.sonidoboton);
                StopMusicStream(juego.musicaFondo);
                PlayMusicStream(juego.musicaFondo);
                juego.estadoActual = PANTALLA_INICIO;
            }
            break;

        case PANTALLA_VICTORIA:

            if (IsKeyPressed(KEY_ENTER))
            {
                StopMusicStream(juego.musicaFondo);
                PlayMusicStream(juego.musicaFondo);
                juego.estadoActual = PANTALLA_INICIO;
            }
            break;

            /*
        case PANTALLA_RECORDS:
            if (IsKeyPressed(KEY_ENTER))
            {
                PlaySound(juego.sonidoboton);
                juego.estadoActual = PANTALLA_INICIO;
            }
            break;
            */
        }

        BeginDrawing();
        BeginTextureMode(pantallaVirtual);
        ClearBackground(BLACK);

        switch (juego.estadoActual)
        {

            /* case PANTALLA_NOMBRE:
                 dibujar_nombre(&juego);
                 break;
     */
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

            DrawText("GAME OVER", 270, 260, 45, RED);
            DrawText("Presiona ENTER para volver al menu", 210, 320, 20, WHITE);
            break;

        case PANTALLA_VICTORIA:

            DrawText("VICTORIA!", 290, 260, 45, GREEN);
            DrawText("Presiona ENTER para volver al menu", 210, 320, 20, WHITE);
            break;

            /* case PANTALLA_RECORDS:
                 dibujar_recordsa();
                 break;*/
        }
    }

    /*guardar_record(juego.nombreJugador, juego.puntuacion);
    RegistroRecord top[10];
    if (obtener_top10(top) > 0)
        juego.puntuacionMax = top[0].puntos;
*/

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

    //}
    UnloadRenderTexture(pantallaVirtual);
    UnloadTexture(juego.texturaNave);
    UnloadTexture(juego.texturaNaveP2);
    UnloadTexture(juego.texturaEscudo);
    UnloadTexture(juego.texturaEnemigoBasico);
    UnloadTexture(juego.texturaEnemigoRapido);
    UnloadTexture(juego.texturaEnemigoOfensivo);
    UnloadTexture(juego.texturaEnemigoExplosivo);
    UnloadTexture(juego.texturaEnemigoDivisible);
    UnloadMusicStream(juego.musicaFondo);
    UnloadSound(juego.sonidoExplosion);
    UnloadSound(juego.sonidoDisparo);
    UnloadSound(juego.sonidoDanio);
    UnloadSound(juego.sonidocambionivel);
    UnloadSound(juego.sonidoboton);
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

    anchoEscudo = 80.0f;
    altoEscudo = 25.0f;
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

void iniciar_juego(datosJuego *juego)
{
    juego->estadoActual = PANTALLA_INICIO;
    juego->modoJugadores = 1;
    juego->puntuacionMax = 5000; // agregar arch texto

    juego->areaModo1 = (Rectangle){240.0f, 325.0f, 320.0f, 35.0f};
    juego->areaModo2 = (Rectangle){240.0f, 370.0f, 320.0f, 35.0f};
    juego->botonPlay = (Rectangle){285.0f, 450.0f, 230.0f, 70.0f};

    juego->botonPlay = (Rectangle){285.0f, 430.0f, 230.0f, 60.0f};
    juego->botonRecords = (Rectangle){285.0f, 505.0f, 230.0f, 45.0f};

    /*
    juego->nombreJugador[0] = '\0';
    juego->letrasNombre = 0;
    RegistroRecord top[10];
    juego->puntuacionMax = (obtener_top10(top) > 0) ? top[0].puntos : 0;
    */

    juego->texturaNave = cargar_sprite_limpio("imagenesJuego/nave_p1.png", 36, 32);
    juego->texturaNaveP2 = cargar_sprite_limpio("imagenesJuego/nave_p2.png", 36, 32);
    juego->texturaEscudo = cargar_sprite_limpio("imagenesJuego/escudo.png", 36, 32);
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
    juego->sonidoboton = LoadSound("musicaJuego/clickBoton.wav");
    juego->sonidocambionivel = LoadSound("musicaJuego/nivelcompletado.wav");
    juego->sonidogameover = LoadSound("musicaJuego/gameOver.wav");
    juego->sonidopotenciador = LoadSound("musicaJuego/potenciador.wav");
    juego->sonidovictoria = LoadSound("musicaJuego/victoria.wav");
    juego->sonidoenemigo = LoadSound("musicaJuego/disparolaserenemigos.wav");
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

    bool sobrePlay = CheckCollisionPointRec(GetMousePosition(), juego->botonPlay);
    Rectangle brilloExterior = {juego->botonPlay.x - 6, juego->botonPlay.y - 6, juego->botonPlay.width + 12, juego->botonPlay.height + 12};
    Rectangle rellenoInterior = {juego->botonPlay.x + 5, juego->botonPlay.y + 5, juego->botonPlay.width - 10, juego->botonPlay.height - 10};

    DrawRectangleRounded(brilloExterior, 0.3f, 10, Fade(SKYBLUE, 0.35f));
    DrawRectangleRounded(juego->botonPlay, 0.25f, 10, SKYBLUE);
    DrawRectangleRounded(rellenoInterior, 0.2f, 10, sobrePlay ? SKYBLUE : BLUE);

    const char *txtPlay = "PLAY";
    int xPlay = (ANCHO_PANTALLA - MeasureText(txtPlay, 42)) / 2;
    DrawText(txtPlay, xPlay, 465, 42, DARKBLUE);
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
}
