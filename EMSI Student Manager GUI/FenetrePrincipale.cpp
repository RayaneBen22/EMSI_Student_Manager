#include <wx/filedlg.h>
#include <wx/utils.h>
#include "FenetrePrincipale.h"
#include "fichier.h"
#include "gestion.h"
#include "pdf.h"

static const wxColour VERT_EMSI(0, 132, 61);
static const wxColour VERT_CLAIR(192, 230, 207);
static const wxColour VERT_PALE(240, 248, 243);
static const wxColour ROUGE(163, 45, 45);

static void signalerErreur(wxFrame* fenetre, const wxString& message) {
    fenetre->SetStatusText(message, 0);
    wxMessageBox(message, "Erreur", wxOK | wxICON_WARNING, fenetre);
}

static bool lireEntier(wxTextCtrl* champ, long& valeur) {
    wxString texte = champ->GetValue();
    texte.Trim(true).Trim(false);
    return texte.ToLong(&valeur);
}

static bool lireMot(wxTextCtrl* champ, std::string& valeur) {
    wxString texte = champ->GetValue();
    texte.Trim(true).Trim(false);
    if (texte.IsEmpty() || texte.Find(' ') != wxNOT_FOUND) {
        return false;
    }
    valeur = texte.ToStdString();
    return true;
}

FenetrePrincipale::FenetrePrincipale()
    : wxFrame(nullptr, wxID_ANY, "EMSI Student Manager", wxDefaultPosition, wxSize(860, 540)) {
    creerMenu();
    creerInterface();

    CreateStatusBar(3);
    const int largeurs[] = {-3, -1, -1};
    SetStatusWidths(3, largeurs);
    SetStatusText("By : Benlechhab Rayane", 2);

    if (chargerEtudiants(etudiants)) {
        afficherMessage(wxString::Format("%d etudiant(s) charge(s) avec succes !",
                                         static_cast<int>(etudiants.size())));
    } else {
        afficherMessage("Aucune sauvegarde trouvee.");
    }
    rafraichirListe();

    SetMinSize(wxSize(760, 480));
    Centre();
}

void FenetrePrincipale::creerMenu() {
    wxMenu* menuFichier = new wxMenu;
    menuFichier->Append(wxID_EXIT, "&Quitter\tAlt+F4");

    wxMenu* menuAide = new wxMenu;
    menuAide->Append(wxID_ABOUT, "&A propos");

    wxMenuBar* barre = new wxMenuBar;
    barre->Append(menuFichier, "&Fichier");
    barre->Append(menuAide, "&Aide");
    SetMenuBar(barre);

    Bind(wxEVT_MENU, &FenetrePrincipale::surQuitter, this, wxID_EXIT);
    Bind(wxEVT_MENU, &FenetrePrincipale::surAPropos, this, wxID_ABOUT);
}

