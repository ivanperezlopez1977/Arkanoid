/*
 * Arkanoid en C con raylib
 *
 * Compilar (desde la carpeta del proyecto, con MSYS2 UCRT64 en el PATH):
 *   gcc -Wall -Wextra main.c -o arkanoid.exe -lraylib -lopengl32 -lgdi32 -lwinmm
 */

#include <raylib.h>   /* Declaraciones de raylib. El código está en la librería (-lraylib) */
#include <math.h>        /* sinf, cosf */
/* ------------------------------------------------------------------ */
/*  Constantes                                                        */
/*  #define es un "copiar y pegar" del preprocesador: por eso las      */
/*  expresiones van entre paréntesis, como PALA_Y.                     */
/* ------------------------------------------------------------------ */

/* Ventana */
#define ANCHO 800
#define ALTO  600

/* Pala */
#define PALA_ANCHO 100
#define PALA_ALTO  20
#define PALA_Y     (ALTO - 40)
#define PALA_VEL   8

/* Muro de ladrillos */
#define FILAS           5
#define COLUMNAS        10
#define LADR_ANCHO      70
#define LADR_ALTO       20
#define HUECO           5
#define MARGEN_LATERAL  35
#define MARGEN_SUPERIOR 50

/* Mensajes */
#define TAM_MENSAJE 60

#define VEL_BOLA 7.0f
#define ANGULO_MAX (60.0f * PI / 180.0f)   /* PI lo define raylib; en radianes */

/* ------------------------------------------------------------------ */
/*  Tipos                                                             */
/*  Un struct de C es como un struct de C#: solo datos, sin métodos,   */
/*  y se copia al asignarlo o pasarlo a una función.                   */
/* ------------------------------------------------------------------ */

typedef struct
{
    float x, y;                    /* Centro de la bola                    */
    float velocidadX, velocidadY;  /* Píxeles por fotograma (con decimales) */
    float radio;
} Bola;

typedef struct
{
    float x, y;                    /* Esquina superior izquierda */
    bool activo;                   /* false = ladrillo roto      */
} Ladrillo;

/* En C los valores de un enum son int con nombre y se usan sin prefijo */
typedef enum
{
    JUGANDO,
    GAME_OVER,
    VICTORIA
} Estado;

/* ------------------------------------------------------------------ */
/*  Funciones                                                         */
/* ------------------------------------------------------------------ */

/*
 * Recibe un PUNTERO a la bola: si recibiera "Bola b", modificaría
 * una copia y la bola de main no cambiaría.
 * El radio no se toca porque no cambia al reiniciar.
 */
void reiniciarBola(Bola *b)
{
    b->x = ANCHO / 2.0f;           /* 2.0f: división con decimales, no entera */
    b->y = ALTO / 2.0f;
    /* Sale a 45° hacia abajo y a la derecha, con la misma velocidad
       (VEL_BOLA) que tendrá después de rebotar en la pala */
    float angulo = 45.0f * PI / 180.0f;
    b->velocidadX = VEL_BOLA * sinf(angulo);
    b->velocidadY = VEL_BOLA * cosf(angulo);
}

/*
 * Los arrays son la excepción: al pasarlos a una función "decaen" a un
 * puntero a su primer elemento, así que aquí se modifica el array original
 * sin necesidad de & ni *.
 * Devuelve cuántos ladrillos ha creado (útil si un día hay niveles con huecos).
 */
int inicializarLadrillos(Ladrillo ladrillos[FILAS][COLUMNAS])
{
    int contador = 0;

    for (int i = 0; i < FILAS; i++)
    {
        for (int j = 0; j < COLUMNAS; j++)
        {
            ladrillos[i][j].x = j * (LADR_ANCHO + HUECO) + MARGEN_LATERAL;
            ladrillos[i][j].y = i * (LADR_ALTO + HUECO) + MARGEN_SUPERIOR;
            ladrillos[i][j].activo = true;
            contador++;
        }
    }

    return contador;
}

/*
 * Dibuja un texto grande centrado en la pantalla.
 * Un string en C es un puntero al primer char de un array terminado en '\0'.
 * "const" indica que la función no va a modificar el texto.
 */
void dibujarMensaje(const char *msg, Color color)
{
    int anchoTexto = MeasureText(msg, TAM_MENSAJE);
    DrawText(msg,
             (ANCHO - anchoTexto) / 2,         /* centrado horizontal */
             ALTO / 2 - TAM_MENSAJE / 2,       /* centrado vertical   */
             TAM_MENSAJE, color);
}

/* ------------------------------------------------------------------ */
/*  Programa principal                                                */
/* ------------------------------------------------------------------ */

