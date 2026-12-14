#include <iostream>
#include "saisie.h"

using namespace std;

bool saisirChoix(int& choix) {
    if (!(cin >> choix)) {
        cout << "Saisie invalide.\n";
        return false;
    }

    return true;
}

bool saisirId(int& id) {
    cout << "Entrez l'ID de l'etudiant : ";
    if (!(cin >> id)) {
        cout << "ID invalide.\n";
        return false;
    }

    return true;
}

bool saisirInformations(Etudiant& etudiant) {
    cout << "Nom : ";
    if (!(cin >> etudiant.nom)) {
        cout << "Nom invalide.\n";
        return false;
    }

    cout << "Prenom : ";
    if (!(cin >> etudiant.prenom)) {
        cout << "Prenom invalide.\n";
        return false;
    }

    cout << "Age : ";
    if (!(cin >> etudiant.age) || etudiant.age <= 0) {
        cout << "Age invalide.\n";
        return false;
    }

    return true;
}
