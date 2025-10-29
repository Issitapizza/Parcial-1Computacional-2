#!/usr/bin/env python3
# ============================================================
# poincare_chua.py — Diagrama de Poincaré de dos osciladores
# Genera un único gráfico con v1 vs dv1/dt de ambos sistemas.
# ============================================================

import numpy as np
import matplotlib.pyplot as plt
import os

# ==============================
# Archivos de entrada y salida
# ==============================
archivo_A = "results/chua_A.dat"
archivo_B = "results/chua_B.dat"
carpeta_salida = "graph"

# Crear carpeta de salida si no existe
os.makedirs(carpeta_salida, exist_ok=True)

# ==============================
# Cargar datos
# ==============================
try:
    data_A = np.loadtxt(archivo_A, comments="#")
    data_B = np.loadtxt(archivo_B, comments="#")
except Exception as e:
    print(f"❌ Error al cargar archivos: {e}")
    exit(1)

# ==============================
# Extraer columnas
# ==============================
tA, v1a, v2a, iLa = data_A.T
tB, v1b, v2b, iLb = data_B.T

# ==============================
# Calcular velocidades (derivadas)
# ==============================
dt = np.mean(np.diff(tA))
dv1a = np.gradient(v1a, dt)
dv1b = np.gradient(v1b, dt)

# ==============================
# Crear figura combinada
# ==============================
plt.figure(figsize=(8, 6))
plt.scatter(v1a, dv1a, s=2, alpha=0.6, label="Oscilador A")
plt.scatter(v1b, dv1b, s=2, alpha=0.6, label="Oscilador B")

plt.title("Diagrama de Poincaré — Osciladores de Chua acoplados")
plt.xlabel("$v_1$ (V)")
plt.ylabel("$dv_1/dt$ (V/s)")
plt.grid(True)
plt.legend(markerscale=3, fontsize=8)
plt.tight_layout()

# ==============================
# Guardar figura en /graph/
# ==============================
salida = os.path.join(carpeta_salida, "poincare_chua.png")
plt.savefig(salida, dpi=300)
plt.close()

print(f"✅ Diagrama de Poincaré guardado en: {salida}")

