#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ctime>

using namespace std;

// --- Student 1: Data Structures & Encryption ---
struct User 
{
    string username;
    string password;
    string phone;
    string cnic;
    string registeredIP; 
    string answer1; // Pet name
    string answer2; // School name
    string answer3; // Favorite hobby
    string role; 
    int failCount = 0;
    bool isBlocked = false;
};

string encryptDecrypt(string data) {
    char key = 'K'; 
    string output = data;
    for (int i = 0; i < data.size(); i++)
        output[i] = data[i] ^ key;
    return output;
}

// --- Student 2: Time & Log Management ---
string getCurrentTime() {
    time_t now = time(0);
    string dt = ctime(&now);
    return dt.substr(0, dt.length() - 1);
}

void writeLog(string user, string status, string loc, string info) {
    string fileName = (status == "SUCCESS" || status == "SIGNUP" || status == "UNBLOCKED") ? "success_logs.txt" : "failure_logs.txt";
    ofstream outFile(fileName, ios::app);
    outFile << "[" << getCurrentTime() << "] User: " << user 
            << " | Status: " << status << " | IP: " << loc 
            << " | Info: " << info << endl;
    outFile.close();
}

// --- Student 3: Intrusion Prevention System (IPS) ---
vector<string> blacklistedIPs;
vector<string> blockedCNICs;

bool isIPBlocked(string loc) {
    for (int i = 0; i < blacklistedIPs.size(); i++) {
        if (blacklistedIPs[i] == loc) return true;
    }
    return false;
}

bool isCNICBlocked(string cnic) {
    for (int i = 0; i < blockedCNICs.size(); i++) {
        if (blockedCNICs[i] == cnic) return true;
    }
    return false;
}

bool detectIntrusion(string username, string currentLocation, int failedAttempts, string cnic = "", string expectedIP = "") {
    bool alert = false;
    
    if (expectedIP != "" && currentLocation != expectedIP) {
        cout << "\n[SECURITY WARNING] Login attempt from NEW IP Address: " << currentLocation << endl;
        writeLog(username, "IP_MISMATCH", currentLocation, "Attempt from unregistered IP");
        alert = true; 
    }

    if (failedAttempts >= 3) {
        cout << "\a\n[SECURITY ALERT] Brute Force detected for: " << username << endl;
        cout << "[IPS] CNIC " << cnic << " blacklisted due to Brute Force.\n";
        alert = true;
        blacklistedIPs.push_back(currentLocation);
        blockedCNICs.push_back(cnic); 
    }
    return alert;
}

// --- Student 4: Multi-Question Account Recovery ---
bool verifyIdentity(User &u) {
    string inPhone, inCNIC, a1, a2, a3;
    cout << "\n--- IDENTITY VERIFICATION REQUIRED (IP Change Detected) ---" << endl;
    cout << "Enter Phone: "; cin >> inPhone;
    cout << "Enter CNIC: "; cin >> inCNIC;
    cout << "Q1: What is your first pet's name? "; cin >> a1;
    cout << "Q2: What was the name of your primary school? "; cin >> a2;
    cout << "Q3: What is your favorite hobby? "; cin >> a3;

    if (inPhone == u.phone && inCNIC == u.cnic && a1 == u.answer1 && a2 == u.answer2 && a3 == u.answer3) {
        return true;
    }
    return false;
}

void handleUnblock(User &u) {
    if (verifyIdentity(u)) {
        u.isBlocked = false;
        u.failCount = 0;
        for(int i=0; i<blockedCNICs.size(); i++) {
            if(blockedCNICs[i] == u.cnic) {
                blockedCNICs.erase(blockedCNICs.begin() + i);
                break;
            }
        }
        cout << ">> Identity Confirmed. Account " << u.username << " is now UNBLOCKED!" << endl;
        writeLog(u.username, "UNBLOCKED", "Internal", "Full verification success");
    } else {
        cout << ">> [ERROR] Verification failed. Details do not match our records." << endl;
        writeLog(u.username, "RECOVERY_FAIL", "Internal", "Failed multi-question check");
    }
}

