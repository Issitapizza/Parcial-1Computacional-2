# ===================== CONFIGURACIÓN =====================
set datafile separator whitespace
set datafile commentschars "#"

if (!exists("DAT"))    DAT    = "results/trayectorias.dat"
if (!exists("OUTDIR")) OUTDIR = "graph"
if (!exists("WIDTH"))  WIDTH  = 800
if (!exists("HEIGHT")) HEIGHT = 600

if (GPVAL_SYSNAME ne "Windows")  system(sprintf("mkdir -p %s", OUTDIR))

# ===================== DETECTAR N =====================
# Estructura del archivo: paso t x1 y1 x2 y2 ... xN yN
stats DAT using 0 nooutput
N = int( (STATS_columns - 2) / 2 )
stats DAT using 1 nooutput
n = STATS_records

print sprintf("Archivo: %s | Partículas: N=%d | Registros=%d", DAT, N, n)

# ===================== RANGOS AUTOMÁTICOS =====================
x_min = 1e30
x_max = -1e30
y_min = 1e30
y_max = -1e30

do for [k=0:N-1] {
    stats DAT using (column(3+2*k)) nooutput
    x_min = (STATS_min < x_min) ? STATS_min : x_min
    x_max = (STATS_max > x_max) ? STATS_max : x_max

    stats DAT using (column(4+2*k)) nooutput
    y_min = (STATS_min < y_min) ? STATS_min : y_min
    y_max = (STATS_max > y_max) ? STATS_max : y_max
}

# ===================== PNG DE TRAYECTORIAS COMPLETAS =====================
set terminal pngcairo size WIDTH,HEIGHT enhanced font 'Verdana,10'
set output sprintf("%s/trayectorias_gp.png", OUTDIR)

set title sprintf("Trayectorias finales — N=%d", N)
set xlabel "x"
set ylabel "y"
set grid
set size ratio -1
set xrange [x_min:x_max]
set yrange [y_min:y_max]
unset key   # 🔹 Oculta la leyenda

plot for [k=0:N-1] DAT using (column(3+2*k)):(column(4+2*k)) \
     with linespoints pt 7 ps 0.4 lw 1 notitle
unset output

# ===================== GIF ANIMADO =====================
set terminal gif animate delay 5 size WIDTH,HEIGHT
set output sprintf("%s/animacion_gp.gif", OUTDIR)

set title sprintf("Animación de trayectorias — N=%d", N)
set xlabel "x"
set ylabel "y"
set grid
set size ratio -1
set xrange [x_min:x_max]
set yrange [y_min:y_max]
unset key   # 🔹 Oculta la leyenda también en la animación

do for [i=1:n] {
    plot for [k=0:N-1] DAT every ::0::i using (column(3+2*k)):(column(4+2*k)) \
         with linespoints pt 7 ps 0.4 lw 1 notitle
}
unset output