void FenetrePrincipale::creerInterface() {
    wxPanel* panneau = new wxPanel(this);
    panneau->SetBackgroundColour(wxColour(243, 243, 243));
    wxBoxSizer* principal = new wxBoxSizer(wxVERTICAL);

    wxPanel* bandeau = new wxPanel(panneau);
    bandeau->SetBackgroundColour(VERT_EMSI);
    wxStaticText* titre = new wxStaticText(bandeau, wxID_ANY, "EMSI Student Manager");
    titre->SetForegroundColour(*wxWHITE);
    titre->SetFont(wxFont(wxFontInfo(15).Bold()));
    wxStaticText* sousTitre = new wxStaticText(bandeau, wxID_ANY, "Gestion des etudiants");
    sousTitre->SetForegroundColour(VERT_CLAIR);
    wxBoxSizer* sizerBandeau = new wxBoxSizer(wxVERTICAL);
    sizerBandeau->Add(titre, 0, wxLEFT | wxTOP | wxRIGHT, 12);
    sizerBandeau->Add(sousTitre, 0, wxLEFT | wxBOTTOM | wxRIGHT, 12);
    bandeau->SetSizer(sizerBandeau);
    principal->Add(bandeau, 0, wxEXPAND);

    wxBoxSizer* contenu = new wxBoxSizer(wxHORIZONTAL);

    wxStaticBoxSizer* cadreInfos = new wxStaticBoxSizer(wxVERTICAL, panneau, "Informations");
    wxStaticBox* boiteInfos = cadreInfos->GetStaticBox();
    boiteInfos->SetForegroundColour(VERT_EMSI);

    wxFlexGridSizer* grille = new wxFlexGridSizer(2, 10, 8);
    grille->AddGrowableCol(1);
    champId = new wxTextCtrl(boiteInfos, wxID_ANY, "", wxDefaultPosition, wxSize(140, -1));
    champNom = new wxTextCtrl(boiteInfos, wxID_ANY, "", wxDefaultPosition, wxSize(140, -1));
    champPrenom = new wxTextCtrl(boiteInfos, wxID_ANY, "", wxDefaultPosition, wxSize(140, -1));
    champAge = new wxTextCtrl(boiteInfos, wxID_ANY, "", wxDefaultPosition, wxSize(140, -1));
    grille->Add(new wxStaticText(boiteInfos, wxID_ANY, "ID"), 0, wxALIGN_CENTER_VERTICAL);
    grille->Add(champId, 1, wxEXPAND);
    grille->Add(new wxStaticText(boiteInfos, wxID_ANY, "Nom"), 0, wxALIGN_CENTER_VERTICAL);
    grille->Add(champNom, 1, wxEXPAND);
    grille->Add(new wxStaticText(boiteInfos, wxID_ANY, "Prenom"), 0, wxALIGN_CENTER_VERTICAL);
    grille->Add(champPrenom, 1, wxEXPAND);
    grille->Add(new wxStaticText(boiteInfos, wxID_ANY, "Age"), 0, wxALIGN_CENTER_VERTICAL);
    grille->Add(champAge, 1, wxEXPAND);
    cadreInfos->Add(grille, 0, wxEXPAND | wxALL, 10);

    wxButton* boutonAjouter = new wxButton(boiteInfos, wxID_ANY, "Ajouter");
    boutonAjouter->SetBackgroundColour(VERT_EMSI);
    boutonAjouter->SetForegroundColour(*wxWHITE);
    wxButton* boutonModifier = new wxButton(boiteInfos, wxID_ANY, "Modifier");
    wxButton* boutonSupprimer = new wxButton(boiteInfos, wxID_ANY, "Supprimer");
    boutonSupprimer->SetForegroundColour(ROUGE);
    wxButton* boutonVider = new wxButton(boiteInfos, wxID_ANY, "Vider");
    cadreInfos->Add(boutonAjouter, 0, wxEXPAND | wxLEFT | wxRIGHT | wxTOP, 10);
    cadreInfos->Add(boutonModifier, 0, wxEXPAND | wxLEFT | wxRIGHT | wxTOP, 10);
    cadreInfos->Add(boutonSupprimer, 0, wxEXPAND | wxLEFT | wxRIGHT | wxTOP, 10);
    cadreInfos->Add(boutonVider, 0, wxEXPAND | wxALL, 10);

    wxStaticBoxSizer* cadreListe = new wxStaticBoxSizer(wxVERTICAL, panneau, "Liste des etudiants");
    wxStaticBox* boiteListe = cadreListe->GetStaticBox();
    boiteListe->SetForegroundColour(VERT_EMSI);

    liste = new wxListCtrl(boiteListe, wxID_ANY, wxDefaultPosition, wxDefaultSize,
                           wxLC_REPORT | wxLC_SINGLE_SEL);
    liste->AppendColumn("ID", wxLIST_FORMAT_LEFT, 70);
    liste->AppendColumn("Nom", wxLIST_FORMAT_LEFT, 180);
    liste->AppendColumn("Prenom", wxLIST_FORMAT_LEFT, 180);
    liste->AppendColumn("Age", wxLIST_FORMAT_LEFT, 70);
    cadreListe->Add(liste, 1, wxEXPAND | wxALL, 10);

    wxBoxSizer* barreBas = new wxBoxSizer(wxHORIZONTAL);
    barreBas->Add(new wxStaticText(boiteListe, wxID_ANY, "Rechercher ID"), 0,
                  wxALIGN_CENTER_VERTICAL | wxRIGHT, 6);
    champRecherche = new wxTextCtrl(boiteListe, wxID_ANY, "", wxDefaultPosition, wxSize(80, -1));
    barreBas->Add(champRecherche, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 6);
    wxButton* boutonRechercher = new wxButton(boiteListe, wxID_ANY, "Rechercher");
    barreBas->Add(boutonRechercher, 0, wxALIGN_CENTER_VERTICAL);
    barreBas->AddStretchSpacer();
    wxButton* boutonExporter = new wxButton(boiteListe, wxID_ANY, "Exporter en PDF");
    barreBas->Add(boutonExporter, 0, wxALIGN_CENTER_VERTICAL);
    cadreListe->Add(barreBas, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 10);

    contenu->Add(cadreInfos, 0, wxEXPAND | wxRIGHT, 10);
    contenu->Add(cadreListe, 1, wxEXPAND);
    principal->Add(contenu, 1, wxEXPAND | wxALL, 10);
    panneau->SetSizer(principal);

    boutonAjouter->Bind(wxEVT_BUTTON, &FenetrePrincipale::surAjouter, this);
    boutonModifier->Bind(wxEVT_BUTTON, &FenetrePrincipale::surModifier, this);
    boutonSupprimer->Bind(wxEVT_BUTTON, &FenetrePrincipale::surSupprimer, this);
    boutonVider->Bind(wxEVT_BUTTON, &FenetrePrincipale::surVider, this);
    boutonRechercher->Bind(wxEVT_BUTTON, &FenetrePrincipale::surRechercher, this);
    boutonExporter->Bind(wxEVT_BUTTON, &FenetrePrincipale::surExporter, this);
    liste->Bind(wxEVT_LIST_ITEM_SELECTED, &FenetrePrincipale::surSelection, this);
}

