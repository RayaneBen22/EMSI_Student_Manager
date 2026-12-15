#ifndef FENETREPRINCIPALE_H
#define FENETREPRINCIPALE_H

#include <vector>
#include <wx/wx.h>
#include <wx/listctrl.h>
#include "etudiant.h"

class FenetrePrincipale : public wxFrame {
public:
    FenetrePrincipale();

private:
    std::vector<Etudiant> etudiants;
    wxTextCtrl* champId;
    wxTextCtrl* champNom;
    wxTextCtrl* champPrenom;
    wxTextCtrl* champAge;
    wxTextCtrl* champRecherche;
    wxListCtrl* liste;

    void creerMenu();
    void creerInterface();
    void rafraichirListe();
    void viderChamps();
    void afficherMessage(const wxString& message);
    bool lireFormulaire(Etudiant& etudiant);
    bool enregistrer(std::vector<Etudiant>& miseAJour, const wxString& confirmation);
    void selectionnerLigne(long index);

    void surAjouter(wxCommandEvent& evenement);
    void surModifier(wxCommandEvent& evenement);
    void surSupprimer(wxCommandEvent& evenement);
    void surVider(wxCommandEvent& evenement);
    void surRechercher(wxCommandEvent& evenement);
    void surExporter(wxCommandEvent& evenement);
    void surSelection(wxListEvent& evenement);
    void surQuitter(wxCommandEvent& evenement);
    void surAPropos(wxCommandEvent& evenement);
};

#endif
