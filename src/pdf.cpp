#include <algorithm>
#include <cstdio>
#include <ctime>
#include <fstream>
#include <sstream>
#include "pdf.h"

using namespace std;

constexpr size_t LIGNES_PAR_PAGE = 30;
constexpr double HAUTEUR_LIGNE = 20.0;

static string echapper(const string& texte) {
    string resultat;
    for (char caractere : texte) {
        if (caractere == '(' || caractere == ')' || caractere == '\\') {
            resultat += '\\';
        }
        resultat += caractere;
    }
    return resultat;
}

static void ecrireTexte(ostringstream& contenu, const string& police, int taille,
                        double x, double y, const string& texte) {
    contenu << "BT /" << police << ' ' << taille << " Tf " << x << ' ' << y
            << " Td (" << echapper(texte) << ") Tj ET\n";
}

static void remplirRectangle(ostringstream& contenu, double rouge, double vert, double bleu,
                             double x, double y, double largeur, double hauteur) {
    contenu << rouge << ' ' << vert << ' ' << bleu << " rg " << x << ' ' << y << ' '
            << largeur << ' ' << hauteur << " re f\n";
}

static string dateActuelle() {
    const time_t maintenant = time(nullptr);
    char tampon[32];
    strftime(tampon, sizeof(tampon), "%d/%m/%Y a %H:%M", localtime(&maintenant));
    return tampon;
}

static string creerPage(const vector<Etudiant>& etudiants, size_t debut, size_t fin,
                        size_t numeroPage, size_t totalPages, const string& date) {
    ostringstream contenu;

    remplirRectangle(contenu, 0.0, 0.518, 0.239, 50, 760, 495, 45);
    contenu << "1 1 1 rg\n";
    ecrireTexte(contenu, "F2", 18, 62, 785, "EMSI Student Manager");
    ecrireTexte(contenu, "F1", 10, 62, 770, "Liste des etudiants");

    contenu << "0.35 0.35 0.35 rg\n";
    ecrireTexte(contenu, "F1", 9, 50, 740, "Genere le " + date);
    ecrireTexte(contenu, "F1", 9, 490, 740,
                "Page " + to_string(numeroPage) + " / " + to_string(totalPages));

    const double colonnes[] = {60, 130, 300, 470};
    double y = 705;

    remplirRectangle(contenu, 0.753, 0.902, 0.812, 50, y, 495, HAUTEUR_LIGNE);
    contenu << "0 0.36 0.165 rg\n";
    ecrireTexte(contenu, "F2", 11, colonnes[0], y + 6, "ID");
    ecrireTexte(contenu, "F2", 11, colonnes[1], y + 6, "Nom");
    ecrireTexte(contenu, "F2", 11, colonnes[2], y + 6, "Prenom");
    ecrireTexte(contenu, "F2", 11, colonnes[3], y + 6, "Age");

    if (etudiants.empty()) {
        y -= HAUTEUR_LIGNE;
        contenu << "0.35 0.35 0.35 rg\n";
        ecrireTexte(contenu, "F1", 10, colonnes[0], y + 6, "Aucun etudiant enregistre.");
    }

    for (size_t i = debut; i < fin; ++i) {
        y -= HAUTEUR_LIGNE;
        if ((i - debut) % 2 == 1) {
            remplirRectangle(contenu, 0.941, 0.973, 0.953, 50, y, 495, HAUTEUR_LIGNE);
        }
        contenu << "0.85 0.85 0.85 RG 0.5 w 50 " << y << " m 545 " << y << " l S\n";
        contenu << "0.1 0.1 0.1 rg\n";
        ecrireTexte(contenu, "F1", 10, colonnes[0], y + 6, to_string(etudiants[i].id));
        ecrireTexte(contenu, "F1", 10, colonnes[1], y + 6, etudiants[i].nom);
        ecrireTexte(contenu, "F1", 10, colonnes[2], y + 6, etudiants[i].prenom);
        ecrireTexte(contenu, "F1", 10, colonnes[3], y + 6, to_string(etudiants[i].age));
    }

    if (numeroPage == totalPages) {
        contenu << "0 0.518 0.239 rg\n";
        ecrireTexte(contenu, "F2", 11, 50, y - 25,
                    "Total : " + to_string(etudiants.size()) + " etudiant(s)");
    }

    remplirRectangle(contenu, 0.0, 0.518, 0.239, 50, 40, 495, 1.5);
    contenu << "0.35 0.35 0.35 rg\n";
    ecrireTexte(contenu, "F1", 8, 50, 28, "EMSI - Ecole Marocaine des Sciences de l'Ingenieur");

    return contenu.str();
}

bool exporterPdf(const vector<Etudiant>& etudiants, const string& chemin) {
    const size_t totalPages = max<size_t>(1, (etudiants.size() + LIGNES_PAR_PAGE - 1) / LIGNES_PAR_PAGE);
    const string date = dateActuelle();

    vector<string> objets;
    objets.push_back("<< /Type /Catalog /Pages 2 0 R >>");

    string kids;
    for (size_t page = 0; page < totalPages; ++page) {
        kids += to_string(5 + page * 2) + " 0 R ";
    }
    objets.push_back("<< /Type /Pages /Kids [" + kids + "] /Count " + to_string(totalPages) + " >>");
    objets.push_back("<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica /Encoding /WinAnsiEncoding >>");
    objets.push_back("<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica-Bold /Encoding /WinAnsiEncoding >>");

    for (size_t page = 0; page < totalPages; ++page) {
        const size_t debut = page * LIGNES_PAR_PAGE;
        const size_t fin = min(etudiants.size(), debut + LIGNES_PAR_PAGE);
        const string flux = creerPage(etudiants, debut, fin, page + 1, totalPages, date);

        objets.push_back("<< /Type /Page /Parent 2 0 R /MediaBox [0 0 595 842] "
                         "/Resources << /Font << /F1 3 0 R /F2 4 0 R >> >> "
                         "/Contents " + to_string(6 + page * 2) + " 0 R >>");
        objets.push_back("<< /Length " + to_string(flux.size()) + " >>\nstream\n" + flux + "endstream");
    }

    string document = "%PDF-1.4\n";
    vector<size_t> positions;
    for (size_t i = 0; i < objets.size(); ++i) {
        positions.push_back(document.size());
        document += to_string(i + 1) + " 0 obj\n" + objets[i] + "\nendobj\n";
    }

    const size_t debutXref = document.size();
    document += "xref\n0 " + to_string(objets.size() + 1) + "\n0000000000 65535 f \n";
    for (size_t position : positions) {
        char ligne[21];
        snprintf(ligne, sizeof(ligne), "%010llu 00000 n \n", static_cast<unsigned long long>(position));
        document += ligne;
    }
    document += "trailer\n<< /Size " + to_string(objets.size() + 1) + " /Root 1 0 R >>\n"
                "startxref\n" + to_string(debutXref) + "\n%%EOF\n";

    ofstream fichier(chemin, ios::binary);
    if (!fichier) {
        return false;
    }
    fichier << document;
    return static_cast<bool>(fichier);
}