// --- Student 5: Log Analyzer & Administrative Menus ---
void displayLogs(string fileName, string title) {
    ifstream inFile(fileName);
    string line;
    cout << "\n--- " << title << " ---\n";
    while (getline(inFile, line)) {
        cout << line << endl;
    }
    inFile.close();
}

void adminMenu(User &currentAdmin) {
    int cmd;
    do {
        cout << "\n--- ADMIN DASHBOARD (" << currentAdmin.username << ") ---";
        cout << "\n1. View Security Logs (Success/Failure Selection)\n2. View Blacklisted CNICs m\n3. System Status\n4. Logout\nChoice: ";
        cin >> cmd;
        switch(cmd) 
        {
            case 1:
                int logType;
                cout << "1. View Successful Logins\n2. View Failed Attempts/Intrusions\nChoice: ";
                cin >> logType;
                if(logType == 1) displayLogs("success_logs.txt", "SUCCESSFUL LOGIN RECORDS");
                else displayLogs("failure_logs.txt", "SECURITY FAILURE RECORDS");
                break;
            case 2:
                cout << "\nCurrently Banned CNICs:\n";
                for(int i=0; i<blockedCNICs.size(); i++) cout << "- " << blockedCNICs[i] << endl;
                break;
            case 3: cout << "\nSystem Status: SECURE\nIPS Status: ACTIVE\n"; break;
            case 4: cout << "Exiting Admin Session...\n"; break;
            default: cout << "Invalid Input.\n";
        }
    } while (cmd != 4);
}

void userMenu(User &currentUser) {
    int cmd;
    do {
        cout << "\n--- USER PANEL (" << currentUser.username << ") ---";
        cout << "\n1. View Profile\n2. Request Account Unblock\n3. Logout\nChoice: ";
        cin >> cmd;
        switch(cmd) {
            case 1: 
                cout << "\n--- PROFILE ---" << endl;
                cout << "Username: " << currentUser.username << "\nPhone: " << currentUser.phone << "\nRole: " << currentUser.role << "\nRegistered IP: " << currentUser.registeredIP << endl; 
                break;
            case 2: handleUnblock(currentUser); break;
            case 3: cout << "Exiting User Session...\n"; break;
            default: cout << "Invalid Input.\n";
        }
    } while (cmd != 3);
}

