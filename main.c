/*
 * Arkanoid en C con raylib
 *
 * Compilar (desde la carpeta del proyecto):
 *
 *   Windows (con MSYS2 UCRT64 en el PATH):
 *     gcc -Wall -Wextra main.c -o arkanoid.exe -lraylib -lopengl32 -lgdi32 -lwinmm
 *
 *   Linux (con raylib instalado; -lm enlaza la biblioteca matemática):
 *     gcc -Wall -Wextra main.c -o arkanoid -lraylib -lm
 */

#include <raylib.h>   /* Declaraciones de raylib. El código está en la librería (-lraylib) */
#include <math.h>     /* sinf, cosf, sqrtf, fabsf, fminf */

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
#define TAM_MENSAJE    60
#define TAM_SUBTITULO  20

/* Bola */
#define VEL_BOLA        7.0f    /* Velocidad al empezar el primer nivel       */
#define VEL_POR_NIVEL   0.5f    /* Cada nivel empieza un poco más rápido      */
#define VEL_INCREMENTO  0.08f   /* Lo que acelera la bola con cada golpe      */
#define VEL_MAX        12.0f    /* Tope: más rápido atravesaría los ladrillos */
#define ANGULO_MAX (60.0f * PI / 180.0f)   /* PI lo define raylib; en radianes */

/* Partida */
#define VIDAS_INICIALES 3
#define PUNTOS_GOLPE    10      /* Puntos por cada golpe a un ladrillo */

/* Sonido */
#define MUESTRAS_POR_SEGUNDO 44100

/* ------------------------------------------------------------------ */
/*  Niveles                                                           */
/*  Cada nivel es un "dibujo" de FILAS cadenas de COLUMNAS caracteres: */
/*    '#' = ladrillo normal (1 golpe)                                  */
/*    '2' = ladrillo duro   (2 golpes)                                 */
/*    '.' = hueco                                                      */
/*  "static const": solo se usa en este archivo y no se modifica.      */
/* ------------------------------------------------------------------ */

static const char *NIVELES[][FILAS] =
{
    {   /* Nivel 1: el muro completo */
        "##########",
        "##########",
        "##########",
        "##########",
        "##########",
    },
    {   /* Nivel 2: un marco con huecos dentro */
        "2########2",
        "#........#",
        "#.######.#",
        "#........#",
        "2########2",
    },
    {   /* Nivel 3: una pirámide con la cúspide reforzada */
        "....22....",
        "...2##2...",
        "..######..",
        ".2######2.",
        "##########",
    },
};

/* sizeof del array entero / sizeof de un elemento = número de elementos.
 * Solo funciona con arrays de verdad, no con punteros.                   */
#define NUM_NIVELES ((int)(sizeof(NIVELES) / sizeof(NIVELES[0])))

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
    float x, y;                    /* Esquina superior izquierda          */
    int golpes;                    /* Golpes que le quedan; 0 = roto      */
} Ladrillo;

/* En C los valores de un enum son int con nombre y se usan sin prefijo */
typedef enum
{
    JUGANDO,
    NIVEL_SUPERADO,   /* Muro destruido: esperando ENTER para el siguiente */
    GAME_OVER,
    VICTORIA          /* Superado el último nivel                          */
} Estado;

/*
 * Todo lo que forma una partida, junto en un solo struct.
 * Así "empezar de nuevo" es tan sencillo como volver a rellenarlo,
 * y las funciones reciben un único puntero en lugar de diez variables.
 */
typedef struct
{
    Estado estado;
    int vidas;
    int puntuacion;
    int nivel;                     /* 0 = primer nivel (los arrays empiezan en 0) */
    float velocidad;               /* Módulo de la velocidad actual de la bola    */
    int palaX;
    Bola bola;
    Ladrillo ladrillos[FILAS][COLUMNAS];
    int ladrillosActivos;
} Partida;

/* Los efectos de sonido del juego */
typedef struct
{
    Sound pala;
    Sound pared;
    Sound ladrillo;
    Sound ladrilloDuro;
    Sound vidaPerdida;
    Sound nivelSuperado;
    Sound gameOver;
} Sonidos;

