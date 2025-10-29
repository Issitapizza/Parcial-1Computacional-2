// simulacion.cpp

#include "simulacion.h"
#include <random>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <algorithm>
#include <cmath>

Simulacion::Simulacion(const Parametros& par) : par_(par), P_(par.N) {}

void Simulacion::InicializarParticulas(){
    std::random_device rd;
    std::mt19937_64 gen(rd());
    std::uniform_real_distribution<double> unif01(0.0, 1.0);
    auto rand_angle = [&](){ return 2.0*M_PI*unif01(gen); };
    auto rand_speed = [&](){
        return par_.vmin + (par_.vmax - par_.vmin)*unif01(gen);
    };

    int cols = static_cast<int>(ceil(sqrt(static_cast<double>(par_.N))));
    int rows = static_cast<int>(ceil(static_cast<double>(par_.N)/cols));

    double cellW = par_.W / cols;
    double cellH = par_.H / rows;

    double minCell = std::min(cellW, cellH);
    double R = par_.R;
    if(minCell < 2.2*R){
        std::cerr << "Advertencia: celdas muy pequeñas para R=" << R << ". Ajustando...\n";
        R = 0.45*minCell;
    }

    double marginX = std::max(0.0, 0.5*cellW - R);
    double marginY = std::max(0.0, 0.5*cellH - R);

    std::uniform_real_distribution<double> jitterX(-0.6*marginX, 0.6*marginX);
    std::uniform_real_distribution<double> jitterY(-0.6*marginY, 0.6*marginY);

    for(int k=0; k<par_.N; ++k){
        int r = k / cols;
        int c = k % cols;

        double cx = (c + 0.5) * cellW;
        double cy = (r + 0.5) * cellH;

        double x0 = std::min(std::max(cx + jitterX(gen), R), par_.W - R);
        double y0 = std::min(std::max(cy + jitterY(gen), R), par_.H - R);

        double ang = rand_angle();
        double v   = rand_speed();

        P_[k].Inicie(x0, y0, v*std::cos(ang), v*std::sin(ang), par_.m, R);
    }
}

void Simulacion::Ejecutar(){
    std::ofstream fout("results/trayectorias.dat");
    if(!fout){
        std::cerr << "No se pudo abrir results/trayectorias.dat\n";
        return;
    }

    fout << std::fixed << std::setprecision(6);
    fout << "# paso\tt";
    for(int k=1; k<=par_.N; ++k) fout << "\tx" << k << "\ty" << k;
    fout << "\n";

    int paso = 0;
    for(double t=0; t<=par_.T; t+=par_.dt, ++paso){
        for(auto &p : P_) p.Muevase(par_.dt);
        for(auto &p : P_) p.ReboteParedes(par_.W, par_.H);

        for(int i=0; i<par_.N; ++i)
            for(int j=i+1; j<par_.N; ++j)
                Colision(P_[i], P_[j]);

        fout << paso << "\t" << t;
        for(const auto &p : P_) fout << "\t" << p.x << "\t" << p.y;
        fout << "\n";
    }

    fout.close();
    std::cout << "results/trayectorias.dat creado con exito\n";
}


