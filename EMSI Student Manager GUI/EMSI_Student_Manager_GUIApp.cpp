/***************************************************************
 * Name:      EMSI_Student_Manager_GUIApp.cpp
 * Purpose:   Code for Application Class
 * Author:    Benlechhab Rayane ()
 * Created:   2026-12-14
 * Copyright: Benlechhab Rayane ()
 * License:
 **************************************************************/

#ifdef WX_PRECOMP
#include "wx_pch.h"
#endif

#include "EMSI_Student_Manager_GUIApp.h"
#include "EMSI_Student_Manager_GUIMain.h"

IMPLEMENT_APP(EMSI_Student_Manager_GUIApp);

bool EMSI_Student_Manager_GUIApp::OnInit()
{
    EMSI_Student_Manager_GUIFrame* frame = new EMSI_Student_Manager_GUIFrame(0L, _("wxWidgets Application Template"));
    frame->SetIcon(wxICON(aaaa)); // To Set App Icon
    frame->Show();
    
    return true;
}
