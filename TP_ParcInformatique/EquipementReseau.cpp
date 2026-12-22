#include "EquipementReseau.h"

#include <iostream>
#include <stdexcept>

EquipementReseau::EquipementReseau(const std::string& numeroSerie,
                                   const std::string& marque,
                                   const std::string& modele,
                                   int anneeAcquisition,
                                   double prixAchat,
                                   int nbPorts,
                                   double debitGbps,
                                   const std::string& adresseIP)
    : Equipement(numeroSerie, marque, modele, anneeAcquisition, prixAchat),
      nbPorts(nbPorts),
      debitGbps(debitGbps),
      adresseIP(adresseIP) {
    if (nbPorts <= 0) {
        throw std::invalid_argument("Le nombre de ports doit etre positif.");
    }
    if (debitGbps <= 0) {
        throw std::invalid_argument("Le debit doit etre positif.");
    }
}

void EquipementReseau::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "Details: Ports=" << nbPorts << " | Debit=" << debitGbps
              << " Gbps | IP Admin=" << adresseIP << "\n";
}

double EquipementReseau::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) {
        return 0;
    }
    double cout = getPrixAchat() * 0.07;
    if (debitGbps >= 10) {
        cout += 5 * nbPorts;
    }
    return cout;
}

std::string EquipementReseau::getCategorie() const {
    return "Equipement reseau";
}
