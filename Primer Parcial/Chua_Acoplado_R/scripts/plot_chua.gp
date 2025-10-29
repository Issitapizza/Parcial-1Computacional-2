# ============================================================
# chua_coupled_plots.gp
# Graficar resultados de dos osciladores de Chua acoplados
# ============================================================

results_dir = "results"
graph_dir   = "graph"

# Crear carpeta "graph" si no existe
system("mkdir -p ".graph_dir)

#########################################
# 1) Oscilación temporal v1a(t) y v1b(t)
#########################################
set terminal pngcairo size 1200,800 enhanced font "Arial,14"
set output graph_dir."/oscillation.png"

set title "Osciladores de Chua acoplados - Oscilación temporal"
set xlabel "t (s)"
set ylabel "v1 (V)"
set grid
plot results_dir."/chua_A.dat" using 1:2 with lines lw 1.5 lc rgb "blue" title "Oscilador A (v1a)", \
     results_dir."/chua_B.dat" using 1:2 with lines lw 1.5 lc rgb "red"  title "Oscilador B (v1b)"

unset output


#########################################
# 2) Atractor 3D de ambos osciladores
#########################################
set terminal pngcairo size 1200,1000 enhanced font "Arial,14"
set output graph_dir."/Atractor_3D.png"

set title "Atractor de Chua - Osciladores acoplados"
set xlabel "v1"
set ylabel "v2"
set zlabel "iL"
set grid
set view 60,30
splot results_dir."/chua_A.dat" using 2:3:4 with lines lw 0.8 lc rgb "blue" title "Oscilador A", \
      results_dir."/chua_B.dat" using 2:3:4 with lines lw 0.8 lc rgb "red" title "Oscilador B"

unset output


#########################################
# 3) Atractor en 2D (plano v1-v2)
#########################################
set terminal pngcairo size 1200,900 enhanced font "Arial,14"
set output graph_dir."/Atractor.png"

set title "Osciladores de Chua acoplados con Resistencias - Proyección 2D (v1 vs v2)"
set xlabel "v1 (V)"
set ylabel "v2 (V)"
set grid
plot results_dir."/chua_A.dat" using 3:2 with lines lw 1 lc rgb "blue" title "Oscilador A", \
     results_dir."/chua_B.dat" using 3:2 with lines lw 1 lc rgb "red"  title "Oscilador B"

unset output
set terminal wxt


#########################################
# 4) V2A vs V2B
#########################################
set terminal pngcairo size 1200,900 enhanced font "Arial,14"
set output graph_dir."/V2A_vs_V2B.png"

set title "Osciladores de Chua acoplados - V2A vs V2B"
set xlabel "V2A (V)"
set ylabel "V2B (V)"
set grid
plot results_dir."/chua_sync1.dat" using 1:2 with lines lw 1 lc rgb "blue" title "V2A vs V2B"

unset output
set terminal wxt


#########################################
# 5) V1A vs V1B
#########################################
set terminal pngcairo size 1200,900 enhanced font "Arial,14"
set output graph_dir."/V1A_vs_V1B.png"

set title "Osciladores de Chua acoplados - V1A vs V1B"
set xlabel "V1A (V)"
set ylabel "V1B (V)"
set grid
plot results_dir."/chua_sync2.dat" using 1:2 with lines lw 1 lc rgb "blue" title "V1A vs V1B"

unset output
set terminal wxt


# ============================================================
# 6) Animación de los osciladores de Chua acoplados (adaptada)
# ============================================================

reset
set grid
set border lw 1.5
set key top right
set xlabel "v1 (V)"
set ylabel "v2 (V)"
set title "Evolución temporal del acople - Osciladores de Chua"
set datafile commentschars "#"

# --- Archivos ---
A = "results/chua_A.dat"
B = "results/chua_B.dat"

# --- Obtener mínimos y máximos de v1 (columna 2) ---
stats A using 2 nooutput
x_min = STATS_min
x_max = STATS_max

# --- Obtener mínimos y máximos de v2 (columna 3) ---
stats A using 3 nooutput
y_min = STATS_min
y_max = STATS_max

# --- Número total de registros ---
stats A using 1 nooutput
n = STATS_records
print "Número de registros detectados:", n

# --- Definir rangos ---
set xrange [y_min:y_max]
set yrange [x_min:x_max]
set size ratio 1

# --- Terminal GIF animado ---
set terminal gif animate delay 5 size 1000,800
set output "graph/Atractor_animado.gif"

# --- Animación optimizada (método del billar) ---
skip = 1        # Ajusta según el tamaño de tu .dat (1 = detalle, 10 = rápido)
do for [i=1:n:skip] {
    plot A every ::0::i using 3:2 with linespoints lt rgb "blue" pt 7 ps 0.5 lw 1 title "Oscilador A", \
         B every ::0::i using 3:2 with linespoints lt rgb "red"  pt 7 ps 0.5 lw 1 title "Oscilador B"
}

unset output
set terminal wxt

