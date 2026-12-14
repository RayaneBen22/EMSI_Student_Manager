#include <filesystem>
#include <fstream>
#include "fichier.h"

using namespace std;

bool chargerEtudiants(vector<Etudiant>& etudiants) {
    etudiants.clear();

    ifstream fichier(FICHIER_ETUDIANTS);
    if (!fichier) {
        return false;
    }

    Etudiant etudiant{};
    while (etudiants.size() < MAX_ETUDIANTS &&
           fichier >> etudiant.id >> etudiant.nom >> etudiant.prenom >> etudiant.age) {
        etudiants.push_back(etudiant);
    }

    return true;
}

bool sauvegarderEtudiants(const vector<Etudiant>& etudiants) {
    ofstream fichier(FICHIER_TEMPORAIRE);
    if (!fichier) {
        return false;
    }

    for (const auto& etudiant : etudiants) {
        fichier << etudiant.id << ' ' << etudiant.nom << ' '
                << etudiant.prenom << ' ' << etudiant.age << '\n';
    }

    fichier.close();
    error_code erreur;
    if (fichier) {
        filesystem::rename(FICHIER_TEMPORAIRE, FICHIER_ETUDIANTS, erreur);
    }
    if (!fichier || erreur) {
        filesystem::remove(FICHIER_TEMPORAIRE, erreur);
        return false;
    }

    return true;
}
