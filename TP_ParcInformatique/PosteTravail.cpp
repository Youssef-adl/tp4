#include "PosteTravail.h"

#include <iostream>
#include <stdexcept>

PosteTravail::PosteTravail(const std::string& numeroSerie,
                           const std::string& marque,
                           const std::string& modele,
                           int anneeAcquisition,
                           double prixAchat,
                           const std::string& os,
                           int ramGo,
                           const std::string& utilisateur)
    : Equipement(numeroSerie, marque, modele, anneeAcquisition, prixAchat),
      os(os),
      ramGo(ramGo),
      utilisateur(utilisateur) {
    if (ramGo <= 0) {
        throw std::invalid_argument("La RAM doit etre positive.");
    }
}

void PosteTravail::affecterUtilisateur(const std::string& nom) {
    utilisateur = nom;
}

void PosteTravail::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "Details: OS=" << os << " | RAM=" << ramGo << " Go | Utilisateur=" << utilisateur
              << "\n";
}

double PosteTravail::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) {
        return 0;
    }
    double cout = getPrixAchat() * 0.05;
    if (ramGo > 32) {
        cout += 25;
    }
    return cout;
}

std::string PosteTravail::getCategorie() const {
    return "Poste de travail";
}