/* ------------------------------------------------------------------ */
/*  Sonido                                                            */
/* ------------------------------------------------------------------ */

/*
 * Crea un pitido "de recreativa" sin necesidad de archivos .wav:
 * generamos nosotros mismos las muestras de una onda cuadrada.
 *
 * Un sonido digital es una lista de números (muestras) que indican la
 * posición de la membrana del altavoz en cada instante. 44100 muestras
 * por segundo es la calidad de un CD.
 *
 * frecuenciaInicial / frecuenciaFinal: en hercios (Hz). Si son distintas,
 *   el tono sube o baja durante el sonido (como un "piuuu").
 * duracion: en segundos.
 */
Sound crearSonido(float frecuenciaInicial, float frecuenciaFinal, float duracion)
{
    int total = (int)(MUESTRAS_POR_SEGUNDO * duracion);

    /* MemAlloc es el malloc de raylib: reserva memoria en el montón (heap)
     * y la deja a cero. "short" es un entero de 16 bits, de -32768 a 32767. */
    short *muestras = MemAlloc(total * sizeof(short));

    float fase = 0.0f;   /* En qué punto del ciclo de la onda vamos (0..1) */

    for (int i = 0; i < total; i++)
    {
        float progreso = (float)i / total;                 /* 0 al empezar, 1 al acabar */
        float frecuencia = frecuenciaInicial +
                           (frecuenciaFinal - frecuenciaInicial) * progreso;

        /* Avanzamos la fase según la frecuencia: a más hercios,
         * más ciclos por segundo y más agudo suena. */
        fase += frecuencia / MUESTRAS_POR_SEGUNDO;
        if (fase >= 1.0f) fase -= 1.0f;

        /* Onda cuadrada: media vuelta arriba, media vuelta abajo */
        float valor = (fase < 0.5f) ? 1.0f : -1.0f;

        /* El volumen baja hasta 0 al final para que no "chasquee" */
        float volumen = 0.25f * (1.0f - progreso);

        muestras[i] = (short)(valor * volumen * 32767);
    }

    /* Un Wave describe los datos en bruto: cuántas muestras hay, cuántas
     * por segundo, de cuántos bits cada una y cuántos canales (1 = mono). */
    Wave onda = {
        .frameCount = (unsigned int)total,
        .sampleRate = MUESTRAS_POR_SEGUNDO,
        .sampleSize = 16,
        .channels   = 1,
        .data       = muestras,
    };

    /* LoadSoundFromWave copia los datos a la tarjeta de sonido, así que
     * después podemos liberar los nuestros. UnloadWave hace el free.      */
    Sound sonido = LoadSoundFromWave(onda);
    UnloadWave(onda);

    return sonido;
}

/* Crea todos los efectos. Cada uno tiene su tono para reconocerlo de oído. */
Sonidos cargarSonidos(void)
{
    Sonidos s;
    s.pala          = crearSonido(440.0f,  440.0f, 0.08f);   /* La                 */
    s.pared         = crearSonido(220.0f,  220.0f, 0.05f);   /* Grave y cortito    */
    s.ladrillo      = crearSonido(880.0f,  880.0f, 0.08f);   /* Agudo              */
    s.ladrilloDuro  = crearSonido(330.0f,  330.0f, 0.10f);   /* "Clonc" metálico   */
    s.vidaPerdida   = crearSonido(400.0f,  100.0f, 0.50f);   /* Tono que cae       */
    s.nivelSuperado = crearSonido(440.0f, 1320.0f, 0.60f);   /* Tono que sube      */
    s.gameOver      = crearSonido(300.0f,   60.0f, 1.20f);   /* Caída larga        */
    return s;
}

/* Todo lo que se carga hay que descargarlo: en C no hay recolector de basura */
void descargarSonidos(Sonidos *s)
{
    UnloadSound(s->pala);
    UnloadSound(s->pared);
    UnloadSound(s->ladrillo);
    UnloadSound(s->ladrilloDuro);
    UnloadSound(s->vidaPerdida);
    UnloadSound(s->nivelSuperado);
    UnloadSound(s->gameOver);
}

