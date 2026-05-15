#include "beckend.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <wx/msgdlg.h>

std::unordered_map<std::string, User> userTable;
std::unordered_map<std::string, std::vector<std::string>> userConnections;
std::vector<Post> allPosts;
int globalPostId = 1;
std::string currentLoggedInUser = "";
int globalMessageId = 1;  // Initialize message ID counter
int globalNotificationId = 1;  // Similarly for notifications if you haven't yet



std::string getCurrentTimestamp() {
    time_t now = time(0);
    std::string timestamp = ctime(&now);
    timestamp.erase(std::remove(timestamp.begin(), timestamp.end(), '\n'), timestamp.end());
    return timestamp;
}
bool registerUser(const std::string& uname, const std::string& email, const std::string& pass) {
    if (userTable.find(uname) != userTable.end()) {
        return false;  // username exists
    }
    User newUser;
    newUser.username = uname;
    newUser.email = email;
    newUser.password = pass;  // no hashing
    userTable[uname] = newUser;
    saveUsersToFile();
    return true;  // success
}

bool loginUser(const std::string& uname, const std::string& pass) {
    if (userTable.find(uname) == userTable.end()) {
        std::cout << "User not found.\n";
        return false;
    }
    if (userTable[uname].password != pass) {
        std::cout << "Incorrect password.\n";
        return false;
    }
    std::cout << "Welcome, " << uname << "!\n";
    return true;
}


void saveUsersToFile() {
    std::ofstream out("users.txt");
    for (const auto& pair : userTable) {
        const User& u = pair.second;
        out << u.username << "," << u.email << "," << u.password << "," << u.bio << "\n";
    }
    out.close();
}
#include <algorithm>
#include <cctype>
#include <unordered_set>

std::string trim(const std::string& s) {
    auto start = s.begin();
    while (start != s.end() && std::isspace(*start)) ++start;
    auto end = s.end();
    do {
        --end;
    } while (std::distance(start, end) > 0 && std::isspace(*end));
    return std::string(start, end + 1);
}


void loadUsersFromFile() {
    std::ifstream in("users.txt");
    std::string line;
    while (getline(in, line)) {
        std::stringstream ss(line);
        std::string uname, email, pass, bio;
        getline(ss, uname, ',');
        getline(ss, email, ',');
        getline(ss, pass, ',');
        getline(ss, bio);

        uname = trim(uname);
        email = trim(email);
        pass = trim(pass);
        bio = trim(bio);

        userTable[uname] = {uname, email, pass, bio};
    }
    in.close();
}

void savePostsToFile() {
    std::ofstream out("posts.txt");
    for (const Post& p : allPosts) {
        out << p.id << "," << p.username << "," << p.content << "," << p.likes << "," << p.timestamp << "\n";
    }
    out.close();
}

void loadPostsFromFile() {
    std::ifstream in("posts.txt");
    std::string line;
    while (getline(in, line)) {
        std::stringstream ss(line);
        Post p;
        std::string likes;
        getline(ss, line, ','); p.id = stoi(line);
        getline(ss, p.username, ',');
        getline(ss, p.content, ',');
        getline(ss, likes, ','); p.likes = stoi(likes);
        getline(ss, p.timestamp);
        allPosts.push_back(p);
        userTable[p.username].posts.push_back(p);
    }
    in.close();
}

void createPost(const std::string& uname, const std::string& content) {
    Post newPost = {globalPostId++, uname, content, 0, getCurrentTimestamp()};
    userTable[uname].posts.push_back(newPost);
    allPosts.push_back(newPost);
    savePostsToFile();
}
bool likePost(const std::string& uname, int postId) {
    for (Post& p : allPosts) {
        if (p.id == postId) {
            p.likes++;
            savePostsToFile();
            return true;
        }
    }
    return false;
}


bool sendMessage(const std::string& sender, const std::string& receiver, const std::string& content) {
    if (userTable.find(receiver) == userTable.end()) {
        return false;  // receiver not found
    }
    Message msg = {globalMessageId++, sender, receiver, content, getCurrentTimestamp()};
    userTable[sender].messageStack.push(msg);
    userTable[sender].sentMessages.push(msg);
    userTable[receiver].messageStack.push(msg);
    Notification notif = {globalNotificationId++, "Message", "New message from " + sender, getCurrentTimestamp()};
    userTable[receiver].notificationQueue.push(notif);
    return true;  // message sent successfully
}


