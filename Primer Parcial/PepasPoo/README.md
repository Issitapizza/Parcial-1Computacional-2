# 🧩 Proyecto de Simulación — Sistema de Partículas

Este proyecto simula el movimiento de un conjunto de partículas y genera trayectorias y animaciones mediante **C++**, **Gnuplot** y **Python**.

---

## 📁 Estructura del Proyecto

```
.
├── include/               # Archivos de cabecera (*.h)
├── src/                   # Código fuente en C++ (*.cpp)
├── scripts/               # Scripts auxiliares para graficar o análisis
│   ├── plot_NPepas.gp     # Script Gnuplot para trayectorias
│   ├── plot_Npepas.py     # Gráfica adicional en Python
│   └── poincare.py        # Mapa de Poincaré (opcional)
├── results/               # Resultados numéricos generados al ejecutar (auto)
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

## ▶️ Ejecución del Programa

Ejecuta la simulación y guarda los resultados en la carpeta `results/`:

```bash
make run
```

Esto crea automáticamente las carpetas necesarias (`bin/` y `results/`).

---

## 📊 Visualización de Resultados

Para generar las gráficas y animaciones:

```bash
make view
```

Esto ejecutará:
- `gnuplot scripts/plot_NPepas.gp` → genera trayectorias y animaciones (`graph/`).
- `python3 scripts/poincare.py` → crea el mapa de Poincaré (si aplica).
- `python3 scripts/plot_Npepas.py` → visualización adicional.

---

## 🧹 Limpieza de Archivos

Elimina todos los binarios y resultados:

```bash
make clean
```

Esto borra las carpetas:
```
bin/ results/ graph/ documents/doc_output/
```

---

## 📚 Documentación Técnica

Genera automáticamente documentación Doxygen y PDF:

```bash
make docs
```

Esto:
1. Ejecuta `doxygen documents/Doxyfile`.
2. Compila el PDF con LaTeX.
3. Abre el archivo generado (`refman.pdf`).

La documentación final se guarda en:
```
documents/doc_output/latex/refman.pdf
```

---

## 🧠 Requisitos del Sistema

- **Compilador:** `g++ (>= 9.0)`
- **Herramientas:** `make`, `gnuplot`, `python3`, `doxygen`, `latex`
- **Librerías opcionales:** `matplotlib`, `numpy` (para scripts Python)

---

## 🧾 Licencia

Este proyecto se distribuye bajo la licencia MIT.
Puedes modificar y usar libremente el código con atribución adecuada.

---

© 2025 — Proyecto de Simulación Física Computacional 2
Autores: **Samuel E. Paredes B. e Issabela D. Ortiz I.**
