#pragma once
#include <iostream>
#include "Personnage.h"
using namespace std;

const int longueur = 8;
const int largeur = 8;

class Grille {
private:
    char cases[longueur][largeur];

public:
    Grille() {
        for (int i = 0; i < longueur; i++) {
            for (int j = 0; j < largeur; j++) {
                cases[i][j] = '.';
            }
        }
    }

    void placerPersonnage(const Personnage& p, char symbole) {
        cases[p.getY()][p.getX()] = symbole;  // <- Correction Y/X
    }

    void updatePositions(const Personnage& p1, const Personnage& p2) {
        // Réinitialiser la grille
        for (int i = 0; i < longueur; i++) {
            for (int j = 0; j < largeur; j++) {
                cases[i][j] = '.';
            }
        }
        cases[p1.getY()][p1.getX()] = 'A';
        cases[p2.getY()][p2.getX()] = 'D';
    }

    void print() const {
        cout << "\n  ";
        for (int col = 0; col < largeur; ++col) cout << col << " ";
        cout << "\n";

        for (int ligne = 0; ligne < longueur; ++ligne) {
            cout << ligne << " ";
            for (int col = 0; col < largeur; ++col) {
                cout << cases[ligne][col] << " ";
            }
            cout << endl;
        }
    }
};
