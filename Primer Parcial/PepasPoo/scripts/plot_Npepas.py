#!/usr/bin/env python3
# ============================================================
# trayectorias_plot.py — Versión Python del script Gnuplot
# Genera trayectorias_xy_py.png y animacion_xy_py.gif
# ============================================================

import numpy as np
import matplotlib.pyplot as plt
import matplotlib.animation as animation
import os

# ==============================
# Configuración inicial
# ==============================
DAT = "results/trayectorias.dat"
OUTDIR = "graph"
WIDTH, HEIGHT = 800, 600

# Crear carpeta de salida
os.makedirs(OUTDIR, exist_ok=True)

# ==============================
# Cargar datos
# ==============================
try:
    data = np.loadtxt(DAT, comments="#")
except Exception as e:
    print(f"❌ Error al leer {DAT}: {e}")
    exit(1)

n_registros, n_columnas = data.shape
N = (n_columnas - 2) // 2

print(f"Archivo: {DAT} | Partículas: N={N} | Registros={n_registros}")

# ==============================
# Determinar rangos automáticos
# ==============================
x_min, x_max = np.inf, -np.inf
y_min, y_max = np.inf, -np.inf

for k in range(N):
    xk = data[:, 2 + 2*k]
    yk = data[:, 3 + 2*k]
    x_min, x_max = min(x_min, xk.min()), max(x_max, xk.max())
    y_min, y_max = min(y_min, yk.min()), max(y_max, yk.max())

# ==============================
# Figura estática — trayectorias completas
# ==============================
plt.figure(figsize=(WIDTH/100, HEIGHT/100))
for k in range(N):
    plt.plot(data[:, 2 + 2*k], data[:, 3 + 2*k],
             linewidth=1, markersize=1, marker='.', alpha=0.8)

plt.title(f"Trayectorias finales — N={N}")
plt.xlabel("x")
plt.ylabel("y")
plt.axis("equal")
plt.xlim(x_min, x_max)
plt.ylim(y_min, y_max)
plt.grid(True)
plt.tight_layout()

png_path = os.path.join(OUTDIR, "trayectorias_xy_py.png")
plt.savefig(png_path, dpi=150)
plt.close()
print(f"✅ Imagen guardada en: {png_path}")

# ==============================
# Animación GIF
# ==============================
fig, ax = plt.subplots(figsize=(WIDTH/100, HEIGHT/100))
ax.set_xlim(x_min, x_max)
ax.set_ylim(y_min, y_max)
ax.set_xlabel("x")
ax.set_ylabel("y")
ax.set_title(f"Animación de trayectorias — N={N}")
ax.set_aspect("equal")
ax.grid(True)

# Inicializar líneas
lines = [ax.plot([], [], lw=1, marker='.', ms=2, alpha=0.8)[0] for _ in range(N)]

def init():
    for line in lines:
        line.set_data([], [])
    return lines

def update(frame):
    for k, line in enumerate(lines):
        x = data[:frame, 2 + 2*k]
        y = data[:frame, 3 + 2*k]
        line.set_data(x, y)
    return lines

ani = animation.FuncAnimation(fig, update, frames=n_registros,
                              init_func=init, blit=True, interval=5)

gif_path = os.path.join(OUTDIR, "animacion_xy_py.gif")
ani.save(gif_path, writer='pillow', fps=20)
plt.close()

print(f"✅ Animación guardada en: {gif_path}")
print("\n✅ Proceso completado correctamente.")

