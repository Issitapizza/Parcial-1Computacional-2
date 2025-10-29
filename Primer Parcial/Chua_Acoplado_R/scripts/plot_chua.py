import os
import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
from mpl_toolkits.mplot3d import Axes3D
from matplotlib.animation import FuncAnimation

# ============================================================
# Configuración de directorios
# ============================================================
results_dir = "results"
graph_dir = os.path.join("graph", "Phyton")
os.makedirs(graph_dir, exist_ok=True)  # Crea la carpeta si no existe

# ============================================================
# 1) Oscilación temporal v1a(t) y v1b(t)
# ============================================================
A = pd.read_csv(os.path.join(results_dir, "chua_A.dat"), delim_whitespace=True, comment="#", header=None)
B = pd.read_csv(os.path.join(results_dir, "chua_B.dat"), delim_whitespace=True, comment="#", header=None)

plt.figure(figsize=(12, 8))
plt.plot(A[0], A[1], label="Oscilador A (v1a)", color="blue", linewidth=1.5)
plt.plot(B[0], B[1], label="Oscilador B (v1b)", color="red", linewidth=1.5)
plt.title("Osciladores de Chua acoplados - Oscilación temporal")
plt.xlabel("t (s)")
plt.ylabel("v1 (V)")
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig(os.path.join(graph_dir, "oscillation.png"), dpi=200)
plt.close()


# ============================================================
# 2) Atractor 3D de ambos osciladores
# ============================================================
fig = plt.figure(figsize=(12, 10))
ax = fig.add_subplot(111, projection="3d")
ax.plot(A[1], A[2], A[3], color="blue", linewidth=0.8, label="Oscilador A")
ax.plot(B[1], B[2], B[3], color="red", linewidth=0.8, label="Oscilador B")
ax.set_title("Atractor de Chua - Osciladores acoplados")
ax.set_xlabel("v1")
ax.set_ylabel("v2")
ax.set_zlabel("iL")
ax.legend()
plt.tight_layout()
plt.savefig(os.path.join(graph_dir, "Atractor_3D.png"), dpi=200)
plt.close()


# ============================================================
# 3) Atractor en 2D (v1 vs v2)
# ============================================================
plt.figure(figsize=(12, 9))
plt.plot(A[2], A[1], color="blue", linewidth=1, label="Oscilador A")
plt.plot(B[2], B[1], color="red", linewidth=1, label="Oscilador B")
plt.title("Osciladores de Chua acoplados con Resistencias - Proyección 2D (v1 vs v2)")
plt.xlabel("v1 (V)")
plt.ylabel("v2 (V)")
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig(os.path.join(graph_dir, "Atractor.png"), dpi=200)
plt.close()


# ============================================================
# 4) V2A vs V2B
# ============================================================
sync1 = pd.read_csv(os.path.join(results_dir, "chua_sync1.dat"), delim_whitespace=True, comment="#", header=None)
plt.figure(figsize=(12, 9))
plt.plot(sync1[0], sync1[1], color="blue", linewidth=1)
plt.title("Osciladores de Chua acoplados - V2A vs V2B")
plt.xlabel("V2A (V)")
plt.ylabel("V2B (V)")
plt.grid(True)
plt.tight_layout()
plt.savefig(os.path.join(graph_dir, "V2A_vs_V2B.png"), dpi=200)
plt.close()


# ============================================================
# 5) V1A vs V1B
# ============================================================
sync2 = pd.read_csv(os.path.join(results_dir, "chua_sync2.dat"), delim_whitespace=True, comment="#", header=None)
plt.figure(figsize=(12, 9))
plt.plot(sync2[0], sync2[1], color="blue", linewidth=1)
plt.title("Osciladores de Chua acoplados - V1A vs V1B")
plt.xlabel("V1A (V)")
plt.ylabel("V1B (V)")
plt.grid(True)
plt.tight_layout()
plt.savefig(os.path.join(graph_dir, "V1A_vs_V1B.png"), dpi=200)
plt.close()


# ============================================================
# 6) Animación del acople - Osciladores de Chua
# ============================================================
x_min, x_max = A[1].min(), A[1].max()
y_min, y_max = A[2].min(), A[2].max()

fig, ax = plt.subplots(figsize=(10, 8))
ax.set_xlim(x_min, x_max)
ax.set_ylim(y_min, y_max)
ax.set_xlabel("v1 (V)")
ax.set_ylabel("v2 (V)")
ax.set_title("Evolución temporal del acople - Osciladores de Chua")
ax.grid(True)

lineA, = ax.plot([], [], color="blue", linewidth=1.5, label="Oscilador A")
lineB, = ax.plot([], [], color="red", linewidth=1.5, label="Oscilador B")
ax.legend()

def init():
    lineA.set_data([], [])
    lineB.set_data([], [])
    return lineA, lineB

def update(i):
    lineA.set_data(A[1][:i], A[2][:i])
    lineB.set_data(B[1][:i], B[2][:i])
    return lineA, lineB

ani = FuncAnimation(fig, update, frames=len(A), init_func=init, blit=True, interval=50)
ani.save(os.path.join(graph_dir, "Atractor_animado.gif"), writer="pillow", fps=20)
plt.close()

print("✅ Gráficas generadas exitosamente en:", graph_dir)
