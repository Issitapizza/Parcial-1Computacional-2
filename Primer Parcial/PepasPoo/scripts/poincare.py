#!/usr/bin/env python3
# ==========================================
# poincare.py — Diagrama de Poincaré limpio
# ==========================================

import numpy as np
import matplotlib.pyplot as plt
import os

# ==============================
# Parámetros
# ==============================
archivo = "results/trayectorias.dat"
dt = 0.05              # Igual que en tu simulación
carpeta_salida = "graph"

# ==============================
# Crear carpeta si no existe
# ==============================
os.makedirs(carpeta_salida, exist_ok=True)

# ==============================
# Cargar datos
# ==============================
try:
    data = np.loadtxt(archivo, comments="#")
except Exception as e:
    print(f"Error al cargar {archivo}: {e}")
    exit(1)

t = data[:, 1]
num_cols = data.shape[1]
num_particulas = (num_cols - 2) // 2
print(f"Generando diagrama de Poincaré con {num_particulas} partículas...")

# ==============================
# Crear figura
# ==============================
plt.figure(figsize=(8,6))

# ==============================
# Calcular y graficar todas las partículas
# ==============================
for k in range(num_particulas):
    col_x = 2 + 2*k
    col_y = col_x + 1

    x = data[:, col_x]
    y = data[:, col_y]

    vx = np.gradient(x, dt)
    vy = np.gradient(y, dt)

    plt.scatter(x, vx, s=2, alpha=0.6)  # Sin etiqueta

# ==============================
# Configuración del gráfico
# ==============================
plt.title("Diagrama de Poincaré - Todas las partículas")
plt.xlabel("x (posición)")
plt.ylabel("vx (velocidad)")
plt.grid(True)
plt.tight_layout()

# ==============================
# Guardar figura
# ==============================
salida = os.path.join(carpeta_salida, "poincare.png")
plt.savefig(salida, dpi=300)
plt.close()

print(f"\n✅ Gráfico combinado guardado en: {salida}")