/* ------------------------------------------------------------------ */
/*  Bola                                                              */
/* ------------------------------------------------------------------ */

/*
 * Recibe un PUNTERO a la bola: si recibiera "Bola b", modificaría
 * una copia y la bola de main no cambiaría.
 * El radio no se toca porque no cambia al reiniciar.
 */
void reiniciarBola(Bola *b, float velocidad)
{
    b->x = ANCHO / 2.0f;           /* 2.0f: división con decimales, no entera */
    b->y = ALTO / 2.0f;

    /* Sale a 45° hacia abajo y a la derecha, con la velocidad actual */
    float angulo = 45.0f * PI / 180.0f;
    b->velocidadX = velocidad * sinf(angulo);
    b->velocidadY = velocidad * cosf(angulo);
}

/*
 * Cambia lo rápido que va la bola SIN cambiar su dirección.
 * La velocidad es un vector (velocidadX, velocidadY); su longitud
 * (módulo) se calcula con Pitágoras. Dividiendo entre el módulo queda
 * un vector de longitud 1 que solo indica la dirección, y al
 * multiplicarlo por la nueva velocidad obtenemos el resultado.
 */
void cambiarVelocidad(Bola *b, float velocidad)
{
    float modulo = sqrtf(b->velocidadX * b->velocidadX +
                         b->velocidadY * b->velocidadY);
    if (modulo == 0.0f)
        return;                    /* Evitamos dividir entre cero */

    b->velocidadX = b->velocidadX / modulo * velocidad;
    b->velocidadY = b->velocidadY / modulo * velocidad;
}

/* La bola acelera un poco con cada golpe, hasta VEL_MAX */
void acelerar(Partida *p)
{
    p->velocidad = fminf(p->velocidad + VEL_INCREMENTO, VEL_MAX);
    cambiarVelocidad(&p->bola, p->velocidad);
}

/* ------------------------------------------------------------------ */
/*  Ladrillos y partida                                               */
/* ------------------------------------------------------------------ */

/*
 * Los arrays son la excepción: al pasarlos a una función "decaen" a un
 * puntero a su primer elemento, así que aquí se modifica el array original
 * sin necesidad de & ni *.
 * Coloca el muro según el dibujo del nivel y devuelve cuántos ladrillos
 * ha creado (los huecos no cuentan).
 */
int inicializarLadrillos(Ladrillo ladrillos[FILAS][COLUMNAS], int nivel)
{
    int contador = 0;

    for (int i = 0; i < FILAS; i++)
    {
        for (int j = 0; j < COLUMNAS; j++)
        {
            ladrillos[i][j].x = j * (LADR_ANCHO + HUECO) + MARGEN_LATERAL;
            ladrillos[i][j].y = i * (LADR_ALTO + HUECO) + MARGEN_SUPERIOR;

            /* NIVELES[nivel][i] es la cadena de la fila i;
             * NIVELES[nivel][i][j] es su carácter j (un char). */
            switch (NIVELES[nivel][i][j])
            {
                case '#': ladrillos[i][j].golpes = 1; break;
                case '2': ladrillos[i][j].golpes = 2; break;
                default:  ladrillos[i][j].golpes = 0; break;   /* hueco */
            }

            if (ladrillos[i][j].golpes > 0)
                contador++;
        }
    }

    return contador;
}

/* Prepara el nivel p->nivel: muro nuevo, pala centrada y bola en el centro */
void empezarNivel(Partida *p)
{
    p->estado = JUGANDO;
    p->velocidad = VEL_BOLA + p->nivel * VEL_POR_NIVEL;
    p->palaX = (ANCHO - PALA_ANCHO) / 2;
    p->ladrillosActivos = inicializarLadrillos(p->ladrillos, p->nivel);
    reiniciarBola(&p->bola, p->velocidad);
}

/* Empieza una partida desde cero: primer nivel, vidas llenas, 0 puntos */
void nuevaPartida(Partida *p)
{
    p->vidas = VIDAS_INICIALES;
    p->puntuacion = 0;
    p->nivel = 0;
    p->bola.radio = 10.0f;
    empezarNivel(p);
}

