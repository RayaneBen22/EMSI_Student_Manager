#include "App.h"
#include "FenetrePrincipale.h"

wxIMPLEMENT_APP(App);

bool App::OnInit() {
    FenetrePrincipale* fenetre = new FenetrePrincipale();
    fenetre->SetIcon(wxICON(aaaa));
    fenetre->Show();
    return true;
}
