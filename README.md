<div align="center">

# 🧱 Arkanoid en C

**Un rompeladrillos clásico escrito en C puro con [raylib](https://www.raylib.com/)**

![C](https://img.shields.io/badge/lenguaje-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![raylib](https://img.shields.io/badge/raylib-5.x-black?style=for-the-badge)
![Windows](https://img.shields.io/badge/Windows-MSYS2-0078D6?style=for-the-badge&logo=windows&logoColor=white)
![Licencia](https://img.shields.io/badge/licencia-GPLv3-green?style=for-the-badge)

<table>
  <tr>
    <td align="center"><img src="docs/captura.png" alt="Partida en curso" width="400"><br><sub>🎮 Partida en curso</sub></td>
    <td align="center"><img src="docs/gameover.png" alt="Pantalla de Game Over" width="400"><br><sub>💀 Game Over</sub></td>
  </tr>
</table>

</div>

---

## 📖 Índice

- [Sobre el proyecto](#-sobre-el-proyecto)
- [Cómo se juega](#️-cómo-se-juega)
- [Instalación del compilador (MSYS2)](#️-instalación-del-compilador-msys2)
- [Compilar y ejecutar](#-compilar-y-ejecutar)
- [Cómo funciona el código](#-cómo-funciona-el-código)
- [Hoja de ruta](#️-hoja-de-ruta)
- [Licencia](#-licencia)

---

## 🎮 Sobre el proyecto

Proyecto de aprendizaje en el que se construye, paso a paso, un juego de tipo *Arkanoid / Breakout* con **C** y la biblioteca gráfica **raylib**.

El código está **muy comentado con fines didácticos**: explica conceptos de C como los punteros, los `struct`, los `enum`, los inicializadores designados o por qué los arrays “decaen” a punteros, a menudo comparándolos con C#.

### ✨ Características

- 🟦 Pala controlada con el teclado y limitada a la pantalla
- 🔴 Bola con rebotes en paredes, pala y ladrillos
- 🎯 El **ángulo de rebote** depende de la zona de la pala en la que golpee la bola (hasta 60°)
- 🌈 Muro de **50 ladrillos** (5 filas × 10 columnas) de colores
- 💥 Los ladrillos se rompen al golpearlos (**+10 puntos** cada uno)
- ❤️ **3 vidas**: pierdes una cada vez que la bola cae por abajo
- 🏆 Pantallas de **VICTORIA** y **GAME OVER**
- 📊 Marcador de vidas y puntos en pantalla
- ⏱️ 60 FPS en una ventana de 800 × 600

---

## 🕹️ Cómo se juega

| Tecla | Acción |
|:-----:|--------|
| <kbd>←</kbd> | Mover la pala a la izquierda |
| <kbd>→</kbd> | Mover la pala a la derecha |
| <kbd>Esc</kbd> | Salir del juego |

**Objetivo:** rompe los 50 ladrillos sin dejar caer la bola más de 3 veces. La puntuación máxima es de **500 puntos**.

---

## 🛠️ Instalación del compilador (MSYS2)

En Windows usamos **[MSYS2](https://www.msys2.org/)**, que proporciona `gcc` y un gestor de paquetes (`pacman`) con el que se instala raylib en un solo comando.

### 1. Descargar e instalar MSYS2

1. Descarga el instalador desde **https://www.msys2.org/**.
2. Ejecútalo y acepta la ruta por defecto (`C:\msys64`) o elige otra (por ejemplo `D:\msys64`).
3. Al terminar, abre la terminal **MSYS2 UCRT64** desde el menú Inicio.

> [!IMPORTANT]
> Usa siempre la terminal **UCRT64** (icono dorado). Los paquetes de cada entorno (`ucrt64`, `mingw64`, `clang64`…) son independientes, y este proyecto está preparado para **UCRT64**.

### 2. Actualizar el sistema

```bash
pacman -Syu
```

Si la terminal se cierra sola durante la actualización, vuelve a abrirla y repite el comando hasta que diga que no hay nada que actualizar.

### 3. Instalar GCC y raylib

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-toolchain mingw-w64-ucrt-x86_64-raylib
```

Pulsa <kbd>Enter</kbd> para aceptar todos los paquetes del grupo `toolchain`.

### 4. Comprobar la instalación

```bash
gcc --version
```

Deberías ver algo como `gcc.exe (Rev…, Built by MSYS2 project) …`.

### 5. (Opcional) Añadir el compilador al PATH de Windows

Para usar `gcc` desde **PowerShell**, **CMD** o **VS Code**, añade esta carpeta a la variable de entorno `Path` de tu usuario:

```
C:\msys64\ucrt64\bin
```

*(Ajústala si instalaste MSYS2 en otra unidad, por ejemplo `D:\msys64\ucrt64\bin`).*

Ruta: **Inicio → «Editar las variables de entorno del sistema» → Variables de entorno → Path → Editar → Nuevo**.

---

## 🚀 Compilar y ejecutar

Clona el repositorio:

```bash
git clone https://github.com/ivanperezlopez1977/Arkanoid.git
cd Arkanoid
```

Compila:

```bash
gcc -Wall -Wextra main.c -o arkanoid.exe -lraylib -lopengl32 -lgdi32 -lwinmm
```

Y juega:

```bash
./arkanoid.exe
```

| Opción | Para qué sirve |
|--------|----------------|
| `-Wall -Wextra` | Activa los avisos del compilador (muy recomendable al aprender) |
| `-lraylib` | Enlaza la biblioteca raylib |
| `-lopengl32 -lgdi32 -lwinmm` | Bibliotecas de Windows que necesita raylib |

> [!NOTE]
> El ejecutable enlaza raylib de forma dinámica, así que necesita `libraylib.dll` y `glfw3.dll`. Si lo lanzas desde la terminal UCRT64 o tienes `ucrt64\bin` en el `Path`, funciona directamente. Para llevarlo a otro PC, copia esas DLL junto al `.exe`.

> [!TIP]
> Añade `-mwindows` al comando de compilación si no quieres que se abra una ventana de consola junto al juego.

---

## 🧩 Cómo funciona el código

```
Arkanoid/
├── main.c           # Todo el juego
├── docs/            # Capturas para este README
├── LICENSE
└── README.md
```

### Tipos de datos

| Tipo | Qué guarda |
|------|------------|
| `Bola` | Posición del centro, velocidad en X/Y y radio |
| `Ladrillo` | Esquina superior izquierda y si sigue `activo` |
| `Estado` | `JUGANDO`, `GAME_OVER` o `VICTORIA` |

### Funciones

| Función | Qué hace |
|---------|----------|
| `reiniciarBola(Bola *b)` | Devuelve la bola al centro con su velocidad inicial |
| `inicializarLadrillos(...)` | Coloca el muro y devuelve cuántos ladrillos ha creado |
| `dibujarMensaje(msg, color)` | Escribe un texto grande centrado en pantalla |

### El bucle de juego

Cada vuelta del `while` es un fotograma y tiene dos fases:

```mermaid
flowchart LR
    A[Inicio] --> B{¿Cerrar ventana?}
    B -- No --> C{¿estado == JUGANDO?}
    C -- Sí --> D[1. Lógica<br>pala · bola · colisiones<br>vidas · puntos]
    C -- No --> E
    D --> E[2. Dibujo<br>muro · bola · pala<br>marcador · mensaje]
    E --> B
    B -- Sí --> F[Fin]
```

1. **Lógica**: solo se ejecuta mientras se juega. Mueve la pala y la bola, comprueba los choques y actualiza vidas, puntos y estado.
2. **Dibujo**: se ejecuta **siempre**, por eso al acabar la partida la pantalla se queda congelada con el mensaje final.

### Rebote en la pala

Al chocar con la pala se calcula dónde ha golpeado la bola, como un valor `impacto` entre **-1** (borde izquierdo) y **1** (borde derecho), con 0 en el centro. Ese valor se convierte en un ángulo de hasta `ANGULO_MAX` y la velocidad se reparte con trigonometría (`sinf` / `cosf` de `<math.h>`):

```c
float angulo = impacto * ANGULO_MAX;
bola.velocidadX =  VEL_BOLA * sinf(angulo);
bola.velocidadY = -VEL_BOLA * cosf(angulo);   /* negativa: hacia arriba */
```

Así la bola siempre sale a la misma velocidad, pero con más inclinación cuanto más lejos del centro golpee.

### Parámetros ajustables

Las constantes al principio de `main.c` permiten cambiar el juego fácilmente:

| Constante | Valor | Descripción |
|-----------|:-----:|-------------|
| `ANCHO` × `ALTO` | 800 × 600 | Tamaño de la ventana |
| `PALA_ANCHO` × `PALA_ALTO` | 100 × 20 | Tamaño de la pala |
| `PALA_VEL` | 8 | Velocidad de la pala (píxeles por fotograma) |
| `FILAS` × `COLUMNAS` | 5 × 10 | Tamaño del muro |
| `LADR_ANCHO` × `LADR_ALTO` | 70 × 20 | Tamaño de cada ladrillo |
| `HUECO` | 5 | Separación entre ladrillos |
| `TAM_MENSAJE` | 60 | Tamaño de letra de VICTORIA / GAME OVER |
| `VEL_BOLA` | 7 | Velocidad de la bola tras rebotar en la pala |
| `ANGULO_MAX` | 60° | Ángulo máximo de rebote en los extremos de la pala |

---

## 🗺️ Hoja de ruta

- [x] Ventana y bucle de juego
- [x] Pala con movimiento y límites
- [x] Bola con rebotes en paredes y pala
- [x] Muro de ladrillos de colores
- [x] Romper ladrillos al chocar con la bola
- [x] Puntuación y vidas
- [x] Pantallas de victoria y *game over*
- [ ] Volver a jugar sin cerrar el juego (por ejemplo, con <kbd>Enter</kbd>)
- [x] Ángulo de rebote según la zona de la pala en la que golpee la bola
- [ ] Rebote lateral al golpear un ladrillo por un costado
- [ ] Aumentar la velocidad a medida que avanza la partida
- [ ] Sonidos y varios niveles

---

## 📜 Licencia

Distribuido bajo la licencia **GNU GPL v3**. Consulta el archivo [LICENSE](LICENSE) para más detalles.

<div align="center">

Hecho con ❤️ y C por **[ivanperezlopez1977](https://github.com/ivanperezlopez1977)**

</div>