/* ------------------------------------------------------------------ */
/*  Lógica de un fotograma                                            */
/* ------------------------------------------------------------------ */

/*
 * Comprueba si la bola choca con algún ladrillo y, si es así, decide
 * hacia dónde rebota.
 *
 * Para saber si ha golpeado por arriba/abajo o por un costado, medimos
 * cuánto se "mete" la bola en el ladrillo por cada lado (el solape).
 * El lado con MENOS solape es por donde ha entrado: si la bola apenas
 * asoma por la izquierda pero está muy metida en vertical, es que ha
 * llegado por la izquierda.
 */
void colisionLadrillos(Partida *p, const Sonidos *s)
{
    Bola *b = &p->bola;

    for (int i = 0; i < FILAS; i++)
    {
        for (int j = 0; j < COLUMNAS; j++)
        {
            /* Puntero al ladrillo ORIGINAL (no una copia) */
            Ladrillo *l = &p->ladrillos[i][j];

            if (l->golpes == 0)
                continue;              /* los rotos y los huecos no chocan */

            /* Cuánto se mete la bola por cada uno de los cuatro lados */
            float solapeIzq = (b->x + b->radio) - l->x;
            float solapeDer = (l->x + LADR_ANCHO) - (b->x - b->radio);
            float solapeArr = (b->y + b->radio) - l->y;
            float solapeAba = (l->y + LADR_ALTO) - (b->y - b->radio);

            /* Si algún solape es negativo, la bola está fuera por ese lado */
            if (solapeIzq < 0 || solapeDer < 0 || solapeArr < 0 || solapeAba < 0)
                continue;

            /* --- Hay choque: el ladrillo pierde un golpe ----------- */
            l->golpes--;
            p->puntuacion += PUNTOS_GOLPE;

            if (l->golpes == 0)
            {
                PlaySound(s->ladrillo);
                p->ladrillosActivos--;
                if (p->ladrillosActivos == 0)
                {
                    p->estado = (p->nivel == NUM_NIVELES - 1) ? VICTORIA : NIVEL_SUPERADO;
                    PlaySound(s->nivelSuperado);
                }
            }
            else
            {
                PlaySound(s->ladrilloDuro);
            }

            /* --- Rebote: por el lado de menor solape --------------- */
            float solapeX = fminf(solapeIzq, solapeDer);
            float solapeY = fminf(solapeArr, solapeAba);

            if (solapeX < solapeY)
            {
                /* Por un costado: cambia la X. Con fabsf fijamos el signo
                 * en lugar de invertirlo, así nunca puede "rebotar hacia
                 * dentro" del ladrillo. */
                b->velocidadX = (solapeIzq < solapeDer) ? -fabsf(b->velocidadX)
                                                        :  fabsf(b->velocidadX);
            }
            else
            {
                /* Por arriba o por abajo: cambia la Y */
                b->velocidadY = (solapeArr < solapeAba) ? -fabsf(b->velocidadY)
                                                        :  fabsf(b->velocidadY);
            }

            acelerar(p);

            /* Un solo ladrillo por fotograma: así la bola no rompe dos a
             * la vez ni rebota dos veces (lo que la dejaría como estaba). */
            return;
        }
    }
}