// --- Main System Integration ---
int main() {
    vector<User> userDB;
    // UPDATED: Admin password is now encrypted so it matches the new system
    userDB.push_back({"admin", encryptDecrypt("123"), "00000000000", "0000000000000", "127.0.0.1", "none", "none", "none", "admin", 0, false});

    int choice;
    do {
        cout << "\n==================================";
        cout << "\n   SECURE IDS/IPS LOGIN SYSTEM";
        cout << "\n==================================";
        cout << "\n1. User Signup";
        cout << "\n2. User Login";
        cout << "\n3. Exit";
        cout << "\nChoice: "; cin >> choice;

        switch(choice) {
            case 1: {
                User newUser;
                cout << "Enter Username: "; cin >> newUser.username;
                cout << "Enter Password: "; cin >> newUser.password;
                // UPDATED: Encrypting password during Signup
                newUser.password = encryptDecrypt(newUser.password);
                
                do { 
                    cout << "Enter Phone No (11 characters): "; cin >> newUser.phone; 
                    if(newUser.phone.length() != 11) {
                        cout << "[Error] Phone number must be exactly 11 characters!\n";
                    }
                } while(newUser.phone.length() != 11);

                do {
                    cout << "Enter CNIC (13 characters): "; cin >> newUser.cnic;
                    if(newUser.cnic.length() != 13) {
                        cout << "[Error] CNIC must be exactly 13 characters!\n";
                    }
                    if(isCNICBlocked(newUser.cnic)) {
                        cout << "[Error] This CNIC is blacklisted.\n";
                        goto endSignup;
                    }
                } while(newUser.cnic.length() != 13);
                
                // IP Validation during Signup
                do {
                    cout << "Enter IP Address (7-15 characters): "; cin >> newUser.registeredIP;
                    if(newUser.registeredIP.length() < 7 || newUser.registeredIP.length() > 15) {
                        cout << "[Error] Invalid IP length! (Example: 1.1.1.1 to 255.255.255.255)\n";
                    }
                } while(newUser.registeredIP.length() < 7 || newUser.registeredIP.length() > 15);

                cout << "\n[SET SECURITY QUESTIONS]" << endl;
                cout << "1. What is your first pet's name? "; cin >> newUser.answer1;
                cout << "2. What was the name of your primary school? "; cin >> newUser.answer2;
                cout << "3. What is your favorite hobby? "; cin >> newUser.answer3;
                cout << "Enter Role (user/admin): "; cin >> newUser.role;

                if (newUser.role == "admin") {
                    string adminCode;
                    int codeAttempts = 0;
                    bool codeCorrect = false;
                    while (codeAttempts < 3) {
                        cout << "Enter Secret Admin Code: "; cin >> adminCode;
                        if (adminCode == "dslab") { codeCorrect = true; break; }
                        else { codeAttempts++; cout << "Wrong Code! Attempts: " << codeAttempts << "/3" << endl; }
                    }
                    if (!codeCorrect) {
                        cout << "[ALERT] Unauthorized Admin Signup. CNIC Blacklisted.\n";
                        blockedCNICs.push_back(newUser.cnic);
                        goto endSignup;
                    }
                }
                userDB.push_back(newUser);
                writeLog(newUser.username, "SIGNUP", newUser.registeredIP, "User registered");
                cout << "Signup Successful!\n";
                endSignup:;
                break;
            }
            case 2: {
                string u, p, currentIP;
                cout << "Username: "; cin >> u;
                bool found = false;
                for (int i = 0; i < userDB.size(); i++) {
                    if (userDB[i].username == u) {
                        found = true;
                        if (userDB[i].isBlocked) {
                            cout << "\n[!] ACCOUNT IS BLOCKED\n";
                            int postBlockChoice;
                            cout << "1. Attempt Unblock Now\n2. Return to Dashboard\nChoice: "; cin >> postBlockChoice;
                            if(postBlockChoice == 1) handleUnblock(userDB[i]);
                            break;
                        }

                        // IP Validation during Login
                        do {
                            cout << "Enter IP Address: "; cin >> currentIP;
                            if(currentIP.length() < 7 || currentIP.length() > 15) {
                                cout << "[Error] Invalid IP length!\n";
                            }
                        } while(currentIP.length() < 7 || currentIP.length() > 15);

                        if (isIPBlocked(currentIP)) {
                            cout << "[IPS] This IP is blacklisted. Access denied.\n";
                            break;
                        }

                        while (userDB[i].failCount < 3) {
                            cout << "Password: "; cin >> p;
                            // UPDATED: Encrypting the input 'p' to compare it with the stored encrypted password
                            if (userDB[i].password == encryptDecrypt(p)) {
                                if (currentIP != userDB[i].registeredIP) {
                                    detectIntrusion(u, currentIP, 0, userDB[i].cnic, userDB[i].registeredIP);
                                    if (!verifyIdentity(userDB[i])) {
                                        cout << "[ALERT] Security verification failed. Access Denied.\n";
                                        break;
                                    }
                                }
                                writeLog(u, "SUCCESS", currentIP, "Logged in");
                                userDB[i].failCount = 0;
                                if (userDB[i].role == "admin") adminMenu(userDB[i]);
                                else userMenu(userDB[i]);
                                break; 
                            } else {
                                userDB[i].failCount++;
                                writeLog(u, "FAIL", currentIP, "Wrong password attempt");
                                if (userDB[i].failCount >= 3) {
                                    userDB[i].isBlocked = true;
                                    detectIntrusion(u, currentIP, userDB[i].failCount, userDB[i].cnic, userDB[i].registeredIP);
                                    break;
                                }
                                cout << "Denied. Attempts remaining: " << (3 - userDB[i].failCount) << endl;
                            }
                        }
                        break;
                    }
                }
                if (!found) cout << "Username not found.\n";
                break;
            }
            case 3: cout << "System shutting down...\n"; break;
            default: cout << "Invalid Selection.\n";
        }
    } while (choice != 3);
    return 0;
}