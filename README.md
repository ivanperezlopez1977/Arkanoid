<div align="center">

# 🧱 Arkanoid en C

**Un clon clásico del rompeladrillos escrito en C puro con [raylib](https://www.raylib.com/)**

![C](https://img.shields.io/badge/lenguaje-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![raylib](https://img.shields.io/badge/raylib-5.x-black?style=for-the-badge)
![Windows](https://img.shields.io/badge/Windows-MSYS2-0078D6?style=for-the-badge&logo=windows&logoColor=white)
![Licencia](https://img.shields.io/badge/licencia-GPLv3-green?style=for-the-badge)

<img src="docs/captura.png" alt="Captura del juego" width="600">

</div>

---

## 📖 Índice

- [Sobre el proyecto](#-sobre-el-proyecto)
- [Controles](#-controles)
- [Instalación del compilador (MSYS2)](#️-instalación-del-compilador-msys2)
- [Compilar y ejecutar](#-compilar-y-ejecutar)
- [Estructura del código](#-estructura-del-código)
- [Hoja de ruta](#️-hoja-de-ruta)
- [Licencia](#-licencia)

---

## 🎮 Sobre el proyecto

Proyecto de aprendizaje en el que se va construyendo, paso a paso, un juego de tipo *Arkanoid / Breakout* usando **C** y la biblioteca gráfica **raylib**.

Actualmente incluye:

- 🟦 Pala controlada con el teclado
- 🔴 Bola con rebotes en paredes y en la pala
- 🌈 Muro de **5 × 10 ladrillos** de colores
- 🔁 Reaparición de la bola cuando se cae por abajo
- ⏱️ Juego a 60 FPS en una ventana de 800 × 600

---

## 🕹️ Controles

| Tecla | Acción |
|:-----:|--------|
| <kbd>←</kbd> | Mover la pala a la izquierda |
| <kbd>→</kbd> | Mover la pala a la derecha |
| <kbd>Esc</kbd> | Salir del juego |

---

## 🛠️ Instalación del compilador (MSYS2)

En Windows usamos **[MSYS2](https://www.msys2.org/)**, que proporciona `gcc` y un gestor de paquetes (`pacman`) con el que instalar raylib en un solo comando.

### 1. Descargar e instalar MSYS2

1. Descarga el instalador desde **https://www.msys2.org/**.
2. Ejecútalo y acepta la ruta por defecto (`C:\msys64`) o elige otra (por ejemplo `D:\msys64`).
3. Al terminar, abre la terminal **MSYS2 UCRT64** desde el menú Inicio.

> [!IMPORTANT]
> Usa siempre la terminal **UCRT64** (icono amarillo/dorado). Los paquetes de cada entorno (`ucrt64`, `mingw64`, `clang64`…) son independientes, y este proyecto está preparado para **UCRT64**.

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

Para poder usar `gcc` desde **PowerShell**, **CMD** o **VS Code**, añade esta carpeta a la variable de entorno `Path` de tu usuario:

```
C:\msys64\ucrt64\bin
```

*(Ajústala si instalaste MSYS2 en otra unidad, p. ej. `D:\msys64\ucrt64\bin`.)*

Ruta: **Inicio → "Editar las variables de entorno del sistema" → Variables de entorno → Path → Editar → Nuevo**.

---

## 🚀 Compilar y ejecutar

Clona el repositorio:

```bash
git clone https://github.com/ivanperezlopez1977/Arkanoid.git
cd Arkanoid
```

Compila:

```bash
gcc main.c -o arkanoid.exe -Wall -lraylib -lopengl32 -lgdi32 -lwinmm
```

Y juega:

```bash
./arkanoid.exe
```

> [!NOTE]
> El ejecutable enlaza raylib de forma dinámica, así que necesita `libraylib.dll` y `glfw3.dll`. Si lo lanzas desde la terminal UCRT64 o tienes `ucrt64\bin` en el `Path`, funciona directamente. Para llevarlo a otro PC, copia esas DLL junto al `.exe`.

> [!TIP]
> Añade `-mwindows` al comando de compilación si no quieres que se abra una ventana de consola junto al juego.

---

## 🧩 Estructura del código

```
Arkanoid/
├── main.c          # Todo el juego: inicialización, bucle principal y dibujado
├── docs/
│   └── captura.png # Captura para este README
├── LICENSE
└── README.md
```

Las constantes al principio de `main.c` permiten ajustar fácilmente el juego:

| Constante | Valor | Descripción |
|-----------|:-----:|-------------|
| `ANCHO` × `ALTO` | 800 × 600 | Tamaño de la ventana |
| `PALA_ANCHO` | 100 | Anchura de la pala |
| `PALA_VEL` | 8 | Velocidad de la pala (px/frame) |
| `FILAS` × `COLUMNAS` | 5 × 10 | Tamaño del muro de ladrillos |

---

## 🗺️ Hoja de ruta

- [x] Ventana y bucle de juego
- [x] Pala con movimiento y límites
- [x] Bola con rebotes en paredes y pala
- [x] Muro de ladrillos de colores
- [ ] Romper ladrillos al chocar con la bola
- [ ] Puntuación y vidas
- [ ] Pantalla de victoria / *game over*
- [ ] Ángulo de rebote según la zona de la pala
- [ ] Sonidos y varios niveles

---

## 📜 Licencia

Distribuido bajo la licencia **GNU GPL v3**. Consulta el archivo [LICENSE](LICENSE) para más detalles.

<div align="center">

Hecho con ❤️ y C por **[ivanperezlopez1977](https://github.com/ivanperezlopez1977)**

</div>