/* Todo lo que ocurre en un fotograma mientras se juega */
void actualizarJuego(Partida *p, const Sonidos *s)
{
    Bola *b = &p->bola;            /* Atajo para no escribir p->bola. todo el rato */

    /* --- Pala: primero se mueve, después se corrige ---------------- */
    if (IsKeyDown(KEY_LEFT))  p->palaX -= PALA_VEL;
    if (IsKeyDown(KEY_RIGHT)) p->palaX += PALA_VEL;

    if (p->palaX < 0)                  p->palaX = 0;
    if (p->palaX > ANCHO - PALA_ANCHO) p->palaX = ANCHO - PALA_ANCHO;

    /* --- Bola: se mueve sola --------------------------------------- */
    b->x += b->velocidadX;
    b->y += b->velocidadY;

    /* Paredes: como con los ladrillos, fijamos el signo con fabsf.
     * Si solo invirtiéramos, una bola que entrara mucho en la pared
     * podría invertirse en cada fotograma y quedarse "temblando". */
    if (b->x + b->radio > ANCHO && b->velocidadX > 0)
    {
        b->velocidadX = -fabsf(b->velocidadX);
        PlaySound(s->pared);
    }
    if (b->x - b->radio < 0 && b->velocidadX < 0)
    {
        b->velocidadX = fabsf(b->velocidadX);
        PlaySound(s->pared);
    }
    if (b->y - b->radio < 0 && b->velocidadY < 0)
    {
        b->velocidadY = fabsf(b->velocidadY);
        PlaySound(s->pared);
    }

    /* --- Colisión con la pala -------------------------------------- */
    if (b->velocidadY > 0 &&                         /* solo si baja (evita temblar) */
        b->y + b->radio >= PALA_Y &&                 /* llega a la parte de arriba   */
        b->y <= PALA_Y + PALA_ALTO &&                /* no la ha pasado ya           */
        b->x + b->radio >= p->palaX &&               /* no está a la izquierda       */
        b->x - b->radio <= p->palaX + PALA_ANCHO)    /* no está a la derecha         */
    {
        /* impacto: -1 en el borde izquierdo, 0 en el centro, 1 en el derecho */
        float centroPala = p->palaX + PALA_ANCHO / 2.0f;
        float impacto = (b->x - centroPala) / (PALA_ANCHO / 2.0f);

        /* La bola puede tocar con el borde un poco fuera de la pala:
         * limitamos a [-1, 1], igual que limitábamos palaX a la ventana */
        if (impacto < -1.0f) impacto = -1.0f;
        if (impacto >  1.0f) impacto =  1.0f;

        float angulo = impacto * ANGULO_MAX;
        b->velocidadX =  p->velocidad * sinf(angulo);
        b->velocidadY = -p->velocidad * cosf(angulo);   /* negativa: hacia arriba */

        PlaySound(s->pala);
    }

    /* --- La bola cae por abajo: se pierde una vida ----------------- */
    if (b->y - b->radio > ALTO)
    {
        p->vidas--;
        if (p->vidas <= 0)
        {
            p->estado = GAME_OVER;     /* sin break: el bucle sigue dibujando */
            PlaySound(s->gameOver);
        }
        else
        {
            PlaySound(s->vidaPerdida);
            reiniciarBola(b, p->velocidad);
        }
        return;                        /* la bola ya no está junto a los ladrillos */
    }

    /* --- Colisión con los ladrillos -------------------------------- */
    colisionLadrillos(p, s);
}

/* ------------------------------------------------------------------ */
/*  Dibujo                                                            */
/* ------------------------------------------------------------------ */

/*
 * Dibuja un texto grande centrado en la pantalla y, debajo, uno pequeño.
 * Un string en C es un puntero al primer char de un array terminado en '\0'.
 * "const" indica que la función no va a modificar el texto.
 */
void dibujarMensaje(const char *msg, Color color, const char *subtitulo)
{
    int anchoTexto = MeasureText(msg, TAM_MENSAJE);
    DrawText(msg,
             (ANCHO - anchoTexto) / 2,         /* centrado horizontal */
             ALTO / 2 - TAM_MENSAJE / 2,       /* centrado vertical   */
             TAM_MENSAJE, color);

    int anchoSub = MeasureText(subtitulo, TAM_SUBTITULO);
    DrawText(subtitulo,
             (ANCHO - anchoSub) / 2,
             ALTO / 2 + TAM_MENSAJE / 2 + 20,  /* un poco por debajo */
             TAM_SUBTITULO, LIGHTGRAY);
}

/*
 * Recibe un puntero a const: solo va a LEER la partida.
 * Pasar un puntero es más barato que copiar el struct entero (que
 * incluye los 50 ladrillos), y const nos protege de cambiarlo sin querer.
 */
