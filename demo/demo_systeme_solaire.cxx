#include "univers.hxx"
#include <fstream>
#include <iostream>

int main() {
    // Soleil, Terre, Jupiter, Halley (tableau de l'enonce) dans un univers 2D
    Univers systeme{2};
    systeme.ajouterParticule(Particule{0, 0, 1.0,     Vecteur{0.0, 0.0, 0.0},   Vecteur{0.0, 0.0, 0.0}});
    systeme.ajouterParticule(Particule{1, 0, 3.0e-6,  Vecteur{0.0, 1.0, 0.0},   Vecteur{-1.0, 0.0, 0.0}});
    systeme.ajouterParticule(Particule{2, 0, 9.55e-4, Vecteur{0.0, 5.36, 0.0},  Vecteur{-0.425, 0.0, 0.0}});
    systeme.ajouterParticule(Particule{3, 0, 1.0e-14, Vecteur{34.75, 0.0, 0.0}, Vecteur{0.0, 0.0296, 0.0}});

    double dt = 0.015;
    double tEnd = 468.5;

    // Fichier de sortie : une ligne par iteration
    // t  x_soleil y_soleil  x_terre y_terre  x_jupiter y_jupiter  x_halley y_halley
    std::ofstream fichier{"trajectoires.txt"};
    if (!fichier) {
        std::cout << "Erreur : impossible d'ouvrir trajectoires.txt" << std::endl;
        return 1;
    }

    double energieDebut = systeme.energieTotale();
    systeme.evoluer(dt, tEnd, fichier);
    fichier.close();
    double energieFin = systeme.energieTotale();

    std::cout << "Positions ecrites dans trajectoires.txt" << std::endl;
    std::cout << "Energie au debut : " << energieDebut << std::endl;
    std::cout << "Energie a la fin : " << energieFin << std::endl;
    std::cout << "Ecart relatif    : " << (energieFin - energieDebut) / energieDebut << std::endl;
    return 0;
}
