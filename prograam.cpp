#include "project school.cpp"

int main() {
    // Set console color
    system("color f0");
    cout<<"-----WELCOM TO OUR SCHOOL---- \n \n";
    cout<<" ---------////please choose if you want to login or not////--------\n";
    int choice;
    char uname[30], pass[30];

    while (true) {
        // Main Login Menu
        cout << "\n1. Login\n0. Exit\nChoice: "; 
        cin >> choice;
        if (choice == 0) break;

        cout << "User: ";
		 cin >> uname;
        cout << "Pass: ";
		 cin >> pass;

        // Admin Login (Hardcoded for initial admin)
        if (strcmp(uname, "abha") == 0 && strcmp(pass, "5599") == 0) {
            int a;
            do {
                cout << "\n---** ADMIN MENU **---\n"
                     << "1. Add Employee\n"
                     << "2. Toggle Status (Activate/Deactivate)\n"
                     << "3. showStats\n"
                     << "4. Remove Employee\n"
                                                                       <<"0. Logout\n Choice: ";
                cin >> a;
                if (a == 1) {
                    User nu; 
                    cout << "Name: ";
					 cin >> nu.username;
                    if (!isValidUser(nu.username)) continue; 
                    cout << "Pass: ";
					 cin >> nu.password;
                    cout << "Phone: "; 
					cin >> nu.phone;
                    if (!validatePhone(nu.phone)) { 
                        cout << "Invalid Phone! (Must be 9 digits starting with 71, 73, 77, or 78)" << endl; 
                        continue; 
                    }
                    strcpy(nu.type, "Employee"); 
                    nu.active = true;
                    ofstream f("User.dat", ios::binary | ios::app);
                    f.write((char*)&nu, sizeof(User)); 
                    f.close();
                    cout << "Employee Added Successfully." << endl;
                }
                else if (a == 2) toggleUserStatus();
                else if (a == 3) showStats();
                else if (a == 4) {
                    char target[30]; 
                    cout << "Username to remove: ";
				    cin >> target;
                    User u; 
                    ifstream in("User.dat", ios::binary); 
                    ofstream out("temp.dat", ios::binary);
                    bool found = false;
                    while (in.read((char*)&u, sizeof(User))) {
                        if (strcmp(u.username, target) != 0) 
                            out.write((char*)&u, sizeof(User));
                        else found = true;
                    }
                    in.close(); out.close(); 
                    remove("User.dat"); //delet old file
                    rename("temp.dat", "User.dat");//main file
                    if(found) cout << "Employee removed." << endl;
                    else cout << "Employee not found." << endl;
                }
            } while (a != 0);
        } else {
            // Employee Login Check
            User u;
			 bool fnd = false;
            ifstream f("User.dat", ios::binary);
            while (f.read((char*)&u, sizeof(User)))
                if (strcmp(u.username, uname) == 0 && strcmp(u.password, pass) == 0 && u.active) 
                    fnd = true;
            f.close();
            
            if (fnd) {
                int e;
                do {
                    cout << "\n---** EMPLOYEE MENU** ---\n"
                         << "1. Add Student\n"
                         << "2. Update Student\n"
                         << "3. Delete Student\n"
                         << "4. Search Student\n"
                         << "5. Academic Reports\n"
                         
                         << "0. Logout\nChoice: ";
                    cin >> e;
                    if (e == 1) {
                        Student s; 
                        cout << "ID: "; 
						cin >> s.id;
                        cout << "Name: "; 
						cin.ignore(); 
						cin.getline(s.name, 50);
                        cout << "Class: ";
					    cin >> s.className;
                        cout << "Avg: "; 
						cin >> s.average;
                        ofstream out("students.dat", ios::binary | ios::app);
                        out.write((char*)&s, sizeof(Student)); 
                        out.close();
                        cout << "Student added successfully." << endl;
                    }
                    else if (e == 2) updateStudent();
                    else if (e == 3) {
                        int id; 
                        cout << "ID to delete: "; 
						cin >> id; 
                        Student s;
                        ifstream in("students.dat", ios::binary); 
                        ofstream out("t.dat", ios::binary);
                        bool found = false;
                        while (in.read((char*)&s, sizeof(Student))) {
                            if (s.id != id) 
                                out.write((char*)&s, sizeof(Student));
                            else found = true;
                        }
                        in.close(); out.close(); 
                        remove("students.dat"); 
                        rename("t.dat", "students.dat");
                        if(found) cout << "Student deleted." << endl;
                        else cout << "Student not found." << endl;
                    }
                    else if (e == 4) searchStudent();
                    else if (e == 5) displayAcademicReport();
                   
                } while (e != 0);
            } else cout << "Access Denied! (Wrong credentials or inactive account)" << endl;
        }
    }
    return 0;
}