bool undoLastSentMessage(const std::string& uname) {
    if (userTable[uname].sentMessages.empty()) {
        return false;  // No sent messages to undo
    }

    Message lastMsg = userTable[uname].sentMessages.top();
    userTable[uname].sentMessages.pop();

    // Remove from sender's message stack
    std::stack<Message>& senderStack = userTable[uname].messageStack;
    std::stack<Message> temp;
    while (!senderStack.empty() && senderStack.top().id != lastMsg.id) {
        temp.push(senderStack.top());
        senderStack.pop();
    }
    if (!senderStack.empty()) senderStack.pop();
    while (!temp.empty()) {
        senderStack.push(temp.top());
        temp.pop();
    }

    // Remove from receiver's message stack
    std::stack<Message>& receiverStack = userTable[lastMsg.receiver].messageStack;
    while (!receiverStack.empty() && receiverStack.top().id != lastMsg.id) {
        temp.push(receiverStack.top());
        receiverStack.pop();
    }
    if (!receiverStack.empty()) receiverStack.pop();
    while (!temp.empty()) {
        receiverStack.push(temp.top());
        temp.pop();
    }

    // Remove corresponding notification
    std::queue<Notification>& notifQ = userTable[lastMsg.receiver].notificationQueue;
    std::queue<Notification> newNotifQ;
    while (!notifQ.empty()) {
        Notification n = notifQ.front();
        notifQ.pop();
        if (n.message != "New message from " + uname || n.timestamp != lastMsg.timestamp) {
            newNotifQ.push(n);
        }
    }
    notifQ = newNotifQ;

    return true;  // Message undone successfully
}
bool updateBio(const std::string& uname, const std::string& newBio) {
    if (userTable.find(uname) == userTable.end()) {
        return false; // User not found
    }
    userTable[uname].bio = newBio;
    return true; // Bio updated
}
bool followUser(const std::string& follower, const std::string& followee) {
    if (userTable.find(follower) == userTable.end() || userTable.find(followee) == userTable.end()) {
        return false; // One of the users doesn't exist
    }
    if (follower == followee) return false; // Can't follow self
    userTable[followee].followers.insert(follower);
    return true; // Follow successful
}
bool unfollowUser(const std::string& follower, const std::string& followee) {
    if (userTable.find(followee) == userTable.end()) {
        return false; // user doesn't exist
    }

    auto& followingList = userTable[follower].following;
    auto it = std::find(followingList.begin(), followingList.end(), followee);
    if (it != followingList.end()) {
        followingList.erase(it);
        return true; // unfollowed successfully
    }
    return false; // wasn't following
}

void SuggestPeopleYouMayKnow(wxWindow* parent, const std::string& currentUser) {
    std::unordered_set<std::string> visited;
    std::queue<std::pair<std::string, int>> q;
    std::unordered_set<std::string> suggestions;

    q.push({currentUser, 0});
    visited.insert(currentUser);

    while (!q.empty()) {
        auto [user, depth] = q.front(); q.pop();
        if (depth >= 2) continue;

        for (const std::string& neighbor : userConnections[user]) {
            if (visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                q.push({neighbor, depth + 1});

                if (depth == 1 &&
                    std::find(userConnections[currentUser].begin(),
                              userConnections[currentUser].end(),
                              neighbor) == userConnections[currentUser].end()) {
                    suggestions.insert(neighbor);
                }
            }
        }
    }

    if (suggestions.empty()) {
        wxMessageBox("No new suggestions available.", "People You May Know", wxOK | wxICON_INFORMATION, parent);
    } else {
        wxString msg = "People you may know:\n";
        for (const auto& suggestion : suggestions) {
            msg += "- " + suggestion + "\n";
        }

        wxMessageBox(msg, "People You May Know", wxOK | wxICON_INFORMATION, parent);
    }
}