void FenetrePrincipale::rafraichirListe() {
    liste->DeleteAllItems();
    for (size_t i = 0; i < etudiants.size(); ++i) {
        const Etudiant& etudiant = etudiants[i];
        const long ligne = liste->InsertItem(static_cast<long>(i),
                                             wxString::Format("%d", etudiant.id));
        liste->SetItem(ligne, 1, wxString(etudiant.nom));
        liste->SetItem(ligne, 2, wxString(etudiant.prenom));
        liste->SetItem(ligne, 3, wxString::Format("%d", etudiant.age));
        if (i % 2 == 1) {
            liste->SetItemBackgroundColour(ligne, VERT_PALE);
        }
    }
    SetStatusText(wxString::Format("%d etudiant(s)", static_cast<int>(etudiants.size())), 1);
}

void FenetrePrincipale::viderChamps() {
    champId->Clear();
    champNom->Clear();
    champPrenom->Clear();
    champAge->Clear();
    const long selection = liste->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
    if (selection != -1) {
        liste->SetItemState(selection, 0, wxLIST_STATE_SELECTED);
    }
}

void FenetrePrincipale::afficherMessage(const wxString& message) {
    SetStatusText(message, 0);
}

bool FenetrePrincipale::lireFormulaire(Etudiant& etudiant) {
    long id;
    if (!lireEntier(champId, id)) {
        signalerErreur(this, "ID invalide.");
        return false;
    }

    if (!lireMot(champNom, etudiant.nom)) {
        signalerErreur(this, "Nom invalide (un seul mot, sans espace).");
        return false;
    }

    if (!lireMot(champPrenom, etudiant.prenom)) {
        signalerErreur(this, "Prenom invalide (un seul mot, sans espace).");
        return false;
    }

    long age;
    if (!lireEntier(champAge, age) || age <= 0) {
        signalerErreur(this, "Age invalide.");
        return false;
    }

    etudiant.id = static_cast<int>(id);
    etudiant.age = static_cast<int>(age);
    return true;
}

bool FenetrePrincipale::enregistrer(std::vector<Etudiant>& miseAJour, const wxString& confirmation) {
    if (!sauvegarderEtudiants(miseAJour)) {
        signalerErreur(this, "Erreur lors de la sauvegarde des etudiants.");
        return false;
    }

    etudiants.swap(miseAJour);
    rafraichirListe();
    afficherMessage(confirmation);
    return true;
}

void FenetrePrincipale::selectionnerLigne(long index) {
    liste->SetItemState(index, wxLIST_STATE_SELECTED | wxLIST_STATE_FOCUSED,
                        wxLIST_STATE_SELECTED | wxLIST_STATE_FOCUSED);
    liste->EnsureVisible(index);
}

void FenetrePrincipale::surAjouter(wxCommandEvent&) {
    if (etudiants.size() >= MAX_ETUDIANTS) {
        signalerErreur(this, "La liste est pleine !");
        return;
    }

    Etudiant etudiant{};
    if (!lireFormulaire(etudiant)) {
        return;
    }

    if (trouverEtudiant(etudiants, etudiant.id) != -1) {
        signalerErreur(this, "Cet ID existe deja.");
        return;
    }

    auto miseAJour = etudiants;
    miseAJour.push_back(etudiant);
    if (enregistrer(miseAJour, "Etudiant ajoute avec succes !")) {
        viderChamps();
    }
}

