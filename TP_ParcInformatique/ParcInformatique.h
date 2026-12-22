#ifndef PARC_INFORMATIQUE_H
#define PARC_INFORMATIQUE_H

#include "Equipement.h"

#include <memory>
#include <vector>

class ParcInformatique {
private:
    std::vector<std::unique_ptr<Equipement>> equipements;

public:
    bool ajouterEquipement(std::unique_ptr<Equipement> equipement);
    Equipement* rechercherParId(int id) const;
    Equipement* rechercherParNumeroSerie(const std::string& numeroSerie) const;
    bool supprimerEquipement(int id);
    void afficherInventaire() const;
    void afficherParEtat(EtatEquipement etat) const;
    double calculerCoutTotalAcquisition() const;
    double calculerCoutTotalMaintenance() const;
};

#endif
