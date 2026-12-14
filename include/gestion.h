#ifndef GESTION_H
#define GESTION_H

#include <vector>
#include "etudiant.h"

int trouverEtudiant(const std::vector<Etudiant>& etudiants, int id);
bool ajouterEtudiant(std::vector<Etudiant>& etudiants);
bool rechercherEtudiant(const std::vector<Etudiant>& etudiants);
bool modifierEtudiant(std::vector<Etudiant>& etudiants);
bool supprimerEtudiant(std::vector<Etudiant>& etudiants);

#endif
