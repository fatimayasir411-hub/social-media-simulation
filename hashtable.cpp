#include <wx/wx.h>
#include "UserDashboardFrame.h" 
#include "MyFrame.h"
#include "beckend.h"
// Make sure this is correctly implemented

class MyApp : public wxApp {
public:
    virtual bool OnInit();
     
};

wxIMPLEMENT_APP(MyApp);

bool MyApp::OnInit() {
    loadUsersFromFile();  
   MyFrame* frame = new MyFrame("SocialSphere - GUI");

    frame->Show(true);
    return true;
}
