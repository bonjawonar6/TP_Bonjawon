#ifndef VECTEUR_HXX
#define VECTEUR_HXX

#include <iostream>

/**
 * @brief Classe représentant un vecteur de dimension 3 (x, y, z),
 *        avec les opérations arithmétiques usuelles.
 */
class Vecteur {
    private:
        /** @brief Première composante */
        double x;

        /** @brief Deuxième composante */
        double y;

        /** @brief Troisième composante */
        double z;

    public:
        /**
         * @brief Constructeur par défaut : crée le vecteur nul (0, 0, 0)
         */
        Vecteur();

        /**
         * @brief Constructeur à partir des trois composantes
         * @param x La composante x
         * @param y La composante y
         * @param z La composante z
         */
        Vecteur(double x, double y, double z);

        /** @brief Renvoie la composante x */
        double getX() const;

        /** @brief Renvoie la composante y */
        double getY() const;

        /** @brief Renvoie la composante z */
        double getZ() const;

        /** @brief Modifie la composante x */
        void setX(double valeur);

        /** @brief Modifie la composante y */
        void setY(double valeur);

        /** @brief Modifie la composante z */
        void setZ(double valeur);

        /**
         * @brief Accès à une composante par son indice (permet v[0] = 42;)
         * @param i L'indice (0 pour x, 1 pour y, 2 pour z)
         * @return Une référence vers la composante correspondante
         */
        double& operator[](int i);

        /**
         * @brief Accès en lecture à une composante par son indice
         *        (utilisé pour un vecteur constant)
         * @param i L'indice (0 pour x, 1 pour y, 2 pour z)
         * @return La composante correspondante
         */
        double operator[](int i) const;

        /**
         * @brief Calcule la norme (longueur) du vecteur
         * @return La norme
         */
        double norme() const;

        /**
         * @brief Calcule le produit scalaire avec un autre vecteur
         * @param autre L'autre vecteur
         * @return Le produit scalaire
         */
        double produitScalaire(const Vecteur& autre) const;

        /** @brief Ajoute un vecteur à celui-ci */
        Vecteur& operator+=(const Vecteur& autre);

        /** @brief Soustrait un vecteur à celui-ci */
        Vecteur& operator-=(const Vecteur& autre);

        /** @brief Multiplie ce vecteur par un nombre */
        Vecteur& operator*=(double s);

        /** @brief Divise ce vecteur par un nombre */
        Vecteur& operator/=(double s);

        /** @brief Somme de deux vecteurs */
        Vecteur operator+(const Vecteur& autre) const;

        /** @brief Différence de deux vecteurs */
        Vecteur operator-(const Vecteur& autre) const;

        /** @brief Opposé du vecteur */
        Vecteur operator-() const;

        /** @brief Produit du vecteur par un nombre (v * s) */
        Vecteur operator*(double s) const;

        /** @brief Division du vecteur par un nombre (v / s) */
        Vecteur operator/(double s) const;

        /** @brief Teste si deux vecteurs sont égaux */
        bool operator==(const Vecteur& autre) const;

        /** @brief Teste si deux vecteurs sont différents */
        bool operator!=(const Vecteur& autre) const;
};

/**
 * @brief Produit d'un nombre par un vecteur (s * v)
 * @param s Le nombre
 * @param v Le vecteur
 * @return Le vecteur s * v
 */
Vecteur operator*(double s, const Vecteur& v);

/**
 * @brief Affiche un vecteur sous la forme (x, y, z)
 * @param os Le flux de sortie (par exemple std::cout)
 * @param v Le vecteur à afficher
 * @return Le flux, pour pouvoir enchaîner les <<
 */
std::ostream& operator<<(std::ostream& os, const Vecteur& v);

#endif
