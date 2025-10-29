// Chua_Acoplado_R/src/main.cpp

#include <iostream>
#include <fstream>
#include <cmath>
#include <string>
#include <filesystem>
#include <functional>
#include "vec6.h"
#include "rk4_6d.h"  // RK4 genérico para 6 variables

// =============================
// Parámetros de un oscilador de Chua
// =============================
struct ChuaParams {
    double C1, C2, L, R;
    double m0, m1, Bp;
};

// No linealidad g(v1)
double g(double v, double m0, double m1, double Bp) {
    return m1 * v + 0.5 * (m0 - m1) * (std::fabs(v + Bp) - std::fabs(v - Bp));
}

// =============================
// Dos osciladores acoplados
// Estado: (v1a, v2a, iLa, v1b, v2b, iLb)
// =============================
struct CoupledChua {
    ChuaParams p;
    double Rc; // resistencia de acoplamiento

    Vec6 deriv(double t, const Vec6& y) const {
        (void)t;
        double v1a = y.x1, v2a = y.x2, iLa = y.x3;
        double v1b = y.x4, v2b = y.x5, iLb = y.x6;

        // Oscilador A
        double dv1a = ((v2a - v1a) / p.R - g(v1a, p.m0, p.m1, p.Bp)) / p.C1;
        double dv2a = ((v1a - v2a) / p.R + iLa) / p.C2 + (v2b - v2a) / (Rc * p.C2);
        double diLa = (-v2a) / p.L;

        // Oscilador B
        double dv1b = ((v2b - v1b) / p.R - g(v1b, p.m0, p.m1, p.Bp)) / p.C1;
        double dv2b = ((v1b - v2b) / p.R + iLb) / p.C2 + (v2a - v2b) / (Rc * p.C2);
        double diLb = (-v2b) / p.L;

        return Vec6{dv1a, dv2a, diLa, dv1b, dv2b, diLb};
    }
};

// =============================
// MAIN
// =============================
int main() {
    // =============================
    // Solicitud de parámetros por consola
    // =============================
    double Rc, dt, t0, tf;

    std::cout << "Ingrese el valor de la resistencia de acople R (Ohms): ";
    std::cin >> Rc;

    std::cout << "Ingrese el paso temporal dt (s): ";
    std::cin >> dt;

    std::cout << "Ingrese el tiempo inicial t0 (s): ";
    std::cin >> t0;

    std::cout << "Ingrese el tiempo final tf (s): ";
    std::cin >> tf;

    // =============================
    // Parámetros típicos del oscilador de Chua
    // =============================
    ChuaParams params{10e-9, 100e-9, 18e-3, 1600.0, -0.8e-3, -0.5e-3, 1.0};

    // Crear el sistema con el Rc ingresado
    CoupledChua system{params, Rc};

    // =============================
    // Condiciones iniciales
    // =============================
    Vec6 y{0.1, 0.0, 0.0,  // Oscilador A
           0.2, 0.1, 0.0}; // Oscilador B

    // =============================
    // Preparar archivos de salida
    // =============================
    std::filesystem::create_directories("results");

    std::ofstream oscA("results/chua_A.dat");
    std::ofstream oscB("results/chua_B.dat");
    std::ofstream sync1("results/chua_sync1.dat");
    std::ofstream sync2("results/chua_sync2.dat");

    oscA << "# t v1a v2a iLa\n";
    oscB << "# t v1b v2b iLb\n";
    sync1 << "# v2a v2b\n";
    sync2 << "# v1a v1b\n";

    // =============================
    // Bucle de integración
    // =============================
    int steps = static_cast<int>((tf - t0) / dt);
    for (int i = 0; i < steps; i++) {
        double t = t0 + i * dt;

        if (i % 50 == 0) {
            oscA << t << " " << y.x1 << " " << y.x2 << " " << y.x3 << "\n";
            oscB << t << " " << y.x4 << " " << y.x5 << " " << y.x6 << "\n";
            sync1 << y.x2 << " " << y.x5 << "\n"; // comparar v2a vs v2b
            sync2 << y.x1 << " " << y.x4 << "\n"; // comparar v1a vs v1b
        }

        y = RK4_6D::step([&](double tt, const Vec6& Y) { return system.deriv(tt, Y); },
                         t, y, dt);
    }

    // =============================
    // Mensaje final
    // =============================
    std::cout << "\nSimulación de dos osciladores acoplados finalizada.\n";
    std::cout << "Resistencia de acoplamiento usada: " << Rc << " Ohms\n";
    std::cout << "Datos guardados en la carpeta 'results'.\n";

    return 0;
}
