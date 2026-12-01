#include "vecteur.hxx"
#include <cmath>

Vecteur::Vecteur() : x(0.0), y(0.0), z(0.0) {}

Vecteur::Vecteur(double x, double y, double z) : x(x), y(y), z(z) {}

double Vecteur::getX() const {
    return x;
}

double Vecteur::getY() const {
    return y;
}

double Vecteur::getZ() const {
    return z;
}

void Vecteur::setX(double valeur) {
    x = valeur;
}

void Vecteur::setY(double valeur) {
    y = valeur;
}

void Vecteur::setZ(double valeur) {
    z = valeur;
}

double& Vecteur::operator[](int i) {
    if (i == 0) {
        return x;
    } else if (i == 1) {
        return y;
    } else {
        return z;
    }
}

double Vecteur::operator[](int i) const {
    if (i == 0) {
        return x;
    } else if (i == 1) {
        return y;
    } else {
        return z;
    }
}

double Vecteur::norme() const {
    return std::sqrt(x * x + y * y + z * z);
}

double Vecteur::produitScalaire(const Vecteur& autre) const {
    return x * autre.x + y * autre.y + z * autre.z;
}

Vecteur& Vecteur::operator+=(const Vecteur& autre) {
    x += autre.x;
    y += autre.y;
    z += autre.z;
    return *this;
}

Vecteur& Vecteur::operator-=(const Vecteur& autre) {
    x -= autre.x;
    y -= autre.y;
    z -= autre.z;
    return *this;
}

Vecteur& Vecteur::operator*=(double s) {
    x *= s;
    y *= s;
    z *= s;
    return *this;
}

Vecteur& Vecteur::operator/=(double s) {
    x /= s;
    y /= s;
    z /= s;
    return *this;
}

// Les operateurs simples utilisent les operateurs composes (cf. cours 03)
Vecteur Vecteur::operator+(const Vecteur& autre) const {
    Vecteur resultat = *this;
    resultat += autre;
    return resultat;
}

Vecteur Vecteur::operator-(const Vecteur& autre) const {
    Vecteur resultat = *this;
    resultat -= autre;
    return resultat;
}

Vecteur Vecteur::operator-() const {
    return Vecteur{-x, -y, -z};
}

Vecteur Vecteur::operator*(double s) const {
    Vecteur resultat = *this;
    resultat *= s;
    return resultat;
}

Vecteur Vecteur::operator/(double s) const {
    Vecteur resultat = *this;
    resultat /= s;
    return resultat;
}

bool Vecteur::operator==(const Vecteur& autre) const {
    return x == autre.x && y == autre.y && z == autre.z;
}

bool Vecteur::operator!=(const Vecteur& autre) const {
    return !(*this == autre);
}

Vecteur operator*(double s, const Vecteur& v) {
    return v * s;
}

std::ostream& operator<<(std::ostream& os, const Vecteur& v) {
    os << "(" << v.getX() << ", " << v.getY() << ", " << v.getZ() << ")";
    return os;
}
