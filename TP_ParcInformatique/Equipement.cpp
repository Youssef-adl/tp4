#include "Equipement.h"

#include <iostream>
#include <stdexcept>

int Equipement::prochainId = 1;
int Equipement::nbEquipementsActifs = 0;

std::string etatToString(EtatEquipement etat) {
    switch (etat) {
    case EtatEquipement::EN_SERVICE:
        return "En service";
    case EtatEquipement::EN_MAINTENANCE:
        return "En maintenance";
    case EtatEquipement::HORS_SERVICE:
        return "Hors service";
    }
    return "Inconnu";
}

Equipement::Equipement(const std::string& numeroSerie,
                       const std::string& marque,
                       const std::string& modele,
                       int anneeAcquisition,
                       double prixAchat)
    : id(prochainId++),
      numeroSerie(numeroSerie),
      marque(marque),
      modele(modele),
      anneeAcquisition(anneeAcquisition),
      prixAchat(prixAchat),
      etat(EtatEquipement::EN_SERVICE) {
    if (numeroSerie.empty()) {
        throw std::invalid_argument("Le numero de serie est vide.");
    }
    if (prixAchat <= 0) {
        throw std::invalid_argument("Le prix d'achat doit etre positif.");
    }
    if (anneeAcquisition < 1990) {
        throw std::invalid_argument("L'annee d'acquisition doit etre >= 1990.");
    }
    nbEquipementsActifs++;
}

Equipement::Equipement(const Equipement& autre)
    : id(prochainId++),
      numeroSerie(autre.numeroSerie),
      marque(autre.marque),
      modele(autre.modele),
      anneeAcquisition(autre.anneeAcquisition),
      prixAchat(autre.prixAchat),
      etat(autre.etat) {
    nbEquipementsActifs++;
}

Equipement::~Equipement() {
    nbEquipementsActifs--;
}

int Equipement::getId() const {
    return id;
}

const std::string& Equipement::getNumeroSerie() const {
    return numeroSerie;
}

const std::string& Equipement::getMarque() const {
    return marque;
}

const std::string& Equipement::getModele() const {
    return modele;
}

int Equipement::getAnneeAcquisition() const {
    return anneeAcquisition;
}

double Equipement::getPrixAchat() const {
    return prixAchat;
}

EtatEquipement Equipement::getEtat() const {
    return etat;
}

void Equipement::setNumeroSerie(const std::string& numeroSerie) {
    if (numeroSerie.empty()) {
        throw std::invalid_argument("Le numero de serie est vide.");
    }
    this->numeroSerie = numeroSerie;
}

void Equipement::setAnneeAcquisition(int anneeAcquisition) {
    if (anneeAcquisition < 1990) {
        throw std::invalid_argument("L'annee d'acquisition doit etre >= 1990.");
    }
    this->anneeAcquisition = anneeAcquisition;
}

void Equipement::setPrixAchat(double prixAchat) {
    if (prixAchat <= 0) {
        throw std::invalid_argument("Le prix d'achat doit etre positif.");
    }
    this->prixAchat = prixAchat;
}

void Equipement::changerEtat(EtatEquipement nouvelEtat) {
    // Un equipement hors service est reforme : plus aucun changement possible.
    if (etat == EtatEquipement::HORS_SERVICE) {
        throw std::logic_error("Un equipement hors service ne peut plus changer d'etat.");
    }
    etat = nouvelEtat;
}

void Equipement::afficherInfos() const {
    std::cout << "[ID #" << id << "] " << getCategorie() << " | SN : " << numeroSerie
              << " | " << marque << " " << modele << " (" << anneeAcquisition << ")\n";
    std::cout << "Etat: " << etatToString(etat) << " | Prix achat: " << prixAchat
              << " DH | Maintenance/an: " << calculerCoutMaintenance() << " DH\n";
}

int Equipement::getNbEquipementsActifs() {
    return nbEquipementsActifs;
}
