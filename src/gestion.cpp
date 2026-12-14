#include <algorithm>
#include <iostream>
#include "affichage.h"
#include "fichier.h"
#include "gestion.h"
#include "saisie.h"

using namespace std;

static void enregistrer(vector<Etudiant>& etudiants, vector<Etudiant>& miseAJour,
                        const char* confirmation) {
    if (sauvegarderEtudiants(miseAJour)) {
        etudiants.swap(miseAJour);
        cout << "Etudiants sauvegardes avec succes !\n" << confirmation;
    } else {
        cout << "Erreur lors de la sauvegarde des etudiants.\n";
    }
}

int trouverEtudiant(const vector<Etudiant>& etudiants, int id) {
    const auto position = find_if(etudiants.begin(), etudiants.end(),
        [id](const Etudiant& etudiant) { return etudiant.id == id; });

    if (position == etudiants.end()) {
        return -1;
    }
    return static_cast<int>(position - etudiants.begin());
}

bool ajouterEtudiant(vector<Etudiant>& etudiants) {
    if (etudiants.size() >= MAX_ETUDIANTS) {
        cout << "La liste est pleine !\n";
        return true;
    }

    int id;
    if (!saisirId(id)) {
        return false;
    }

    if (trouverEtudiant(etudiants, id) != -1) {
        cout << "Cet ID existe deja.\n";
        return true;
    }

    Etudiant etudiant{id, {}, {}, 0};
    if (!saisirInformations(etudiant)) {
        return false;
    }

    auto miseAJour = etudiants;
    miseAJour.push_back(etudiant);
    enregistrer(etudiants, miseAJour, "Etudiant ajoute avec succes !\n");
    return true;
}

bool rechercherEtudiant(const vector<Etudiant>& etudiants) {
    int id;
    if (!saisirId(id)) {
        return false;
    }

    const int index = trouverEtudiant(etudiants, id);
    if (index == -1) {
        cout << "Aucun etudiant avec cet ID.\n";
        return true;
    }

    cout << "\nEtudiant trouve !\n";
    afficherEtudiant(etudiants[index]);
    return true;
}

bool modifierEtudiant(vector<Etudiant>& etudiants) {
    int id;
    if (!saisirId(id)) {
        return false;
    }

    const int index = trouverEtudiant(etudiants, id);
    if (index == -1) {
        cout << "Aucun etudiant avec cet ID.\n";
        return true;
    }

    cout << "\nInformations actuelles :\n";
    afficherEtudiant(etudiants[index]);
    cout << "\n--- Nouvelles informations ---\n";

    auto miseAJour = etudiants;
    if (!saisirInformations(miseAJour[index])) {
        return false;
    }

    enregistrer(etudiants, miseAJour, "Etudiant modifie avec succes !\n");
    return true;
}

bool supprimerEtudiant(vector<Etudiant>& etudiants) {
    int id;
    if (!saisirId(id)) {
        return false;
    }

    const int index = trouverEtudiant(etudiants, id);
    if (index == -1) {
        cout << "Aucun etudiant avec cet ID.\n";
        return true;
    }

    auto miseAJour = etudiants;
    miseAJour.erase(miseAJour.begin() + index);
    enregistrer(etudiants, miseAJour, "Etudiant supprime avec succes !\n");
    return true;
}
