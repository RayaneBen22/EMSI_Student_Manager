#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Etudiant {
    int id;
    string nom;
    string prenom;
    int age;
};

constexpr size_t MAX_ETUDIANTS = 100;
constexpr char FICHIER_ETUDIANTS[] = "etudiants.txt";
constexpr char FICHIER_TEMPORAIRE[] = "etudiants.txt.tmp";

vector<Etudiant> chargerEtudiants() {
    ifstream fichier(FICHIER_ETUDIANTS);
    vector<Etudiant> etudiants;

    if (!fichier) {
        cout << "Aucune sauvegarde trouvee.\n";
        return etudiants;
    }

    Etudiant etudiant{};
    while (etudiants.size() < MAX_ETUDIANTS &&
           fichier >> etudiant.id >> etudiant.nom >> etudiant.prenom >> etudiant.age) {
        etudiants.push_back(etudiant);
    }

    cout << etudiants.size() << " etudiant(s) charge(s) avec succes !\n";
    return etudiants;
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

    cout << "Etudiants sauvegardes avec succes !\n";
    return true;
}

void afficherEtudiant(const Etudiant& etudiant) {
    cout << "ID     : " << etudiant.id << '\n'
              << "Nom    : " << etudiant.nom << '\n'
              << "Prenom : " << etudiant.prenom << '\n'
              << "Age    : " << etudiant.age << '\n';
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

int main() {
    auto etudiants = chargerEtudiants();

    while (true) {
        cout << "\n===== EMSI STUDENT MANAGER =====\n"
                  << "1. Ajouter un etudiant\n"
                  << "2. Afficher les etudiants\n"
                  << "3. Rechercher un etudiant\n"
                  << "4. Modifier un etudiant\n"
                  << "5. Supprimer un etudiant\n"
                  << "0. Quitter\n\n"
                  << "Votre choix : ";

        int choix;
        if (!(cin >> choix)) {
            cout << "Saisie invalide.\n";
            return 1;
        }

        if (choix == 0) {
            cout << "Au revoir !\n";
            return 0;
        }

        if (choix == 2) {
            cout << "\n===== LISTE DES ETUDIANTS =====\n";
            if (etudiants.empty()) {
                cout << "Aucun etudiant enregistre.\n";
                continue;
            }

            size_t numero = 1;
            for (const auto& etudiant : etudiants) {
                cout << "\n--- Etudiant " << numero++ << " ---\n";
                afficherEtudiant(etudiant);
            }
            cout << "\nTotal : " << etudiants.size() << " etudiant(s)\n";
            continue;
        }

        if (choix < 1 || choix > 5) {
            cout << "Choix invalide.\n";
            continue;
        }

        if (choix == 1 && etudiants.size() >= MAX_ETUDIANTS) {
            cout << "La liste est pleine !\n";
            continue;
        }

        int id;
        cout << "Entrez l'ID de l'etudiant : ";
        if (!(cin >> id)) {
            cout << "ID invalide.\n";
            return 1;
        }

        const auto position = find_if(etudiants.begin(), etudiants.end(),
            [id](const Etudiant& etudiant) { return etudiant.id == id; });

        if (choix == 1 && position != etudiants.end()) {
            cout << "Cet ID existe deja.\n";
            continue;
        }

        if (choix != 1 && position == etudiants.end()) {
            cout << "Aucun etudiant avec cet ID.\n";
            continue;
        }

        if (choix == 3) {
            cout << "\nEtudiant trouve !\n";
            afficherEtudiant(*position);
            continue;
        }

        auto miseAJour = etudiants;
        const char* confirmation;
        if (choix == 1) {
            Etudiant etudiant{id, {}, {}, 0};
            if (!saisirInformations(etudiant)) {
                return 1;
            }
            miseAJour.push_back(etudiant);
            confirmation = "Etudiant ajoute avec succes !\n";
        } else if (choix == 4) {
            cout << "\nInformations actuelles :\n";
            afficherEtudiant(*position);
            cout << "\n--- Nouvelles informations ---\n";
            if (!saisirInformations(miseAJour[position - etudiants.begin()])) {
                return 1;
            }
            confirmation = "Etudiant modifie avec succes !\n";
        } else {
            miseAJour.erase(miseAJour.begin() + (position - etudiants.begin()));
            confirmation = "Etudiant supprime avec succes !\n";
        }

        if (sauvegarderEtudiants(miseAJour)) {
            etudiants.swap(miseAJour);
            cout << confirmation;
        } else {
            cout << "Erreur lors de la sauvegarde des etudiants.\n";
        }
    }
}
