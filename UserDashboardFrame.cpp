#include "UserDashboardFrame.h"
#include "beckend.h"
#include <wx/textdlg.h>
#include <wx/msgdlg.h>
#include <wx/button.h>
#include <wx/sizer.h>

UserDashboardFrame::UserDashboardFrame(const std::string& username)
    : wxFrame(NULL, wxID_ANY, "Welcome " + username, wxDefaultPosition, wxSize(500, 400)),
      currentUser(username)
{
    wxPanel* panel = new wxPanel(this, wxID_ANY);

    wxBoxSizer* vbox = new wxBoxSizer(wxVERTICAL);

    wxStaticText* welcomeText = new wxStaticText(panel, wxID_ANY, "Welcome, " + username);
    welcomeText->SetForegroundColour(*wxBLUE);
    vbox->Add(welcomeText, 0, wxALL | wxALIGN_CENTER_HORIZONTAL, 10);

    // Reduced height to fit all buttons
    wxSize btnSize(150, 22);
    wxColour lightBlue(173, 216, 230);
    wxColour lightPink(255, 228, 225);

    wxButton* createPostBtn = new wxButton(panel, wxID_ANY, "Create Post", wxDefaultPosition, btnSize);
    createPostBtn->SetBackgroundColour(lightBlue);
    vbox->Add(createPostBtn, 0, wxALIGN_CENTER | wxTOP | wxBOTTOM, 3);

    wxButton* sendMsgBtn = new wxButton(panel, 1002, "Send Message", wxDefaultPosition, btnSize);
    sendMsgBtn->SetBackgroundColour(lightPink);
    vbox->Add(sendMsgBtn, 0, wxALIGN_CENTER | wxTOP | wxBOTTOM, 3);

    wxButton* viewNotificationsBtn = new wxButton(panel, 1004, "View Notifications", wxDefaultPosition, btnSize);
    viewNotificationsBtn->SetBackgroundColour(lightBlue);
    vbox->Add(viewNotificationsBtn, 0, wxALIGN_CENTER | wxTOP | wxBOTTOM, 3);

    wxButton* undoBtn = new wxButton(panel, 1003, "Undo Last Message", wxDefaultPosition, btnSize);
    undoBtn->SetBackgroundColour(lightPink);
    vbox->Add(undoBtn, 0, wxALIGN_CENTER | wxTOP | wxBOTTOM, 3);

    wxButton* followBtn = new wxButton(panel, 1005, "Follow User", wxDefaultPosition, btnSize);
    followBtn->SetBackgroundColour(lightBlue);
    vbox->Add(followBtn, 0, wxALIGN_CENTER | wxTOP | wxBOTTOM, 3);

    wxButton* bioBtn = new wxButton(panel, 1006, "Update Bio", wxDefaultPosition, btnSize);
    bioBtn->SetBackgroundColour(lightPink);
    vbox->Add(bioBtn, 0, wxALIGN_CENTER | wxTOP | wxBOTTOM, 3);

    wxButton* unfollowUserBtn = new wxButton(panel, 1007, "Unfollow User", wxDefaultPosition, btnSize);
    unfollowUserBtn->SetBackgroundColour(lightBlue);
    vbox->Add(unfollowUserBtn, 0, wxALIGN_CENTER | wxTOP | wxBOTTOM, 3);

    wxButton* likePostBtn = new wxButton(panel, 1008, "Like Post", wxDefaultPosition, btnSize);
    likePostBtn->SetBackgroundColour(lightPink);
    vbox->Add(likePostBtn, 0, wxALIGN_CENTER | wxTOP | wxBOTTOM, 3);

    wxButton* suggestUsernameBtn = new wxButton(panel, 1009, "Suggest Username", wxDefaultPosition, btnSize);
    suggestUsernameBtn->SetBackgroundColour(lightBlue);  // next in sequence
    vbox->Add(suggestUsernameBtn, 0, wxALIGN_CENTER | wxTOP | wxBOTTOM, 3);

    wxButton* trendingPostBtn = new wxButton(panel, 1010, "Show Trending Posts", wxDefaultPosition, btnSize);
    trendingPostBtn->SetBackgroundColour(lightPink);  // continues sequence
    vbox->Add(trendingPostBtn, 0, wxALIGN_CENTER | wxTOP | wxBOTTOM, 3);

    wxButton* suggestPeopleBtn = new wxButton(panel, 1011, "People You May Know", wxDefaultPosition, btnSize);
suggestPeopleBtn->SetBackgroundColour(lightBlue); // or lightPink, follow your color sequence
vbox->Add(suggestPeopleBtn, 0, wxALIGN_CENTER | wxTOP | wxBOTTOM, 5);


    panel->SetSizer(vbox);

        Centre();


    // Bind button event
    createPostBtn->Bind(wxEVT_BUTTON, &UserDashboardFrame::OnCreatePost, this);
    sendMsgBtn->Bind(wxEVT_BUTTON, &UserDashboardFrame::OnSendMessage, this);
    viewNotificationsBtn->Bind(wxEVT_BUTTON, &UserDashboardFrame::OnViewNotifications, this);
    
    wxButton* trendingPostsBtn = new wxButton(panel, wxID_ANY, "Show Trending Posts", wxDefaultPosition, wxSize(180, 30));
    trendingPostsBtn->SetBackgroundColour(wxColour(100, 149, 237));  // Cornflower Blue
    trendingPostsBtn->SetForegroundColour(*wxWHITE);
    vbox->Add(trendingPostsBtn, 0, wxALIGN_CENTER | wxALL, 5);

    // New button: Suggest Usernames
    wxButton* suggestUsernamesBtn = new wxButton(panel, wxID_ANY, "Suggest Usernames", wxDefaultPosition, wxSize(180, 30));
    suggestUsernamesBtn->SetBackgroundColour(wxColour(100, 149, 237));
    suggestUsernamesBtn->SetForegroundColour(*wxWHITE);
    vbox->Add(suggestUsernamesBtn, 0, wxALIGN_CENTER | wxALL, 5);

     Bind(wxEVT_BUTTON, &UserDashboardFrame::OnFollowUser, this, 1005);
    Bind(wxEVT_BUTTON, &UserDashboardFrame::OnUpdateBio, this, 1004);
 
unfollowUserBtn->Bind(wxEVT_BUTTON, &UserDashboardFrame::OnUnfollowUser, this);
likePostBtn->Bind(wxEVT_BUTTON, &UserDashboardFrame::OnLikePost, this);
undoBtn->Bind(wxEVT_BUTTON, &UserDashboardFrame::OnUndoMessage, this);
trendingPostsBtn->Bind(wxEVT_BUTTON, &UserDashboardFrame::OnShowTrendingPosts, this);
    suggestUsernamesBtn->Bind(wxEVT_BUTTON, &UserDashboardFrame::OnSuggestUsernames, this);
    suggestPeopleBtn->Bind(wxEVT_BUTTON, &UserDashboardFrame::OnPeopleYouMayKnow, this);


}

