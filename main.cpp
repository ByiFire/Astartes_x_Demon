#include "Header.h"
#include "Grille.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    srand(static_cast<unsigned>(time(nullptr)));

    Grille g;
    Astartes astartes;
    Demon demon;

    int pvA = astartes.getPV();
    int pvD = demon.getPV();

    g.updatePositions(astartes, demon);
    g.print();

    cout << "Debut du combat Astartes vs Demon" << endl;

    while (pvA > 0 && pvD > 0) {
        // --- Choix du joueur ---
        cout << "\nChoisis ton personnage :" << endl;
        cout << "1. Astartes" << endl;
        cout << "2. Demon" << endl;
        cout << "> ";
        int choixPerso;
        cin >> choixPerso;

        Personnage* joueur = (choixPerso == 1) ? (Personnage*)&astartes : (Personnage*)&demon;
        Personnage* ennemi = (choixPerso == 1) ? (Personnage*)&demon : (Personnage*)&astartes;
        int& pvJoueur = (choixPerso == 1) ? pvA : pvD;
        int& pvAdverse = (choixPerso == 1) ? pvD : pvA;

        // --- Action du joueur ---
        cout << "\nQue veux-tu faire ?" << endl;
        cout << "1. Se deplacer" << endl;
        cout << "2. Attaquer" << endl;
        cout << "> ";
        int choixAction;
        cin >> choixAction;

        if (choixAction == 1) {
            cout << "Choisis une direction (z=haut, s=bas, q=gauche, d=droite) : ";
            char dir;
            cin >> dir;
            joueur->move(dir);
        }
        else if (choixAction == 2) {
            if (!joueur->estAdjoint(*ennemi)) {
                cout << "L'ennemi est trop loin pour attaquer !" << endl;
            }
            else {
                cout << (choixPerso == 1 ? "Astartes" : "Demon") << " attaque !" << endl;
                int touchesAtk = (choixPerso == 1)
                    ? ((Astartes*)joueur)->lancerATQ(joueur->getATQ())
                    : ((Demon*)joueur)->lancerATQ(joueur->getATQ());
                cout << (choixPerso == 1 ? "Demon" : "Astartes") << " se defend !" << endl;
                int touchesDef = (choixPerso == 1)
                    ? ((Demon*)ennemi)->lancerDEF(ennemi->getDEF())
                    : ((Astartes*)ennemi)->lancerDEF(ennemi->getDEF());
                int touchesFinales = max(0, touchesAtk - touchesDef);
                int dmg = touchesFinales * joueur->getDMG();
                pvAdverse -= dmg;
                if (pvAdverse < 0) pvAdverse = 0;
                cout << "Degats infliges : " << dmg << " | PV ennemi restant : " << pvAdverse << endl;
            }
        }

        // Mise à jour grille après action joueur
        g.updatePositions(astartes, demon);
        g.print();

        if (pvA <= 0 || pvD <= 0) break;

        // --- Tour automatique de l'adversaire ---
        cout << "\nTour automatique de l'adversaire..." << endl;
        int actionIA = rand() % 2;

        if (actionIA == 0) {
            char directions[] = { 'z','s','q','d' };
            char dirIA = directions[rand() % 4];
            ennemi->move(dirIA);
            cout << "L'ennemi se deplace." << endl;
        }
        else {
            if (ennemi->estAdjoint(*joueur)) {
                cout << "L'ennemi attaque !" << endl;
                int touchesAtk = (ennemi == (Personnage*)&demon)
                    ? demon.lancerATQ(demon.getATQ())
                    : astartes.lancerATQ(astartes.getATQ());
                int touchesDef = (ennemi == (Personnage*)&demon)
                    ? astartes.lancerDEF(astartes.getDEF())
                    : demon.lancerDEF(demon.getDEF());
                int touchesFinales = max(0, touchesAtk - touchesDef);
                int dmg = touchesFinales * ennemi->getDMG();
                pvJoueur -= dmg;
                if (pvJoueur < 0) pvJoueur = 0;
                cout << "Degats subis : " << dmg << " | PV restant : " << pvJoueur << endl;
            }
            else {
                cout << "L'ennemi est trop loin pour attaquer." << endl;
            }
        }

        g.updatePositions(astartes, demon);
        g.print();
    }

    cout << "\nCombat termine !" << endl;
    if (pvA <= 0 && pvD <= 0)
        cout << "Egalite, les deux combattants sont tombes !" << endl;
    else if (pvA <= 0)
        cout << "Victoire du Demon !" << endl;
    else
        cout << "Victoire de l'Astartes !" << endl;

    return 0;
}
