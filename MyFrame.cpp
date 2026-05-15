#include "MyFrame.h"
#include "UserDashboardFrame.h"
#include "beckend.h" 
#include <wx/textdlg.h> // for wxTextEntryDialog
// for loginUser, registerUser


#include "MyFrame.h"
#include "beckend.h"

MyFrame::MyFrame(const wxString& title)
    : wxFrame(NULL, wxID_ANY, title, wxDefaultPosition, wxSize(400, 300)) {

    wxPanel* panel = new wxPanel(this, wxID_ANY);
    wxBoxSizer* vbox = new wxBoxSizer(wxVERTICAL);

    vbox->AddStretchSpacer(1);

    wxButton* loginBtn = new wxButton(panel, wxID_ANY, "Login", wxDefaultPosition, wxSize(150, 30));
    vbox->Add(loginBtn, 0, wxALIGN_CENTER | wxBOTTOM, 10);

    wxButton* registerBtn = new wxButton(panel, wxID_ANY, "Register", wxDefaultPosition, wxSize(150, 30));
    vbox->Add(registerBtn, 0, wxALIGN_CENTER);

    vbox->AddStretchSpacer(1);
    panel->SetSizer(vbox);

    Centre();

    Bind(wxEVT_BUTTON, &MyFrame::OnLoginClicked, this, loginBtn->GetId());
    Bind(wxEVT_BUTTON, &MyFrame::OnRegisterClicked, this, registerBtn->GetId());
}

void MyFrame::OnLoginClicked(wxCommandEvent& event) {
    wxTextEntryDialog unameDlg(this, "Enter username:", "Login");
    if (unameDlg.ShowModal() != wxID_OK) return;
    wxString uname = unameDlg.GetValue();

    wxTextEntryDialog passDlg(this, "Enter password:", "Login");
    if (passDlg.ShowModal() != wxID_OK) return;
    wxString pass = passDlg.GetValue();

    bool success = loginUser(std::string(uname.mb_str()), std::string(pass.mb_str()));

    if (success) {
        wxMessageBox(" Logged in successfully!", "Login", wxOK | wxICON_INFORMATION);

        currentLoggedInUser = std::string(uname.mb_str());
        Hide();
        UserDashboardFrame* dash = new UserDashboardFrame(currentLoggedInUser);
        dash->Show(true);
    } else {
        wxMessageBox(" Login failed. Please check credentials.", "Login Error", wxOK | wxICON_ERROR);

    }
}


void MyFrame::OnRegisterClicked(wxCommandEvent& event) {
    wxTextEntryDialog unameDlg(this, "Enter username:", "Register");
    if (unameDlg.ShowModal() != wxID_OK) return;
    std::string uname = unameDlg.GetValue().ToStdString();

    wxTextEntryDialog emailDlg(this, "Enter email:", "Register");
    if (emailDlg.ShowModal() != wxID_OK) return;
    std::string email = emailDlg.GetValue().ToStdString();

    wxTextEntryDialog passDlg(this, "Enter password:", "Register");
    if (passDlg.ShowModal() != wxID_OK) return;
    std::string pass = passDlg.GetValue().ToStdString();

    bool success = registerUser(uname, email, pass);
    wxMessageBox(success ? "✅ Registered successfully!" : "❌ Registration failed.", "Info", wxOK | wxICON_INFORMATION);

    if (success) {
        currentLoggedInUser = uname;
        Hide();
        UserDashboardFrame* dash = new UserDashboardFrame(currentLoggedInUser);
        dash->Show(true);
    }
}

