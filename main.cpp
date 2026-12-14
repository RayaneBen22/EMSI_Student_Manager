#include <iostream>
#include <vector>
#include "affichage.h"
#include "fichier.h"
#include "gestion.h"
#include "saisie.h"

using namespace std;

int main() {
    vector<Etudiant> etudiants;
    if (chargerEtudiants(etudiants)) {
        cout << etudiants.size() << " etudiant(s) charge(s) avec succes !\n";
    } else {
        cout << "Aucune sauvegarde trouvee.\n";
    }

    while (true) {
        afficherMenu();

        int choix;
        if (!saisirChoix(choix)) {
            return 1;
        }

        bool continuer = true;
        switch (choix) {
            case 0:
                cout << "Au revoir !\n";
                return 0;
            case 1:
                continuer = ajouterEtudiant(etudiants);
                break;
            case 2:
                afficherListe(etudiants);
                break;
            case 3:
                continuer = rechercherEtudiant(etudiants);
                break;
            case 4:
                continuer = modifierEtudiant(etudiants);
                break;
            case 5:
                continuer = supprimerEtudiant(etudiants);
                break;
            default:
                cout << "Choix invalide.\n";
                break;
        }

        if (!continuer) {
            return 1;
        }
    }
}
