#include "ParcInformatique.h"

#include <iostream>
#include <utility>

bool ParcInformatique::ajouterEquipement(std::unique_ptr<Equipement> equipement) {
    if (equipement == nullptr) {
        return false;
    }
    if (rechercherParNumeroSerie(equipement->getNumeroSerie()) != nullptr) {
        return false;
    }
    equipements.push_back(std::move(equipement));
    return true;
}

Equipement* ParcInformatique::rechercherParId(int id) const {
    for (const auto& equipement : equipements) {
        if (equipement->getId() == id) {
            return equipement.get();
        }
    }
    return nullptr;
}

Equipement* ParcInformatique::rechercherParNumeroSerie(const std::string& numeroSerie) const {
    for (const auto& equipement : equipements) {
        if (equipement->getNumeroSerie() == numeroSerie) {
            return equipement.get();
        }
    }
    return nullptr;
}

bool ParcInformatique::supprimerEquipement(int id) {
    for (auto it = equipements.begin(); it != equipements.end(); ++it) {
        if ((*it)->getId() == id) {
            equipements.erase(it);
            return true;
        }
    }
    return false;
}

void ParcInformatique::afficherInventaire() const {
    std::cout << "=== INVENTAIRE COMPLET DU PARC INFORMATIQUE ===\n";
    for (const auto& equipement : equipements) {
        equipement->afficherInfos();
        std::cout << "--------------------------------------------------------------------------------\n";
    }
    std::cout << "================================================================================\n";
}

void ParcInformatique::afficherParEtat(EtatEquipement etat) const {
    std::cout << "=== EQUIPEMENTS : " << etatToString(etat) << " ===\n";
    for (const auto& equipement : equipements) {
        if (equipement->getEtat() == etat) {
            equipement->afficherInfos();
            std::cout << "--------------------------------------------------------------------------------\n";
        }
    }
}

double ParcInformatique::calculerCoutTotalAcquisition() const {
    double total = 0;
    for (const auto& equipement : equipements) {
        total += equipement->getPrixAchat();
    }
    return total;
}

double ParcInformatique::calculerCoutTotalMaintenance() const {
    double total = 0;
    for (const auto& equipement : equipements) {
        total += equipement->calculerCoutMaintenance();
    }
    return total;
}