int main(void)
{
    InitWindow(ANCHO, ALTO, "Arkanoid");
    SetTargetFPS(60);

    /* --- Estado de la partida ---------------------------------------
     * Todas estas variables se declaran FUERA del while: tienen que
     * conservar su valor de un fotograma al siguiente.               */
    Estado estado = JUGANDO;
    int vidas = 3;
    int puntuacion = 0;

    int palaX = (ANCHO - PALA_ANCHO) / 2;

    /* Inicializador designado: los campos no nombrados quedan a 0.
     * Sin inicializador, contendrían basura (lo que hubiera en la pila). */
    Bola bola = { .radio = 10.0f };
    reiniciarBola(&bola);          /* &bola = la dirección de bola */

    /* 50 ladrillos seguidos en la pila; el array no conoce su tamaño,
     * por eso usamos FILAS y COLUMNAS en todas partes.               */
    Ladrillo ladrillos[FILAS][COLUMNAS];
    int ladrillosActivos = inicializarLadrillos(ladrillos);

    Color colores[FILAS] = { RED, ORANGE, YELLOW, GREEN, BLUE };

    /* --- Bucle de juego: cada vuelta es un fotograma ------------- */
    while (!WindowShouldClose())
    {
        /* ========================================================
         * 1. LÓGICA: solo se actualiza mientras se juega.
         *    En GAME_OVER o VICTORIA la pantalla queda congelada.
         * ======================================================== */
        if (estado == JUGANDO)
        {
            /* --- Pala: primero se mueve, después se corrige -------- */
            if (IsKeyDown(KEY_LEFT))  palaX -= PALA_VEL;
            if (IsKeyDown(KEY_RIGHT)) palaX += PALA_VEL;

            if (palaX < 0)                  palaX = 0;
            if (palaX > ANCHO - PALA_ANCHO) palaX = ANCHO - PALA_ANCHO;

            /* --- Bola: se mueve sola ------------------------------- */
            bola.x += bola.velocidadX;
            bola.y += bola.velocidadY;

            /* Paredes: rebotar = invertir la velocidad, no tocar la posición */
            if (bola.x + bola.radio > ANCHO) bola.velocidadX = -bola.velocidadX;
            if (bola.x - bola.radio < 0)     bola.velocidadX = -bola.velocidadX;
            if (bola.y - bola.radio < 0)     bola.velocidadY = -bola.velocidadY;

            /* --- Colisión con la pala ------------------------------ */
            if (bola.velocidadY > 0 &&                      /* solo si baja (evita temblar) */
                bola.y + bola.radio >= PALA_Y &&            /* llega a la parte de arriba   */
                bola.y <= PALA_Y + PALA_ALTO &&             /* no la ha pasado ya           */
                bola.x + bola.radio >= palaX &&             /* no está a la izquierda       */
                bola.x - bola.radio <= palaX + PALA_ANCHO)  /* no está a la derecha         */
            {
                float centroPala = palaX + PALA_ANCHO / 2.0f;
                float impacto = (bola.x - centroPala) / (PALA_ANCHO / 2.0f);

                /* La bola puede tocar con el borde un poco fuera de la pala:
                    limitamos a [-1, 1], igual que limitábamos palaX a la ventana */
                if (impacto < -1.0f) impacto = -1.0f;
                if (impacto >  1.0f) impacto =  1.0f;

                float angulo = impacto * ANGULO_MAX;
                bola.velocidadX =  VEL_BOLA * sinf(angulo);
                bola.velocidadY = -VEL_BOLA * cosf(angulo);   /* negativa: hacia arriba */
            }

            /* --- La bola cae por abajo: se pierde una vida --------- */
            if (bola.y - bola.radio > ALTO)
            {
                vidas--;
                if (vidas <= 0)
                    estado = GAME_OVER;    /* sin break: el bucle sigue dibujando */
                else
                    reiniciarBola(&bola);
            }

            /* --- Colisión con los ladrillos ------------------------ */
            bool rebotado = false;         /* un solo rebote por fotograma */

            for (int i = 0; i < FILAS; i++)
            {
                for (int j = 0; j < COLUMNAS; j++)
                {
                    /* Puntero al ladrillo ORIGINAL (no una copia) */
                    Ladrillo *l = &ladrillos[i][j];

                    if (!l->activo)
                        continue;          /* los rotos no chocan */

                    if (bola.x + bola.radio >= l->x &&
                        bola.x - bola.radio <= l->x + LADR_ANCHO &&
                        bola.y + bola.radio >= l->y &&
                        bola.y - bola.radio <= l->y + LADR_ALTO)
                    {
                        l->activo = false;
                        puntuacion += 10;

                        ladrillosActivos--;
                        if (ladrillosActivos == 0)
                            estado = VICTORIA;

                        /* Si toca dos a la vez, se rompen los dos,
                         * pero la bola rebota una sola vez */
                        if (!rebotado)
                        {
                            bola.velocidadY = -bola.velocidadY;
                            rebotado = true;
                        }
                    }
                }
            }
        }

        /* ========================================================
         * 2. DIBUJO: se ejecuta SIEMPRE, se esté jugando o no.
         *    Todo DrawXxx va entre BeginDrawing y EndDrawing.
         *    Lo último que se dibuja queda encima.
         * ======================================================== */
        BeginDrawing();
        ClearBackground(BLACK);

        /* Muro: solo los ladrillos activos */
        for (int i = 0; i < FILAS; i++)
        {
            for (int j = 0; j < COLUMNAS; j++)
            {
                if (ladrillos[i][j].activo)
                    DrawRectangle((int)ladrillos[i][j].x, (int)ladrillos[i][j].y,
                                  LADR_ANCHO, LADR_ALTO, colores[i]);
            }
        }

        /* Bola y pala (los (int) dejan claro que perdemos decimales a propósito) */
        DrawCircle((int)bola.x, (int)bola.y, bola.radio, RED);
        DrawRectangle(palaX, PALA_Y, PALA_ANCHO, PALA_ALTO, SKYBLUE);

        /* Marcador */
        DrawText(TextFormat("Vidas: %d   Puntos: %d", vidas, puntuacion),
                 10, 10, 20, WHITE);

        /* Mensaje final, encima de todo.
         * En C, sin break, la ejecución sigue en el siguiente case. */
        switch (estado)
        {
            case GAME_OVER: dibujarMensaje("GAME OVER", RED);  break;
            case VICTORIA:  dibujarMensaje("VICTORIA", GREEN); break;
            default:        break;   /* JUGANDO: nada que mostrar */
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}