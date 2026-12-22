#ifndef POSTE_TRAVAIL_H
#define POSTE_TRAVAIL_H

#include "Equipement.h"

class PosteTravail : public Equipement {
private:
    std::string os;
    int ramGo;
    std::string utilisateur;

public:
    PosteTravail(const std::string& numeroSerie,
                 const std::string& marque,
                 const std::string& modele,
                 int anneeAcquisition,
                 double prixAchat,
                 const std::string& os,
                 int ramGo,
                 const std::string& utilisateur = "Non affecte");

    void affecterUtilisateur(const std::string& nom);

    void afficherInfos() const override;
    double calculerCoutMaintenance() const override;
    std::string getCategorie() const override;
};

#endif
