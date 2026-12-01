#include "particule.hxx"

Particule::Particule(int id,int cat, double m, const Vecteur& p, const Vecteur& v)
: identifiant(id), categorie(cat), masse(m), position(p), vitesse(v), force() {}

int Particule::getIdentifiant() const {
    return identifiant;
}

void Particule::setIdentifiant(int id) {
    identifiant = id;
}

int Particule::getCategorie() const {
    return categorie;
}

void Particule::setCategorie(int c) {
    categorie = c;
}

double Particule::getMasse() const {
    return masse;
}

void Particule::setMasse(double m) {
    masse = m;
}

const Vecteur& Particule::getPosition() const {
    return position;
}

void Particule::setPosition(const Vecteur& p) {
    position = p;
}

const Vecteur& Particule::getVitesse() const {
    return vitesse;
}


void Particule::setVitesse(const Vecteur& v) {
    vitesse = v;
}

const Vecteur& Particule::getForce() const {
    return force;
}

void Particule::setForce(const Vecteur& f) {
    force = f;
}


bool Particule::operator<(const Particule& autre) const {
    return identifiant < autre.identifiant;
}