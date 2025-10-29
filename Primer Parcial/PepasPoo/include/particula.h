// particula.h

#ifndef PARTICULA_H
#define PARTICULA_H

#include <cmath>

struct Cuerpo {
    double x, y, Vx, Vy, m, R;

    void Inicie(double x0, double y0, double Vx0, double Vy0, double m0, double R0);
    void Muevase(double dt);
    void ReboteParedes(double W, double H);
};

// Choque elástico entre dos discos (2D) con corrección de solapamiento
void Colision(Cuerpo &p1, Cuerpo &p2);

#endif

