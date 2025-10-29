// simulacion.h

#ifndef SIMULACION_H
#define SIMULACION_H

#include "particula.h"
#include <vector>

struct Parametros {
    double W, H;
    int N;
    double R, m, dt, T, vmin, vmax;
};

// Clase que encapsula el vector de partículas y los parámetros,
// pero conserva exactamente la misma lógica y formato de salida.
class Simulacion {
public:
    explicit Simulacion(const Parametros& par);

    // Inicializa las partículas (idéntico a la función libre original)
    void InicializarParticulas();

    // Ejecuta la simulación y escribe el archivo de trayectorias
    void Ejecutar();

    // Acceso (por si lo necesitas)
    const std::vector<Cuerpo>& Particulas() const { return P_; }
    const Parametros& Par() const { return par_; }

private:
    Parametros par_;
    std::vector<Cuerpo> P_;
};

#endif
