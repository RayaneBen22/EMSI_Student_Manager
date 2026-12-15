#ifndef PDF_H
#define PDF_H

#include <string>
#include <vector>
#include "etudiant.h"

bool exporterPdf(const std::vector<Etudiant>& etudiants, const std::string& chemin);

#endif
