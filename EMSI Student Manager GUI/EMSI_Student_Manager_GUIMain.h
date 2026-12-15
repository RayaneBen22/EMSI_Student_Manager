/***************************************************************
 * Name:      EMSI_Student_Manager_GUIMain.h
 * Purpose:   Defines Application Frame
 * Author:    Benlechhab Rayane ()
 * Created:   2026-12-14
 * Copyright: Benlechhab Rayane ()
 * License:
 **************************************************************/

#ifndef EMSI_STUDENT_MANAGER_GUIMAIN_H
#define EMSI_STUDENT_MANAGER_GUIMAIN_H

#ifndef WX_PRECOMP
    #include <wx/wx.h>
#endif

#include "EMSI_Student_Manager_GUIApp.h"

class EMSI_Student_Manager_GUIFrame: public wxFrame
{
    public:
        EMSI_Student_Manager_GUIFrame(wxFrame *frame, const wxString& title);
        ~EMSI_Student_Manager_GUIFrame();
    private:
        enum
        {
            idMenuQuit = 1000,
            idMenuAbout
        };
        void OnClose(wxCloseEvent& event);
        void OnQuit(wxCommandEvent& event);
        void OnAbout(wxCommandEvent& event);
        DECLARE_EVENT_TABLE()
};


#endif // EMSI_STUDENT_MANAGER_GUIMAIN_H
