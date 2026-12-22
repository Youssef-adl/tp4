#include "Serveur.h"

#include <iostream>
#include <stdexcept>

Serveur::Serveur(const std::string& numeroSerie,
                 const std::string& marque,
                 const std::string& modele,
                 int anneeAcquisition,
                 double prixAchat,
                 int nbCoeurs,
                 double stockageTo,
                 bool estVirtualise)
    : Equipement(numeroSerie, marque, modele, anneeAcquisition, prixAchat),
      nbCoeurs(nbCoeurs),
      stockageTo(stockageTo),
      estVirtualise(estVirtualise) {
    if (nbCoeurs <= 0) {
        throw std::invalid_argument("Le nombre de coeurs doit etre positif.");
    }
    if (stockageTo <= 0) {
        throw std::invalid_argument("Le stockage doit etre positif.");
    }
}

void Serveur::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "Details: CPU=" << nbCoeurs << " coeurs | Stockage=" << stockageTo
              << " To | Virtualise=" << (estVirtualise ? "Oui" : "Non") << "\n";
}

double Serveur::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) {
        return 0;
    }
    double cout = getPrixAchat() * 0.10;
    if (nbCoeurs > 16) {
        cout += 15 * (nbCoeurs - 16);
    }
    return cout;
}

std::string Serveur::getCategorie() const {
    return "Serveur";
}
