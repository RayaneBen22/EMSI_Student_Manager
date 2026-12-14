#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include <vector>
#include "etudiant.h"

void afficherMenu();
void afficherEtudiant(const Etudiant& etudiant);
void afficherListe(const std::vector<Etudiant>& etudiants);

#endif