void FenetrePrincipale::surModifier(wxCommandEvent&) {
    Etudiant etudiant{};
    if (!lireFormulaire(etudiant)) {
        return;
    }

    const int index = trouverEtudiant(etudiants, etudiant.id);
    if (index == -1) {
        signalerErreur(this, "Aucun etudiant avec cet ID.");
        return;
    }

    auto miseAJour = etudiants;
    miseAJour[index] = etudiant;
    if (enregistrer(miseAJour, "Etudiant modifie avec succes !")) {
        selectionnerLigne(index);
        afficherMessage("Etudiant modifie avec succes !");
    }
}

void FenetrePrincipale::surSupprimer(wxCommandEvent&) {
    long id;
    if (!lireEntier(champId, id)) {
        signalerErreur(this, "Selectionnez un etudiant ou entrez un ID valide.");
        return;
    }

    const int index = trouverEtudiant(etudiants, static_cast<int>(id));
    if (index == -1) {
        signalerErreur(this, "Aucun etudiant avec cet ID.");
        return;
    }

    const Etudiant& etudiant = etudiants[index];
    const wxString question = wxString::Format("Supprimer l'etudiant %d (%s %s) ?", etudiant.id,
                                               wxString(etudiant.nom), wxString(etudiant.prenom));
    if (wxMessageBox(question, "Confirmation", wxYES_NO | wxICON_QUESTION, this) != wxYES) {
        return;
    }

    auto miseAJour = etudiants;
    miseAJour.erase(miseAJour.begin() + index);
    if (enregistrer(miseAJour, "Etudiant supprime avec succes !")) {
        viderChamps();
    }
}

void FenetrePrincipale::surVider(wxCommandEvent&) {
    viderChamps();
    afficherMessage("Champs vides.");
}

void FenetrePrincipale::surRechercher(wxCommandEvent&) {
    long id;
    if (!lireEntier(champRecherche, id)) {
        signalerErreur(this, "ID invalide.");
        return;
    }

    const int index = trouverEtudiant(etudiants, static_cast<int>(id));
    if (index == -1) {
        signalerErreur(this, "Aucun etudiant avec cet ID.");
        return;
    }

    selectionnerLigne(index);
    afficherMessage("Etudiant trouve !");
}

void FenetrePrincipale::surExporter(wxCommandEvent&) {
    wxFileDialog dialogue(this, "Exporter en PDF", "", "etudiants.pdf",
                          "Fichiers PDF (*.pdf)|*.pdf", wxFD_SAVE | wxFD_OVERWRITE_PROMPT);
    if (dialogue.ShowModal() != wxID_OK) {
        return;
    }

    const wxString chemin = dialogue.GetPath();
    if (!exporterPdf(etudiants, chemin.ToStdString())) {
        signalerErreur(this, "Erreur lors de la creation du PDF.");
        return;
    }

    afficherMessage("PDF exporte avec succes !");
    if (wxMessageBox("PDF exporte avec succes !\nVoulez-vous l'ouvrir maintenant ?", "Export PDF",
                     wxYES_NO | wxICON_INFORMATION, this) == wxYES) {
        wxLaunchDefaultApplication(chemin);
    }
}

void FenetrePrincipale::surSelection(wxListEvent& evenement) {
    const long index = evenement.GetIndex();
    if (index < 0 || index >= static_cast<long>(etudiants.size())) {
        return;
    }

    const Etudiant& etudiant = etudiants[index];
    champId->SetValue(wxString::Format("%d", etudiant.id));
    champNom->SetValue(wxString(etudiant.nom));
    champPrenom->SetValue(wxString(etudiant.prenom));
    champAge->SetValue(wxString::Format("%d", etudiant.age));
    afficherMessage(wxString::Format("Etudiant selectionne : %d", etudiant.id));
}

void FenetrePrincipale::surQuitter(wxCommandEvent&) {
    Close(true);
}

void FenetrePrincipale::surAPropos(wxCommandEvent&) {
    wxMessageBox("EMSI Student Manager\nGestion des etudiants\n\nBy : Benlechhab Rayane", "A propos",
                 wxOK | wxICON_INFORMATION, this);
}
