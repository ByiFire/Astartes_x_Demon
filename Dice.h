// TEST
#pragma once

#include<random>
#include<ctime>

using namespace std;

class Dice {
private:
    int valeur = 0;

public:
    void lancer() { valeur = rand() % 6 + 1; }
    int getVal() { return valeur; }
};