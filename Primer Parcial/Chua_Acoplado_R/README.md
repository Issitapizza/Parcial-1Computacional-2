# ⚡ Proyecto de Simulación — Oscilador de Chua

Este proyecto simula el comportamiento de uno o varios **osciladores de Chua** acoplados, generando trayectorias, atractores caóticos y mapas de Poincaré mediante **C++**, **Gnuplot** y **Python**.

---

## 📁 Estructura del Proyecto

```
.
├── include/               # Archivos de cabecera (*.h)
├── src/                   # Código fuente en C++ (*.cpp)
├── scripts/               # Scripts de visualización y análisis
│   ├── plot_chua.gp       # Script Gnuplot para trayectorias
│   ├── plot_chua.py       # Gráfica adicional en Python
│   └── poincare.py        # Mapa de Poincaré
├── results/               # Resultados numéricos generados (auto)
├── graph/                 # Gráficas y animaciones generadas (auto)
├── documents/             # Documentación técnica (Doxygen + LaTeX)
├── Makefile               # Compilación y automatización
└── README.md              # Este archivo
```

---

## ⚙️ Compilación

Compila todo el código fuente en `src/` y crea el ejecutable en `bin/`:

```bash
make
```

o bien, explícitamente:

```bash
make all
```

El binario resultante se guarda como:

```
bin/exe
```

---

## ▶️ Ejecución de la Simulación

Ejecuta la simulación y guarda los resultados en la carpeta `results/`:

```bash
make run
```

Esto crea automáticamente las carpetas necesarias (`bin/` y `results/`).

---

## 📊 Visualización de Resultados

Genera las gráficas y animaciones con:

```bash
make view
```

Esto ejecutará:
- `gnuplot scripts/plot_chua.gp` → genera trayectorias y animaciones (`graph/`).
- `python3 scripts/poincare.py` → crea el mapa de Poincaré.
- (Opcional) `python3 scripts/plot_chua.py` → visualización alternativa del atractor.

Las imágenes y GIFs se guardan automáticamente con sufijos `_gp.png` / `_gp.gif` y `_py.png` / `_py.gif` dentro de `graph/`.

---

## 🧹 Limpieza de Archivos

Elimina todos los binarios, resultados y gráficas:

```bash
make clean
```

Esto borra:
```
bin/ results/ graph/ documents/doc_output/
```

---

## 📚 Documentación Técnica

Genera documentación Doxygen y PDF con:

```bash
make docs
```

Esto:
1. Ejecuta `doxygen documents/Doxyfile`.
2. Compila el PDF con LaTeX.
3. Abre el archivo generado (`refman.pdf`).

Salida final:
```
documents/doc_output/latex/refman.pdf
```

---

## 🧠 Requisitos del Sistema

- **Compilador:** `g++ (>= 9.0)`
- **Herramientas:** `make`, `gnuplot`, `python3`, `doxygen`, `latex`
- **Librerías opcionales:** `matplotlib`, `numpy` (para los scripts en Python)

---

## 🧾 Licencia

Este proyecto se distribuye bajo la licencia MIT.
Puedes modificar y usar libremente el código con atribución adecuada.

---

© 2025 — Proyecto de Simulación del Oscilador de Chua
Autores: **Samuel E. Paredes B. e Issabela D. Ortiz I.**
