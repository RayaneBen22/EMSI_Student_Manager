#ifndef FICHIER_H
#define FICHIER_H

#include <cstddef>
#include <vector>
#include "etudiant.h"

constexpr std::size_t MAX_ETUDIANTS = 100;
constexpr char FICHIER_ETUDIANTS[] = "etudiants.txt";
constexpr char FICHIER_TEMPORAIRE[] = "etudiants.txt.tmp";

bool chargerEtudiants(std::vector<Etudiant>& etudiants);
bool sauvegarderEtudiants(const std::vector<Etudiant>& etudiants);

#endif
