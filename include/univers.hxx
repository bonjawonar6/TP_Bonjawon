#ifndef UNIVERS_HXX
#define UNIVERS_HXX

#include <iostream>
#include <vector>
#include "particule.hxx"

/**
 * @brief Un univers contient une collection de particules soumises à
 *        l'interaction gravitationnelle, et les fait évoluer avec
 *        l'algorithme de Störmer-Verlet.
 */
class Univers {
    private:
        /** @brief Dimension de l'univers (1, 2 ou 3) */
        int dimension;

        /** @brief Les particules de l'univers */
        std::vector<Particule> particules;

    public:
        /**
         * @brief Crée un univers vide
         * @param dimension La dimension de l'univers (1, 2 ou 3)
         */
        explicit Univers(int dimension);

        /** @brief Renvoie la dimension de l'univers */
        int getDimension() const;

        /** @brief Renvoie le nombre de particules de l'univers */
        int getNombreParticules() const;

        /** @brief Renvoie la collection de particules (lecture seule) */
        const std::vector<Particule>& getParticules() const;

        /**
         * @brief Ajoute une particule à l'univers
         * @param p La particule à ajouter
         */
        void ajouterParticule(const Particule& p);

        /**
         * @brief Ajoute n particules avec une masse, une position et une vitesse
         *        aléatoires (masse dans ]0;1], position dans [0;1]^3,
         *        vitesse dans [-1;1]^3).
         * @param n Le nombre de particules à ajouter
         */
        void ajouterParticulesAleatoires(int n);

        /**
         * @brief Ajoute nParCote^3 particules réparties uniformément sur une
         *        grille régulière du cube unitaire [0;1]^3. Toutes les
         *        particules ont la même masse (1/N) et la même vitesse (nulle).
         * @param nParCote Le nombre de particules sur chaque arête du cube
         */
        void remplirCube(int nParCote);

        /**
         * @brief Calcule la force gravitationnelle totale sur chaque particule.
         *        Version optimisée : chaque paire (i, j) n'est calculée qu'une
         *        fois, car F_ji = -F_ij (3e loi de Newton).
         */
        void calculerForces();

        /**
         * @brief Calcule les forces avec la double boucle complète
         *        (chaque paire est calculée deux fois). Gardée pour comparer
         *        les temps de calcul avec calculerForces.
         */
        void calculerForcesSimple();

        /**
         * @brief Fait avancer l'univers d'un pas de temps (Störmer-Verlet) :
         *        mise à jour des positions, calcul des forces, mise à jour des vitesses.
         *        Les forces doivent déjà avoir été calculées.
         * @param dt Le pas de temps
         */
        void avancer(double dt);

        /**
         * @brief Fait évoluer l'univers de t = 0 jusqu'à tEnd et écrit l'état
         *        de l'univers à chaque pas de temps.
         * @param dt Le pas de temps
         * @param tEnd Le temps final
         * @param sortie Le flux où écrire l'état (fichier ou std::cout)
         */
        void evoluer(double dt, double tEnd, std::ostream& sortie);

        /**
         * @brief Calcule l'énergie totale (cinétique + potentielle)
         * @return L'énergie totale de l'univers
         */
        double energieTotale() const;

        /**
         * @brief Écrit les positions de toutes les particules sur une ligne
         *        (seulement les coordonnées utiles selon la dimension).
         * @param sortie Le flux où écrire
         */
        void afficher(std::ostream& sortie) const;
};

#endif
