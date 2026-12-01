#include "univers.hxx"
#include <random>

Univers::Univers(int dimension) : dimension(dimension), particules() {}

int Univers::getDimension() const {
    return dimension;
}

int Univers::getNombreParticules() const {
    return particules.size();
}

const std::vector<Particule>& Univers::getParticules() const {
    return particules;
}

void Univers::ajouterParticule(const Particule& p) {
    particules.push_back(p);
}

void Univers::ajouterParticulesAleatoires(int n) {
    // Un seul generateur pour toutes les particules
    std::random_device rd;
    std::mt19937 gen{rd()};
    std::uniform_real_distribution<double> distribution_masse{0.000001, 1.0};
    std::uniform_real_distribution<double> distribution_position{0.0, 1.0};
    std::uniform_real_distribution<double> distribution_vitesse{-1.0, 1.0};

    int premierId = particules.size();
    for (int i = 0; i < n; i++) {
        double masse = distribution_masse(gen);

        double px = distribution_position(gen);
        double py = distribution_position(gen);
        double pz = distribution_position(gen);

        double vx = distribution_vitesse(gen);
        double vy = distribution_vitesse(gen);
        double vz = distribution_vitesse(gen);

        ajouterParticule(Particule{premierId + i, 0, masse, Vecteur{px, py, pz}, Vecteur{vx, vy, vz}});
    }
}

void Univers::remplirCube(int nParCote) {
    int n = nParCote * nParCote * nParCote;
    double masse = 1.0 / n;
    double pas = 1.0 / (nParCote - 1);   // espacement entre deux particules voisines
    Vecteur vitesse{0.0, 0.0, 0.0};      // meme vitesse pour toutes les particules

    int id = particules.size();
    for (int i = 0; i < nParCote; i++) {
        for (int j = 0; j < nParCote; j++) {
            for (int k = 0; k < nParCote; k++) {
                Vecteur position{i * pas, j * pas, k * pas};
                ajouterParticule(Particule{id, 0, masse, position, vitesse});
                id++;
            }
        }
    }
}

void Univers::calculerForces() {
    int n = particules.size();
    // Attention : ici on garde des parentheses. std::vector<Vecteur> forces{n}
    // essaierait de creer un vecteur contenant l'element n, pas n elements.
    std::vector<Vecteur> forces(n);

    // Chaque paire (i, j) avec i < j n'est vue qu'une seule fois
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            // r_ij : vecteur qui va de la particule i vers la particule j
            Vecteur rij = particules[j].getPosition() - particules[i].getPosition();
            double r = rij.norme();

            // F_ij = mi * mj / r^3 * r_ij
            Vecteur fij = particules[i].getMasse() * particules[j].getMasse() / (r * r * r) * rij;

            forces[i] += fij;
            forces[j] -= fij;   // F_ji = -F_ij
        }
    }

    for (int i = 0; i < n; i++) {
        particules[i].setForce(forces[i]);
    }
}

void Univers::calculerForcesSimple() {
    int n = particules.size();

    for (int i = 0; i < n; i++) {
        Vecteur force;
        for (int j = 0; j < n; j++) {
            if (j == i) {
                continue;
            }
            Vecteur rij = particules[j].getPosition() - particules[i].getPosition();
            double r = rij.norme();
            force += particules[i].getMasse() * particules[j].getMasse() / (r * r * r) * rij;
        }
        particules[i].setForce(force);
    }
}

void Univers::avancer(double dt) {
    int n = particules.size();

    // On garde les anciennes forces (F_old)
    std::vector<Vecteur> forcesOld(n);

    // Mise à jour des positions
    for (int i = 0; i < n; i++) {
        const Vecteur& x = particules[i].getPosition();
        const Vecteur& v = particules[i].getVitesse();
        const Vecteur& f = particules[i].getForce();
        double m = particules[i].getMasse();

        forcesOld[i] = f;
        particules[i].setPosition(x + dt * (v + 0.5 / m * f * dt));
    }

    // Nouvelles forces avec les nouvelles positions
    calculerForces();

    // Mise à jour des vitesses
    for (int i = 0; i < n; i++) {
        const Vecteur& v = particules[i].getVitesse();
        const Vecteur& f = particules[i].getForce();
        double m = particules[i].getMasse();

        particules[i].setVitesse(v + dt * 0.5 / m * (f + forcesOld[i]));
    }
}

void Univers::evoluer(double dt, double tEnd, std::ostream& sortie) {
    double t = 0.0;

    // Initialisation : calcul des forces
    calculerForces();

    while (t < tEnd) {
        t = t + dt;
        avancer(dt);

        sortie << t;
        afficher(sortie);
    }
}

double Univers::energieTotale() const {
    int n = particules.size();
    double energie = 0.0;

    for (int i = 0; i < n; i++) {
        // Energie cinetique : 1/2 m v^2
        const Vecteur& v = particules[i].getVitesse();
        energie += 0.5 * particules[i].getMasse() * v.produitScalaire(v);

        // Energie potentielle : -mi * mj / r (chaque paire comptee une fois)
        for (int j = i + 1; j < n; j++) {
            double r = (particules[j].getPosition() - particules[i].getPosition()).norme();
            energie -= particules[i].getMasse() * particules[j].getMasse() / r;
        }
    }
    return energie;
}

void Univers::afficher(std::ostream& sortie) const {
    int n = particules.size();
    for (int i = 0; i < n; i++) {
        const Vecteur& position = particules[i].getPosition();
        for (int k = 0; k < dimension; k++) {
            sortie << " " << position[k];
        }
    }
    sortie << std::endl;
}
