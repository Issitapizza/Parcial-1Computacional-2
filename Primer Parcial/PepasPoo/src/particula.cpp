// particula.cpp

#include "particula.h"
#include <algorithm>

void Cuerpo::Inicie(double x0, double y0, double Vx0, double Vy0, double m0, double R0){
    x=x0; y=y0; Vx=Vx0; Vy=Vy0; m=m0; R=R0;
}

void Cuerpo::Muevase(double dt){
    x += Vx*dt;
    y += Vy*dt;
}

void Cuerpo::ReboteParedes(double W, double H){
    if(x - R < 0){ x = R; Vx = -Vx; }
    if(x + R > W){ x = W - R; Vx = -Vx; }
    if(y - R < 0){ y = R; Vy = -Vy; }
    if(y + R > H){ y = H - R; Vy = -Vy; }
}

void Colision(Cuerpo &p1, Cuerpo &p2){
    double dx = p2.x - p1.x, dy = p2.y - p1.y;
    double dist2 = dx*dx + dy*dy;
    double Rsum  = p1.R + p2.R;

    if(dist2 >= Rsum*Rsum) return; // no hay contacto

    double dist = sqrt(dist2);
    if(dist == 0) {
        dist = 1e-12;
        dx = Rsum; dy = 0;
    }

    double nx = dx/dist, ny = dy/dist;

    double dvx = p1.Vx - p2.Vx;
    double dvy = p1.Vy - p2.Vy;
    double vn  = dvx*nx + dvy*ny;

    if(vn > 0) {
        double overlap = Rsum - dist;
        if(overlap > 0){
            double invM = 1.0/p1.m + 1.0/p2.m;
            double w1 = (1.0/p1.m)/invM, w2 = (1.0/p2.m)/invM;
            p1.x -= w1*overlap*nx; p1.y -= w1*overlap*ny;
            p2.x += w2*overlap*nx; p2.y += w2*overlap*ny;
        }
        return;
    }

    double invM1 = 1.0/p1.m, invM2 = 1.0/p2.m;
    double J = -(1.0 + 1.0) * vn / (invM1 + invM2);

    double Jx = J*nx, Jy = J*ny;
    p1.Vx += Jx*invM1; p1.Vy += Jy*invM1;
    p2.Vx -= Jx*invM2; p2.Vy -= Jy*invM2;

    double overlap = Rsum - dist;
    if(overlap > 0){
        double invM = invM1 + invM2;
        double w1 = invM1/invM, w2 = invM2/invM;
        p1.x -= w1*overlap*nx; p1.y -= w1*overlap*ny;
        p2.x += w2*overlap*nx; p2.y += w2*overlap*ny;
    }
}
