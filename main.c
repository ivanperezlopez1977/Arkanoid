#include <raylib.h>

#define ANCHO      800
#define ALTO       600
#define PALA_ANCHO 100
#define PALA_ALTO  20
#define PALA_Y     (ALTO - 40)
#define PALA_VEL   8

typedef struct {
    float x, y;
    float velocidadX, velocidadY;
    float radio;
} Bola;

#define FILAS      5
#define COLUMNAS   10
#define LADR_ANCHO 70
#define LADR_ALTO  20
#define HUECO 5
#define MARGEN_LATERAL 35
#define MARGEN_SUPERIOR 50

typedef struct {
    float x, y;
    bool activo;
} Ladrillo;

int main(void) {
    InitWindow(ANCHO, ALTO, "Arkanoid");
    SetTargetFPS(60);

    int palaX = (ANCHO - PALA_ANCHO) / 2;

    Bola bola = {
        .x = ANCHO / 2.0f,
        .y = ALTO / 2.0f,
        .velocidadX = 5.0f,
        .velocidadY = 5.0f,
        .radio = 10.0f
    };

    Ladrillo ladrillos[FILAS][COLUMNAS];

    for (int i = 0; i < FILAS; i++) {
        for (int j = 0; j < COLUMNAS; j++) {
            ladrillos[i][j].x = j * (LADR_ANCHO + HUECO) + MARGEN_LATERAL;
            ladrillos[i][j].y = i * (LADR_ALTO + HUECO) + MARGEN_SUPERIOR;
            ladrillos[i][j].activo = true;
        }
    }

    Color colores[FILAS] = { RED, ORANGE, YELLOW, GREEN, BLUE };

    while (!WindowShouldClose()) {

        if (IsKeyDown(KEY_LEFT))  palaX -= PALA_VEL;
        if (IsKeyDown(KEY_RIGHT)) palaX += PALA_VEL;

        if (palaX < 0)                  palaX = 0;
        if (palaX > ANCHO - PALA_ANCHO) palaX = ANCHO - PALA_ANCHO;

        bola.x += bola.velocidadX;
        bola.y += bola.velocidadY;

        if (bola.x + bola.radio > ANCHO) bola.velocidadX = -bola.velocidadX;
        if (bola.x - bola.radio < 0) bola.velocidadX = -bola.velocidadX;
        if (bola.y - bola.radio < 0) bola.velocidadY = -bola.velocidadY;


        if (bola.velocidadY > 0 &&                          /* solo si baja       */
            bola.y + bola.radio >= PALA_Y &&                /* llega arriba pala  */
            bola.y <= PALA_Y + PALA_ALTO &&                 /* no la ha pasado    */
            bola.x + bola.radio >= palaX &&                 /* no está a la izq.  */
            bola.x - bola.radio <= palaX + PALA_ANCHO)      /* no está a la der.  */
        {
            bola.velocidadY = -bola.velocidadY;
        }

        if (bola.y - bola.radio > ALTO) {
            bola.x = ANCHO / 2.0f;
            bola.y = ALTO / 2.0f;
            bola.velocidadX = 5.0f;
            bola.velocidadY = 5.0f;
        }

        bool rebotado=false;
        
        for (int i = 0; i < FILAS; i++) {
            for (int j = 0; j < COLUMNAS; j++) {
                Ladrillo *l = &ladrillos[i][j];

                if (!l->activo) continue;

                //Colisión
                if (bola.x + bola.radio >= l->x &&
                    bola.x - bola.radio <= l->x + LADR_ANCHO &&
                    bola.y + bola.radio >= l->y &&
                    bola.y - bola.radio <= l->y + LADR_ALTO)
                {
                    l->activo = false;
                    if(rebotado) continue; // Evitar rebotar varias veces en un mismo frame 
                    bola.velocidadY = -bola.velocidadY;
                    rebotado = true;
                }
            }
        }

        BeginDrawing();
        ClearBackground(BLACK);
        
        for (int i = 0; i < FILAS; i++) {
            for (int j = 0; j < COLUMNAS; j++) {
                if (ladrillos[i][j].activo)
                    DrawRectangle((int)ladrillos[i][j].x, (int)ladrillos[i][j].y,
                          LADR_ANCHO, LADR_ALTO, colores[i]);
            }
        }

        DrawCircle((int)bola.x, (int)bola.y, bola.radio, RED);
        DrawRectangle(palaX, PALA_Y, PALA_ANCHO, PALA_ALTO, SKYBLUE);
        DrawText(TextFormat("palaX = %d", palaX), 10, 10, 20, WHITE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}