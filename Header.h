#pragma once
#include "Dice.h"
#include "Personnage.h"
#include <iostream>

using namespace std;

// =========================
// Classe Astartes
// =========================
class Astartes : public Personnage {
    Dice d1, d2, d3, d4;
public:
    Astartes(int atq, int def, int dmg, int pv, int x, int y)
        : Personnage(atq, def, dmg, pv, x, y) {
    }

    Astartes() : Personnage(4, 3, 3, 15, 0, 0) {}

    int lancerATQ(int val) {
        int touche = 0;
        cout << "Des Astartes (4) : ";
        d1.lancer(); cout << d1.getVal() << " "; touche += garder(&d1, val);
        d2.lancer(); cout << d2.getVal() << " "; touche += garder(&d2, val);
        d3.lancer(); cout << d3.getVal() << " "; touche += garder(&d3, val);
        d4.lancer(); cout << d4.getVal() << " "; touche += garder(&d4, val);
        cout << " -> " << touche << " touches !" << endl;
        return touche;
    }

    int lancerDEF(int val) {
        int touche = 0;
        cout << "Des Astartes (3) : ";
        d1.lancer(); cout << d1.getVal() << " "; touche += garder(&d1, val);
        d2.lancer(); cout << d2.getVal() << " "; touche += garder(&d2, val);
        d3.lancer(); cout << d3.getVal() << " "; touche += garder(&d3, val);
        cout << " -> " << touche << " parades !" << endl;
        return touche;
    }

    int garder(Dice* d, int val) {
        return (d->getVal() >= val) ? 1 : 0;
    }
};

// =========================
// Classe Demon
// =========================
class Demon : public Personnage {
    Dice d1, d2, d3, d4;
public:
    Demon(int atq, int def, int dmg, int pv, int x, int y)
        : Personnage(atq, def, dmg, pv, x, y) {
    }

    Demon() : Personnage(3, 2, 5, 12, 7, 7) {}

    int lancerATQ(int val) {
        int touche = 0;
        cout << "Des Démon (3) : ";
        d1.lancer(); cout << d1.getVal() << " "; touche += garder(&d1, val);
        d2.lancer(); cout << d2.getVal() << " "; touche += garder(&d2, val);
        d3.lancer(); cout << d3.getVal() << " "; touche += garder(&d3, val);
        cout << " -> " << touche << " touches !" << endl;
        return touche;
    }

    int lancerDEF(int val) {
        int touche = 0;
        cout << "Des Démon (4) : ";
        d1.lancer(); cout << d1.getVal() << " "; touche += garder(&d1, val);
        d2.lancer(); cout << d2.getVal() << " "; touche += garder(&d2, val);
        d3.lancer(); cout << d3.getVal() << " "; touche += garder(&d3, val);
        d4.lancer(); cout << d4.getVal() << " "; touche += garder(&d4, val);
        cout << " -> " << touche << " parades !" << endl;
        return touche;
    }

    int garder(Dice* d, int val) {
        return (d->getVal() >= val) ? 1 : 0;
    }
};
