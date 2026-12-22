#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

#include "Equipement.h"
#include "EquipementReseau.h"
#include "ParcInformatique.h"
#include "PosteTravail.h"
#include "Serveur.h"

void afficherTitre(const std::string& titre) {
    std::cout << "\n=== " << titre << " ===\n";
}

void afficherRecapitulatif(const ParcInformatique& parc) {
    std::cout << "Equipements actifs en memoire : " << Equipement::getNbEquipementsActifs() << "\n";
    std::cout << "Cout total d'acquisition : " << parc.calculerCoutTotalAcquisition() << " DH\n";
    std::cout << "Cout annuel de maintenance : " << parc.calculerCoutTotalMaintenance() << " DH\n";
}

int main() {
    std::cout << std::fixed << std::setprecision(2);

    ParcInformatique parc;

    // 1. Ajout de 6 equipements
    afficherTitre("AJOUT DES EQUIPEMENTS");
    parc.ajouterEquipement(std::make_unique<PosteTravail>("DELL-2024-001", "Dell", "Latitude 5540",
                                                         2024, 14000, "Ubuntu 24.04 LTS", 64,
                                                         "M. Ben Abdellah"));
    parc.ajouterEquipement(std::make_unique<PosteTravail>("HP-2023-014", "HP", "EliteBook 840 G9",
                                                         2023, 12500, "Windows 11 Pro", 16));
    parc.ajouterEquipement(std::make_unique<Serveur>("HPE-SRV-104", "HPE", "ProLiant DL380", 2023,
                                                     65000, 32, 8.0, true));
    parc.ajouterEquipement(std::make_unique<Serveur>("DELL-SRV-220", "Dell", "PowerEdge R750",
                                                     2022, 48000, 8, 4.0, false));
    parc.ajouterEquipement(std::make_unique<EquipementReseau>("CSCO-SW-09", "Cisco", "Catalyst 9200",
                                                              2022, 22000, 48, 10.0,
                                                              "192.168.10.1"));
    parc.ajouterEquipement(std::make_unique<EquipementReseau>("CSCO-RT-03", "Cisco", "ISR 4331",
                                                              2021, 18000, 8, 1.0,
                                                              "192.168.10.254"));

    // 2. Rejet d'un numero de serie deja existant
    bool ajoute = parc.ajouterEquipement(std::make_unique<Serveur>(
        "HPE-SRV-104", "HPE", "ProLiant DL380", 2025, 70000, 16, 6.0, false));
    if (!ajoute) {
        std::cout << "Ajout refuse : le numero de serie HPE-SRV-104 existe deja.\n";
    }

    // 3. Recherche par identifiant puis affectation d'un utilisateur
    afficherTitre("RECHERCHE ET AFFECTATION");
    Equipement* trouve = parc.rechercherParId(2);
    if (trouve != nullptr) {
        PosteTravail* poste = dynamic_cast<PosteTravail*>(trouve);
        if (poste != nullptr) {
            poste->affecterUtilisateur("Mme Salma Idrissi");
            std::cout << "Utilisateur affecte au poste #2.\n";
        }
    }

    // 4. Changements d'etat
    afficherTitre("CHANGEMENTS D'ETAT");
    Equipement* serveur = parc.rechercherParId(3);
    if (serveur != nullptr) {
        serveur->changerEtat(EtatEquipement::EN_MAINTENANCE);
        std::cout << "Serveur #3 mis en maintenance.\n";
    }

    Equipement* reseau = parc.rechercherParId(5);
    if (reseau != nullptr) {
        reseau->changerEtat(EtatEquipement::HORS_SERVICE);
        std::cout << "Equipement reseau #5 hors service, maintenance = "
                  << reseau->calculerCoutMaintenance() << " DH\n";
        try {
            reseau->changerEtat(EtatEquipement::EN_SERVICE);
        } catch (const std::logic_error& e) {
            std::cout << "Changement refuse : " << e.what() << "\n";
        }
    }

    // 5. Inventaire complet puis filtre par etat
    afficherTitre("INVENTAIRE");
    parc.afficherInventaire();
    std::cout << "\n";
    parc.afficherParEtat(EtatEquipement::EN_SERVICE);

    // 6. Recapitulatif financier
    afficherTitre("RECAPITULATIF");
    afficherRecapitulatif(parc);

    // 7. Suppression d'un equipement
    afficherTitre("SUPPRESSION");
    if (parc.supprimerEquipement(4)) {
        std::cout << "Equipement #4 supprime.\n";
    }
    afficherRecapitulatif(parc);

    // 8. Cycle de vie des objets
    afficherTitre("CYCLE DE VIE");
    std::cout << "Avant le bloc : " << Equipement::getNbEquipementsActifs() << "\n";
    {
        PosteTravail p1("LIFE-001", "Lenovo", "ThinkPad T14", 2025, 11000, "Fedora 41", 16);
        PosteTravail copie(p1);
        std::unique_ptr<Equipement> p2 = std::make_unique<Serveur>(
            "LIFE-002", "Dell", "PowerEdge T150", 2025, 9000, 4, 2.0, false);

        std::cout << "Dans le bloc : " << Equipement::getNbEquipementsActifs() << "\n";
        std::cout << "id original = " << p1.getId() << ", id copie = " << copie.getId()
                  << ", id dynamique = " << p2->getId() << "\n";
    }
    std::cout << "Apres le bloc : " << Equipement::getNbEquipementsActifs() << "\n";

    return 0;
}