void dibujarJuego(const Partida *p)
{
    /* Un color por fila, como en las recreativas */
    static const Color colores[FILAS] = { RED, ORANGE, YELLOW, GREEN, BLUE };

    BeginDrawing();
    ClearBackground(BLACK);

    /* Muro: solo los ladrillos que siguen en pie */
    for (int i = 0; i < FILAS; i++)
    {
        for (int j = 0; j < COLUMNAS; j++)
        {
            const Ladrillo *l = &p->ladrillos[i][j];

            if (l->golpes == 0)
                continue;

            if (l->golpes >= 2)
            {
                /* Ladrillo duro: gris con un borde blanco */
                DrawRectangle((int)l->x, (int)l->y, LADR_ANCHO, LADR_ALTO, GRAY);
                DrawRectangleLines((int)l->x, (int)l->y, LADR_ANCHO, LADR_ALTO, WHITE);
            }
            else
            {
                DrawRectangle((int)l->x, (int)l->y, LADR_ANCHO, LADR_ALTO, colores[i]);
            }
        }
    }

    /* Bola y pala (los (int) dejan claro que perdemos decimales a propósito) */
    DrawCircle((int)p->bola.x, (int)p->bola.y, p->bola.radio, RED);
    DrawRectangle(p->palaX, PALA_Y, PALA_ANCHO, PALA_ALTO, SKYBLUE);

    /* Marcador */
    DrawText(TextFormat("Nivel: %d/%d   Vidas: %d   Puntos: %d",
                        p->nivel + 1, NUM_NIVELES, p->vidas, p->puntuacion),
             10, 10, 20, WHITE);

    /* Mensaje, encima de todo.
     * En C, sin break, la ejecución sigue en el siguiente case. */
    switch (p->estado)
    {
        case NIVEL_SUPERADO:
            dibujarMensaje(TextFormat("NIVEL %d SUPERADO", p->nivel + 1), YELLOW,
                           "Pulsa ENTER para el siguiente nivel");
            break;
        case GAME_OVER:
            dibujarMensaje("GAME OVER", RED, "Pulsa ENTER para volver a jugar");
            break;
        case VICTORIA:
            dibujarMensaje("VICTORIA", GREEN, "Pulsa ENTER para volver a jugar");
            break;
        default:
            break;                     /* JUGANDO: nada que mostrar */
    }

    EndDrawing();
}

/* ------------------------------------------------------------------ */
/*  Programa principal                                                */
/* ------------------------------------------------------------------ */

int main(void)
{
    InitWindow(ANCHO, ALTO, "Arkanoid");
    InitAudioDevice();             /* Abre la tarjeta de sonido */
    SetTargetFPS(60);

    Sonidos sonidos = cargarSonidos();

    /* La partida se declara FUERA del while: tiene que conservar
     * su valor de un fotograma al siguiente.                       */
    Partida partida;
    nuevaPartida(&partida);        /* &partida = la dirección de partida */

    /* --- Bucle de juego: cada vuelta es un fotograma ------------- */
    while (!WindowShouldClose())
    {
        /* ========================================================
         * 1. LÓGICA: depende del estado.
         *    Al acabar un nivel o la partida, la pantalla queda
         *    congelada hasta que se pulse ENTER.
         * ======================================================== */
        switch (partida.estado)
        {
            case JUGANDO:
                actualizarJuego(&partida, &sonidos);
                break;

            case NIVEL_SUPERADO:
                if (IsKeyPressed(KEY_ENTER))   /* Pressed: solo el fotograma en que se pulsa */
                {
                    partida.nivel++;
                    empezarNivel(&partida);
                }
                break;

            case GAME_OVER:
            case VICTORIA:                     /* Sin break: los dos casos hacen lo mismo */
                if (IsKeyPressed(KEY_ENTER))
                    nuevaPartida(&partida);
                break;
        }

        /* ========================================================
         * 2. DIBUJO: se ejecuta SIEMPRE, se esté jugando o no.
         * ======================================================== */
        dibujarJuego(&partida);
    }

    /* Se libera en orden inverso al que se creó */
    descargarSonidos(&sonidos);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
