#include "univers.hxx"
#include <chrono>
#include <iostream>

int main() {
    // Q6 : univers de (2^5)^3 = 32768 particules sur le cube unitaire
    Univers univers{3};
    univers.remplirCube(32);
    std::cout << "Nombre de particules : " << univers.getNombreParticules() << std::endl;
    std::cout << "Premiere particule   : " << univers.getParticules()[0].getPosition() << std::endl;
    std::cout << "Derniere particule   : " << univers.getParticules()[32767].getPosition() << std::endl;

    // Q7 : temps d'insertion pour (2^k)^3 particules, k = 3 ... 7
    std::cout << std::endl << "Insertion :" << std::endl;
    int nParCote = 8;
    for (int k = 3; k <= 7; k++) {
        Univers u{3};
        auto start = std::chrono::steady_clock::now();
        u.remplirCube(nParCote);
        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<double> duree = end - start;
        std::cout << "N = " << u.getNombreParticules() << " : " << duree.count() << " s" << std::endl;
        nParCote = nParCote * 2;
    }

    // Q8 et Q9 : calcul des forces, version simple et version optimisee
    // (le cout est en N^2 : on s'arrete a k = 4, k = 5 prend plusieurs minutes)
    std::cout << std::endl << "Calcul des forces :" << std::endl;
    nParCote = 8;
    for (int k = 3; k <= 4; k++) {
        Univers u{3};
        u.remplirCube(nParCote);

        auto start = std::chrono::steady_clock::now();
        u.calculerForcesSimple();
        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<double> dureeSimple = end - start;

        start = std::chrono::steady_clock::now();
        u.calculerForces();
        end = std::chrono::steady_clock::now();
        std::chrono::duration<double> dureeOptimisee = end - start;

        std::cout << "N = " << u.getNombreParticules() << " : simple " << dureeSimple.count()
                  << " s, optimise " << dureeOptimisee.count() << " s" << std::endl;
        nParCote = nParCote * 2;
    }
    return 0;
}
