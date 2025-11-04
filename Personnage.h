#pragma once
#include <iostream>
#include <cmath>
using namespace std;

class Personnage {
protected:
    int ATQ;
    int DEF;
    int DMG;
    int PV;
    int x;
    int y;

public:
    Personnage(int a, int d, int g, int pv, int posX, int posY)
        : ATQ(a), DEF(d), DMG(g), PV(pv), x(posX), y(posY) {
    }

    Personnage() : ATQ(0), DEF(0), DMG(0), PV(0), x(0), y(0) {}

    int getATQ() const { return ATQ; }
    int getDEF() const { return DEF; }
    int getDMG() const { return DMG; }
    int getPV() const { return PV; }

    int getX() const { return x; }
    int getY() const { return y; }

    void setPV(int val) { PV = val; }
    void setPosition(int nx, int ny) { x = nx; y = ny; }

    bool estAdjoint(const Personnage& autre) const {
        int dx = abs(x - autre.x);
        int dy = abs(y - autre.y);
        return (dx + dy == 1);
    }

    bool move(char direction) {
        int newX = x;
        int newY = y;

        switch (direction) {
        case 'z': newY -= 1; break; // haut
        case 's': newY += 1; break; // bas
        case 'q': newX -= 1; break; // gauche
        case 'd': newX += 1; break; // droite
        default:
            cout << "Direction invalide !" << endl;
            return false;
        }

        if (newX < 0) newX = 0;
        if (newX >= 8) newX = 7;
        if (newY < 0) newY = 0;
        if (newY >= 8) newY = 7;

        cout << "Deplacement de (" << x << "," << y << ") vers (" << newX << "," << newY << ")" << endl;

        x = newX;
        y = newY;
        return true;
    }
};
