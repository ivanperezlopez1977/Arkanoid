<div align="center">

# 🧱 Arkanoid en C

**Un rompeladrillos clásico escrito en C puro con [raylib](https://www.raylib.com/)**

![C](https://img.shields.io/badge/lenguaje-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![raylib](https://img.shields.io/badge/raylib-5.x-black?style=for-the-badge)
![Windows](https://img.shields.io/badge/Windows-MSYS2-0078D6?style=for-the-badge&logo=windows&logoColor=white)
![Linux](https://img.shields.io/badge/Linux-GCC-FCC624?style=for-the-badge&logo=linux&logoColor=black)
![Licencia](https://img.shields.io/badge/licencia-GPLv3-green?style=for-the-badge)

<table>
  <tr>
    <td align="center"><img src="docs/captura.png" alt="Partida en curso en el nivel 3, con ladrillos duros" width="270"><br><sub>🎮 Partida en curso</sub></td>
    <td align="center"><img src="docs/nivel.png" alt="Pantalla de nivel superado" width="270"><br><sub>⭐ Nivel superado</sub></td>
    <td align="center"><img src="docs/gameover.png" alt="Pantalla de Game Over" width="270"><br><sub>💀 Game Over</sub></td>
  </tr>
</table>

</div>

---

## 📖 Índice

- [Sobre el proyecto](#-sobre-el-proyecto)
- [Cómo se juega](#️-cómo-se-juega)
- [Instalación en Windows (MSYS2)](#️-instalación-en-windows-msys2)
- [Instalación en Linux](#-instalación-en-linux)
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
- 🔴 Bola con rebotes en paredes, pala y ladrillos, también **por los costados** de los ladrillos
- 🎯 El **ángulo de rebote** depende de la zona de la pala en la que golpee la bola (hasta 60°)
- 🚀 La bola **acelera** con cada golpe a un ladrillo, y cada nivel empieza más rápido
- 🧱 **3 niveles** con distintas formas de muro (5 filas × 10 columnas como máximo)
- 🩶 **Ladrillos duros** (grises) que necesitan dos golpes
- 💥 **+10 puntos** por cada golpe a un ladrillo
- ❤️ **3 vidas**: pierdes una cada vez que la bola cae por abajo
- 🔊 **Efectos de sonido** generados por código, sin archivos de audio
- 🏆 Pantallas de **NIVEL SUPERADO**, **VICTORIA** y **GAME OVER**
- 🔁 **Volver a jugar** con <kbd>Enter</kbd> sin cerrar el juego
- 📊 Marcador de nivel, vidas y puntos en pantalla
- ⏱️ 60 FPS en una ventana de 800 × 600

---

## 🕹️ Cómo se juega

| Tecla | Acción |
|:-----:|--------|
| <kbd>←</kbd> | Mover la pala a la izquierda |
| <kbd>→</kbd> | Mover la pala a la derecha |
| <kbd>Enter</kbd> | Pasar al siguiente nivel o volver a jugar |
| <kbd>Esc</kbd> | Salir del juego |

**Objetivo:** supera los 3 niveles sin dejar caer la bola más de 3 veces en toda la partida.

---

## 🛠️ Instalación en Windows (MSYS2)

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

### 3. Instalar GCC, make y raylib

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-toolchain mingw-w64-ucrt-x86_64-raylib make
```

Pulsa <kbd>Enter</kbd> para aceptar todos los paquetes del grupo `toolchain`. El grupo ya incluye `mingw32-make`, para usar desde PowerShell o CMD; el paquete `make` añade la orden `make` para la terminal UCRT64.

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

## 🐧 Instalación en Linux

En Linux solo hacen falta **GCC**, **make** y **raylib** (versión 5 o posterior). Muchas distribuciones ya traen raylib en sus repositorios.

### Opción A: desde el gestor de paquetes

| Distribución | Comando |
|--------------|---------|
| Debian 14+ / Ubuntu recientes | `sudo apt install build-essential libraylib-dev` |
| Fedora | `sudo dnf install gcc make raylib-devel` |
| Arch Linux / Manjaro | `sudo pacman -S gcc make raylib` |

> [!NOTE]
> En versiones antiguas de Debian y Ubuntu el paquete `libraylib-dev` no existe o es demasiado viejo. En ese caso, usa la opción B.

### Opción B: compilar raylib desde el código fuente

Sirve en cualquier distribución. Ejemplo para Debian / Ubuntu:

1. Instala las herramientas y las bibliotecas de sistema que necesita raylib (gráficos, ventanas y sonido):

   ```bash
   sudo apt install build-essential git cmake \
       libasound2-dev libx11-dev libxrandr-dev libxi-dev libxcursor-dev \
       libxinerama-dev libgl1-mesa-dev libglu1-mesa-dev \
       libwayland-dev libxkbcommon-dev
   ```

2. Descarga raylib, compílalo como biblioteca compartida e instálalo:

   ```bash
   git clone --depth 1 https://github.com/raysan5/raylib.git
   cd raylib
   cmake -B build -DBUILD_SHARED_LIBS=ON
   cmake --build build
   sudo cmake --install build
   sudo ldconfig
   ```

   `ldconfig` actualiza la lista de bibliotecas del sistema para que el juego encuentre `libraylib.so` al arrancar.

### Comprobar la instalación

```bash
gcc --version
```

---

## 🚀 Compilar y ejecutar

Clona el repositorio:

```bash
git clone https://github.com/ivanperezlopez1977/Arkanoid.git
cd Arkanoid
```

### Con make (recomendado)

El `Makefile` detecta si estás en Windows o en Linux y usa las opciones adecuadas:

| Orden | Qué hace |
|-------|----------|
| `make` | Compila el juego (solo si `main.c` ha cambiado) |
| `make run` | Compila si hace falta y ejecuta el juego |
| `make clean` | Borra el ejecutable |

> [!TIP]
> **Windows:** en la terminal UCRT64 usa `make`. Desde **PowerShell** o **CMD** la orden se llama `mingw32-make` (por ejemplo, `mingw32-make run`).

### A mano, en Windows (terminal UCRT64, PowerShell o CMD)

```bash
gcc -Wall -Wextra main.c -o arkanoid.exe -lraylib -lopengl32 -lgdi32 -lwinmm
./arkanoid.exe
```

### A mano, en Linux

```bash
gcc -Wall -Wextra main.c -o arkanoid -lraylib -lm
./arkanoid
```

| Opción | Para qué sirve |
|--------|----------------|
| `-Wall -Wextra` | Activa los avisos del compilador (muy recomendable al aprender) |
| `-o arkanoid` | Nombre del ejecutable (en Linux no lleva `.exe`) |
| `-lraylib` | Enlaza la biblioteca raylib |
| `-lopengl32 -lgdi32 -lwinmm` | Solo Windows: bibliotecas del sistema que necesita raylib |
| `-lm` | Solo Linux: la biblioteca matemática (`sinf`, `cosf`, `sqrtf`…). En Windows va incluida |

> [!NOTE]
> **Windows:** el ejecutable enlaza raylib de forma dinámica, así que necesita `libraylib.dll` y `glfw3.dll`. Si lo lanzas desde la terminal UCRT64 o tienes `ucrt64\bin` en el `Path`, funciona directamente. Para llevarlo a otro PC, copia esas DLL junto al `.exe`.

> [!TIP]
> **Windows:** añade `-mwindows` al comando de compilación si no quieres que se abra una ventana de consola junto al juego.

> [!TIP]
> **Linux:** si `gcc` no encuentra raylib, prueba a pedirle las opciones a `pkg-config`:
>
> ```bash
> gcc -Wall -Wextra main.c -o arkanoid $(pkg-config --cflags --libs raylib) -lm
> ```
>
> Y si al ejecutar aparece `error while loading shared libraries: libraylib.so`, ejecuta `sudo ldconfig`.

---

## 🧩 Cómo funciona el código

```
Arkanoid/
├── main.c           # Todo el juego
├── Makefile         # Compilar con make
├── docs/            # Capturas para este README
├── LICENSE
└── README.md
```

### Tipos de datos

| Tipo | Qué guarda |
|------|------------|
| `Bola` | Posición del centro, velocidad en X/Y y radio |
| `Ladrillo` | Esquina superior izquierda y `golpes` que le quedan (0 = roto) |
| `Estado` | `JUGANDO`, `NIVEL_SUPERADO`, `GAME_OVER` o `VICTORIA` |
| `Partida` | Todo el estado de una partida: vidas, puntos, nivel, velocidad, pala, bola y muro |
| `Sonidos` | Los efectos de sonido del juego |

### Funciones

| Función | Qué hace |
|---------|----------|
| `crearSonido(...)` | Genera un pitido de onda cuadrada a partir de sus muestras |
| `cargarSonidos()` / `descargarSonidos(...)` | Crean y liberan todos los efectos |
| `reiniciarBola(...)` | Devuelve la bola al centro, saliendo a 45° |
| `cambiarVelocidad(...)` / `acelerar(...)` | Cambian la rapidez de la bola sin cambiar su dirección |
| `inicializarLadrillos(...)` | Coloca el muro según el dibujo del nivel y devuelve cuántos ladrillos ha creado |
| `empezarNivel(...)` / `nuevaPartida(...)` | Preparan un nivel o una partida desde cero |
| `colisionLadrillos(...)` | Detecta el choque con un ladrillo y decide por qué lado rebota |
| `actualizarJuego(...)` | Toda la lógica de un fotograma: pala, bola, paredes, vidas… |
| `dibujarMensaje(...)` | Escribe un texto grande centrado con un subtítulo debajo |
| `dibujarJuego(...)` | Dibuja la pantalla completa |

### El bucle de juego

Cada vuelta del `while` es un fotograma y tiene dos fases:

```mermaid
flowchart LR
    A[Inicio] --> B{¿Cerrar ventana?}
    B -- No --> C{¿estado?}
    C -- JUGANDO --> D[1. Lógica<br>pala · bola · colisiones<br>vidas · puntos]
    C -- otro --> G[¿ENTER?<br>siguiente nivel<br>o nueva partida]
    D --> E[2. Dibujo<br>muro · bola · pala<br>marcador · mensaje]
    G --> E
    E --> B
    B -- Sí --> F[Fin]
```

1. **Lógica**: mientras se juega, mueve la pala y la bola, comprueba los choques y actualiza vidas, puntos y estado. En las demás pantallas solo espera a que se pulse <kbd>Enter</kbd>.
2. **Dibujo**: se ejecuta **siempre**, por eso al acabar un nivel o la partida la pantalla se queda congelada con el mensaje.

### Rebote en la pala

Al chocar con la pala se calcula dónde ha golpeado la bola, como un valor `impacto` entre **-1** (borde izquierdo) y **1** (borde derecho), con 0 en el centro. Ese valor se convierte en un ángulo de hasta `ANGULO_MAX` y la velocidad se reparte con trigonometría (`sinf` / `cosf` de `<math.h>`):

```c
float angulo = impacto * ANGULO_MAX;
bola.velocidadX =  VEL_BOLA * sinf(angulo);
bola.velocidadY = -VEL_BOLA * cosf(angulo);   /* negativa: hacia arriba */
```

Así la bola siempre sale a la misma velocidad, pero con más inclinación cuanto más lejos del centro golpee.

### Rebote en los ladrillos

Para saber si la bola ha golpeado un ladrillo por arriba/abajo o por un costado, se mide cuánto se «mete» en él por cada uno de los cuatro lados (el **solape**). El lado con menos solape es por donde ha entrado: si es un costado, se invierte la velocidad en X; si no, la de Y.

### Niveles

Cada nivel es un «dibujo» de texto en el array `NIVELES`, así que añadir uno nuevo es tan fácil como escribir otras 5 líneas:

```c
{   /* Nivel 3: una pirámide con la cúspide reforzada */
    "....22....",
    "...2##2...",
    "..######..",
    ".2######2.",
    "##########",
},
```

| Carácter | Significado |
|:--------:|-------------|
| `#` | Ladrillo normal (1 golpe) |
| `2` | Ladrillo duro (2 golpes) |
| `.` | Hueco |

### Sonidos

No hay archivos `.wav`: `crearSonido` rellena un array con las **muestras** de una onda cuadrada (44 100 por segundo) y se lo pasa a raylib con `LoadSoundFromWave`. Cambiando la frecuencia durante el sonido se consiguen efectos que suben (nivel superado) o bajan (vida perdida, *game over*).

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
| `TAM_MENSAJE` | 60 | Tamaño de letra de los mensajes grandes |
| `VEL_BOLA` | 7 | Velocidad de la bola al empezar el primer nivel |
| `VEL_POR_NIVEL` | 0,5 | Velocidad extra con la que empieza cada nivel |
| `VEL_INCREMENTO` | 0,08 | Lo que acelera la bola con cada golpe a un ladrillo |
| `VEL_MAX` | 12 | Velocidad máxima de la bola |
| `ANGULO_MAX` | 60° | Ángulo máximo de rebote en los extremos de la pala |
| `VIDAS_INICIALES` | 3 | Vidas al empezar la partida |
| `PUNTOS_GOLPE` | 10 | Puntos por cada golpe a un ladrillo |

---

## 🗺️ Hoja de ruta

- [x] Ventana y bucle de juego
- [x] Pala con movimiento y límites
- [x] Bola con rebotes en paredes y pala
- [x] Muro de ladrillos de colores
- [x] Romper ladrillos al chocar con la bola
- [x] Puntuación y vidas
- [x] Pantallas de victoria y *game over*
- [x] Volver a jugar sin cerrar el juego (con <kbd>Enter</kbd>)
- [x] Ángulo de rebote según la zona de la pala en la que golpee la bola
- [x] Rebote lateral al golpear un ladrillo por un costado
- [x] Aumentar la velocidad a medida que avanza la partida
- [x] Sonidos y varios niveles

---

## 📜 Licencia

Distribuido bajo la licencia **GNU GPL v3**. Consulta el archivo [LICENSE](LICENSE) para más detalles.

<div align="center">

Hecho con ❤️ y C por **[ivanperezlopez1977](https://github.com/ivanperezlopez1977)**

</div>