void UserDashboardFrame::OnCreatePost(wxCommandEvent& event) {
    wxTextEntryDialog postDialog(this, "Write your post:", "Create Post");
    if (postDialog.ShowModal() == wxID_OK) {
        std::string content = postDialog.GetValue().ToStdString();
        if (!content.empty()) {
            createPost(currentUser, content);
            wxMessageBox(" Post created successfully!", "Success", wxOK | wxICON_INFORMATION);
        } else {
            wxMessageBox(" Post content cannot be empty.", "Error", wxOK | wxICON_WARNING);
        }
    }
}
void UserDashboardFrame::OnLikePost(wxCommandEvent& event) {
    wxTextEntryDialog dialog(this, "Enter the Post ID to like:", "Like Post");
    if (dialog.ShowModal() == wxID_OK) {
        long postId;
        if (!dialog.GetValue().ToLong(&postId)) {
            wxMessageBox("Invalid Post ID.", "Error", wxOK | wxICON_ERROR);
            return;
        }

        bool success = likePost(currentUser, static_cast<int>(postId));
        wxMessageBox(success ? "Post liked!" : "Post not found.", "Like Post", wxOK | wxICON_INFORMATION);
    }
}
void UserDashboardFrame::OnShowTrendingPosts(wxCommandEvent& event) {
    if (allPosts.empty()) {
        wxMessageBox("No posts available.", "Trending Posts");
        return;
    }

    // Sort posts by likes descending
    std::vector<Post> sortedPosts = allPosts;
    std::sort(sortedPosts.begin(), sortedPosts.end(), [](const Post& a, const Post& b) {
        return a.likes > b.likes;
    });

    wxString msg = "===== Trending Posts =====\n";
    int count = std::min(5, (int)sortedPosts.size());
    for (int i = 0; i < count; ++i) {
        msg += wxString::Format("%s: %s (%d likes)\n",
            sortedPosts[i].username,
            sortedPosts[i].content,
            sortedPosts[i].likes);
    }

    wxMessageBox(msg, "Trending Posts");
}

