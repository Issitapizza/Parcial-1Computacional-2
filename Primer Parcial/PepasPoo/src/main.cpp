// main.cpp

#include "simulacion.h"
#include <iostream>

int main(){
    Parametros par;
    par.m = 1.0;
    par.R = 0.5;
    par.dt = 0.05;
    par.T = 200.0;
    par.vmin = 1.0;
    par.vmax = 2.0;

    std::cout << "Ancho del billar W: "; std::cin >> par.W;
    std::cout << "Alto  del billar H: "; std::cin >> par.H;
    std::cout << "Numero de particulas N: "; std::cin >> par.N;

    std::cout << "Radio de cada particula R [0.5]: ";
    if(!(std::cin >> par.R)){ std::cin.clear(); std::cin.ignore(1e6,'\n'); par.R=0.5; }
    std::cout << "Paso de tiempo dt [0.05]: ";
    if(!(std::cin >> par.dt)){ std::cin.clear(); std::cin.ignore(1e6,'\n'); par.dt=0.05; }
    std::cout << "Tiempo total T [200]: ";
    if(!(std::cin >> par.T)){ std::cin.clear(); std::cin.ignore(1e6,'\n'); par.T=200.0; }
    std::cout << "Velocidad inicial minima vmin [1.0]: ";
    if(!(std::cin >> par.vmin)){ std::cin.clear(); std::cin.ignore(1e6,'\n'); par.vmin=1.0; }
    std::cout << "Velocidad inicial maxima vmax [2.0]: ";
    if(!(std::cin >> par.vmax)){ std::cin.clear(); std::cin.ignore(1e6,'\n'); par.vmax=2.0; }

    if(par.N <= 0){
        std::cerr << "N debe ser > 0\n";
        return 1;
    }
    if(par.vmax < par.vmin) std::swap(par.vmin, par.vmax);

    // --- POO ---
    Simulacion sim(par);
    sim.InicializarParticulas();
    sim.Ejecutar();

    return 0;
}
