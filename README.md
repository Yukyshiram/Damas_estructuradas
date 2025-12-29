<p align="center">
 <h2 align="center">Damas Estructuradas</h2>
 <h3 align="center">Desarrolladores</h3>
<p align="center">
  Jesús Vallejo
</p>
</p>

<h3>Más información</h3>

- **Maestro**: Juan José López Cisneros
- **Universidad**: Centro Universitario de Ciencias Exactas e Ingenierías (CUCEI)  
- **Materia**: Programación Estructurada
- **Semestre**: 3

---

## 💬 Nota del Proyecto

El profesor siempre ve que podemos dar más, y en esta ocasión me pidió que el proyecto lo hiciera en Qt con interfaz gráfica. Este desafío me permitió no solo aplicar los conceptos de programación estructurada, sino también explorar el desarrollo de interfaces gráficas modernas con Qt6.

---

## 📋 Descripción

Un juego de damas (checkers) implementado en C++ con interfaz gráfica usando Qt6.

## 📋 Descripción

Juego clásico de damas con interfaz gráfica moderna que permite a dos jugadores competir en partidas locales. El juego incluye sistema de puntuación persistente y todas las reglas estándar de las damas españolas/internacionales.

## ✨ Características

- 🎮 Interfaz gráfica intuitiva con Qt6
- 👥 Modo para dos jugadores local
- 🏆 Sistema de puntuación guardado en archivo CSV
- ♕ Coronación automática de piezas al llegar al extremo opuesto
- 🔄 Captura múltiple y movimientos obligatorios
- 📊 Seguimiento de estadísticas de partidas

## 🛠️ Requisitos

- CMake 3.20 o superior
- Compilador compatible con C++20
- Qt6 (Core, Gui, Widgets)
- Sistema operativo: Windows, Linux o macOS

## 📦 Instalación

### Windows

```bash
# Instalar Qt6 (puedes usar vcpkg o descargar desde qt.io)
# Con vcpkg:
vcpkg install qt6-base:x64-windows

# Clonar el repositorio
git clone https://github.com/Yukyshiram/Damas_estructuradas.git
cd Damas_estructuradas

# Configurar y compilar
cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=[ruta_a_vcpkg]/scripts/buildsystems/vcpkg.cmake
cmake --build build --config Release
```

### Linux

```bash
# Instalar Qt6
sudo apt install qt6-base-dev cmake build-essential

# Clonar el repositorio
git clone https://github.com/Yukyshiram/Damas_estructuradas.git
cd Damas_estructuradas

# Configurar y compilar
cmake -B build -S .
cmake --build build
```

## 🚀 Uso

Ejecuta el programa compilado:

```bash
# Windows
.\build\Debug\damas.exe

# Linux/macOS
./build/damas
```

Al iniciar, se te pedirá ingresar los nombres de los dos jugadores (Reina Roja y Reina Blanca).

### Reglas del Juego

1. **Movimientos**: Las fichas se mueven en diagonal hacia adelante
2. **Captura**: Obligatoria cuando está disponible - salta sobre la pieza rival
3. **Coronación**: Al llegar al extremo opuesto, la ficha se convierte en reina
4. **Reinas**: Pueden moverse y capturar en todas las direcciones diagonales
5. **Victoria**: Gana quien capture todas las piezas del rival o lo deje sin movimientos válidos

## 📁 Estructura del Proyecto

```
damas_estructuradas/
├── CMakeLists.txt          # Configuración de CMake
├── CMakePresets.json       # Presets de configuración
├── scores.csv              # Archivo de puntuaciones
├── README.md               # Este archivo
└── src/
    ├── main.cpp            # Punto de entrada
    ├── engine.cpp/hpp      # Lógica del juego
    ├── ui.cpp/hpp          # Interfaz gráfica
    └── scores.cpp/hpp      # Sistema de puntuación
```

## 🧩 Arquitectura

El proyecto sigue un diseño modular:

- **Engine**: Maneja la lógica del tablero, validación de movimientos y reglas
- **UI**: Gestiona la interfaz gráfica con Qt6
- **Scores**: Sistema de persistencia para guardar resultados
- **Main**: Inicializa Qt y coordina los componentes

## 🤝 Contribuciones

Las contribuciones son bienvenidas. Por favor:

1. Fork el proyecto
2. Crea una rama para tu feature (`git checkout -b feature/NuevaCaracteristica`)
3. Commit tus cambios (`git commit -m 'Añadir nueva característica'`)
4. Push a la rama (`git push origin feature/NuevaCaracteristica`)
5. Abre un Pull Request

## 📝 Licencia

Este proyecto es de código abierto y está disponible para uso educativo y personal.

## 👨‍💻 Autor

Desarrollado por [Yukyshiram](https://github.com/Yukyshiram)

## 🐛 Reportar Problemas

Si encuentras algún bug o tienes sugerencias, por favor abre un issue en el repositorio de GitHub.

---

⭐ Si te gusta este proyecto, no olvides darle una estrella en GitHub!