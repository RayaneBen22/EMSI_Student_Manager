#include <iostream>
#include "affichage.h"

using namespace std;

void afficherMenu() {
    cout << "\n===== EMSI STUDENT MANAGER =====\n"
         << "1. Ajouter un etudiant\n"
         << "2. Afficher les etudiants\n"
         << "3. Rechercher un etudiant\n"
         << "4. Modifier un etudiant\n"
         << "5. Supprimer un etudiant\n"
         << "0. Quitter\n\n"
         << "Votre choix : ";
}

void afficherEtudiant(const Etudiant& etudiant) {
    cout << "ID     : " << etudiant.id << '\n'
         << "Nom    : " << etudiant.nom << '\n'
         << "Prenom : " << etudiant.prenom << '\n'
         << "Age    : " << etudiant.age << '\n';
}

void afficherListe(const vector<Etudiant>& etudiants) {
    cout << "\n===== LISTE DES ETUDIANTS =====\n";
    if (etudiants.empty()) {
        cout << "Aucun etudiant enregistre.\n";
        return;
    }

    size_t numero = 1;
    for (const auto& etudiant : etudiants) {
        cout << "\n--- Etudiant " << numero++ << " ---\n";
        afficherEtudiant(etudiant);
    }
    cout << "\nTotal : " << etudiants.size() << " etudiant(s)\n";
}