void UserDashboardFrame::OnSendMessage(wxCommandEvent& event) {
    // Step 1: get recipient username
    wxTextEntryDialog recipientDlg(this, "Enter recipient username:", "Send Message");
    if (recipientDlg.ShowModal() != wxID_OK) return;
    std::string recipient = recipientDlg.GetValue().ToStdString();

    // Step 2: Check if recipient exists in userTable (you can add a function for this in backend)
    if (userTable.find(recipient) == userTable.end()) {
        wxMessageBox("Recipient user does not exist!", "Error", wxOK | wxICON_ERROR);
        return;
    }

    // Step 3: get message content
    wxTextEntryDialog messageDlg(this, "Enter your message:", "Send Message");
    if (messageDlg.ShowModal() != wxID_OK) return;
    std::string message = messageDlg.GetValue().ToStdString();

    if (message.empty()) {
        wxMessageBox(" Message cannot be empty.", "Error", wxOK | wxICON_WARNING);
        return;
    }

    // Step 4: Use your backend to send the message (assuming sendMessage function, else we create a simple one)
    bool sent = sendMessage(currentUser, recipient, message);  // you need to implement this in backend.cpp/h

    if (sent) {
        wxMessageBox("Message sent successfully!", "Success", wxOK | wxICON_INFORMATION);
    } else {
        wxMessageBox("Failed to send message.", "Error", wxOK | wxICON_ERROR);
    }
}
void UserDashboardFrame::OnViewNotifications(wxCommandEvent& event) {
    auto it = userTable.find(currentUser);
    if (it == userTable.end() || it->second.notificationQueue.empty()) {
        wxMessageBox("No notifications.", "Notifications", wxOK | wxICON_INFORMATION);
        return;
    }

    std::string notifText;
    auto& q = it->second.notificationQueue;  // reference to real queue

while (!q.empty()) {
    Notification notif = q.front();
    q.pop();

    notifText += "[" + notif.type + "] " + notif.message + "\n";
    notifText += "At: " + notif.timestamp + "\n\n";
}

   
    wxMessageBox(notifText, "Notifications", wxOK | wxICON_INFORMATION);
}

void UserDashboardFrame::OnUndoMessage(wxCommandEvent& event) {
    bool undone = undoLastSentMessage(currentUser);
    if (undone) {
        wxMessageBox("Last sent message has been undone successfully.", "Undo Message", wxOK | wxICON_INFORMATION);
    } else {
        wxMessageBox("No message to undo.", "Undo Message", wxOK | wxICON_WARNING);
    }
}

void UserDashboardFrame::OnFollowUser(wxCommandEvent& event) {
    wxTextEntryDialog dlg(this, "Enter the username to follow:", "Follow User");
    if (dlg.ShowModal() == wxID_OK) {
        std::string target = dlg.GetValue().ToStdString();
        bool success = followUser(currentUser, target);
        if (success) {
            wxMessageBox("You are now following " + target + ".", "Followed", wxOK | wxICON_INFORMATION);
        } else {
            wxMessageBox("Failed to follow user. They may not exist or you’re trying to follow yourself.", "Error", wxOK | wxICON_WARNING);
        }
    }
}

void UserDashboardFrame::OnUpdateBio(wxCommandEvent& event) {
    wxTextEntryDialog dlg(this, "Enter your new bio:", "Update Bio");
    if (dlg.ShowModal() == wxID_OK) {
        std::string newBio = dlg.GetValue().ToStdString();
        bool success = updateBio(currentUser, newBio);
        if (success) {
            wxMessageBox("Bio updated successfully!", "Success", wxOK | wxICON_INFORMATION);
        } else {
            wxMessageBox("Failed to update bio.", "Error", wxOK | wxICON_ERROR);
        }
    }
}
void UserDashboardFrame::OnUnfollowUser(wxCommandEvent& event) {
    wxTextEntryDialog dialog(this, "Enter the username to unfollow:", "Unfollow User");
    if (dialog.ShowModal() == wxID_OK) {
        std::string userToUnfollow = dialog.GetValue().ToStdString();
        bool success = unfollowUser(currentUser, userToUnfollow);
        wxString msg = success ? "You have unfollowed " + dialog.GetValue()
                               : "Unable to unfollow. Either user doesn't exist or you're not following them.";
        wxMessageBox(msg, "Unfollow User", wxOK | wxICON_INFORMATION);
    }
}
void UserDashboardFrame::OnSuggestUsernames(wxCommandEvent& event) {
    wxTextEntryDialog inputDialog(this, "Enter username prefix to search:", "Suggest Usernames");
    if (inputDialog.ShowModal() == wxID_OK) {
        wxString prefix = inputDialog.GetValue();
        std::string prefixStr = std::string(prefix.mb_str());

        std::vector<std::string> suggestions;
        usernameTrie.searchByPrefix(prefixStr, suggestions);

        if (suggestions.empty()) {
            wxMessageBox("No usernames found with prefix \"" + prefix + "\".", "Suggestions");
        } else {
            wxString msg = "Usernames starting with \"" + prefix + "\":\n";
            for (const auto& name : suggestions) {
                msg += "- " + wxString(name) + "\n";
            }
            wxMessageBox(msg, "Suggestions");
        }
    }
}
void UserDashboardFrame::OnPeopleYouMayKnow(wxCommandEvent& event) {
    SuggestPeopleYouMayKnow(this, currentUser);
}
