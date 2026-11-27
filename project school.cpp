#ifndef LIB_H
#define LIB_H

#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
using namespace std;

// Structure for User data//
struct User {
    char username[30];
    char password[30];
    char type[20]; 
    char phone[15];
    bool active; 
};

// Structure for Student data//
struct Student {
    int id;
    char name[50];
    char className[20];
    float average;
};

// Validate phone number
bool validatePhone(char* phone) {
    char* p = phone;
    if (strlen(p) != 9) return false;
    if (*p == '7' && (*(p+1) == '1' || *(p+1) == '3' || *(p+1) == '7' || *(p+1) == '8')) {
        for(int i = 0; i < 9; i++) {
            if(!isdigit(*(p+i))) return false;
        }
        return true;
    }
    return false;
}

// Validate username (letters only + unique)
bool isValidUser(char* uname) {
    for(int i = 0; i < strlen(uname); i++) {
        if(!isalpha(uname[i])) {
            cout << "Invalid Username! (Must contain only letters, no digits or symbols)" << endl;
            return false;
        }
    }

    User u;
    ifstream f("User.dat", ios::binary);
    if (!f) return true;
    while (f.read((char*)&u, sizeof(User))) {
        if (strcmp(u.username, uname) == 0) {
            cout << "The username is found" << endl;
            f.close();
            return false;
        }
    }
    f.close();
    return true;
}

// Toggle user status//
void toggleUserStatus() {
    char name[30]; 
    cout << "Enter Username to toggle: "; 
	cin >> name;
    fstream f("User.dat", ios::binary | ios::in | ios::out);
    if (!f) { cout << "File error!" << endl; 
	return; }
    User u; 
	bool found = false;
    while (f.read((char*)&u, sizeof(User))) {
        if (strcmp(u.username, name) == 0) {
            u.active = !u.active;
            f.seekp(-(int)sizeof(User), ios::cur);
            f.write((char*)&u, sizeof(User));
            cout << "User " << name << " status is now: " << (u.active ? "Active" : "Inactive") << endl;
            found = true;
			 break;
        }
    }
    f.close();
    if(!found) cout << "User not found!" << endl;
}

// Update student
void updateStudent() {
    int id;
	 cout << "Student ID to update: "; 
	 cin >> id;
	 //OPEN FILE TO READ AND  write//
    fstream f("students.dat", ios::binary | ios::in | ios::out);
    if (!f){cout<<"file error"<<endl; return;
	}
    Student s;
	 bool found = false;
    while (f.read((char*)&s, sizeof(Student))) {
        if (s.id == id) {
            cout << "New Name: "; 
			cin.ignore(); 
			cin.getline(s.name, 50);
            cout << "New Class: ";
			 cin >> s.className;
            cout << "New Average: "; 
			cin >> s.average;
            f.seekp(-(int)sizeof(Student), ios::cur);
            f.write((char*)&s, sizeof(Student));
            found = true;
			 break;
        }
    }
    f.close();
    if (found) cout << "Updated successfully." << endl;
    else cout << "Student not found." << endl;
}

// Search student
void searchStudent() {
    int sid;
	 cout << "Enter Student ID to search: ";
	  cin >> sid;
    Student s; 
	ifstream file("students.dat", ios::binary);
    bool fnd = false;
    while (file.read((char*)&s, sizeof(Student))) {
        if (s.id == sid) {
            cout << "\n--- Student Record ---\n";
            cout << "ID: " << s.id << "\n Name: " << s.name << "\n Class: " << s.className << "\n Avg: " << s.average << "%" << endl;
            fnd = true; break;
        }
    }
    if (!fnd) cout << "Student not found." << endl;
    file.close();
}



// Academic report
void displayAcademicReport() {
    Student s;
	 ifstream in("students.dat", ios::binary);
    if (!in) { cout << "No student records found!" << endl; 
	return; }
    
    int excellent=0, veryGood=0, good=0, pass=0, fail=0, totalStudents=0;
    cout << "\n==================== ACADEMIC REPORT ====================\n";
    cout << "ID \t Name\t Class \t Avg \t Grade\n";
    cout << "---------------------------------------------------------\n";
    while(in.read((char*)&s, sizeof(Student))) {
        string grade;
        if (s.average >= 90) { grade = "Excellent"; excellent++; }
        else if (s.average >= 80) { grade = "Very Good"; veryGood++; }
        else if (s.average >= 70) { grade = "Good"; good++; }
        else if (s.average >= 50) { grade = "Pass"; pass++; }
        else { grade = "Fail"; fail++; }
        cout << s.id << "\t" << s.name << "\t" << s.className << "\t" << s.average << "%\t" << grade << endl;
        totalStudents++;
    }
    in.close();
    cout << "=========================================================\n";
    cout << "Statistics:\n";
    cout << "- Excellent: " << excellent << endl;
    cout << "- Very Good: " << veryGood << endl;
    cout << "- Good     : " << good << endl;
    cout << "- Pass     : " << pass << endl;
    cout << "- Fail     : " << fail << endl;
    cout << "Total Students: " << totalStudents << endl;
    cout << "=========================================================\n";
}

// Show system stats//
void showStats() {
    User u; 
	Student s; 
	int uC=0, sC=0;
    ifstream f1("User.dat", ios::binary);
	 while(f1.read((char*)&u, sizeof(User))) uC++;
	  f1.close();
    ifstream f2("students.dat", ios::binary);
	 while(f2.read((char*)&s, sizeof(Student))) sC++; 
	 f2.close();
    cout << "Total Employees: " << uC <<endl;
	cout << "Total Students: " << sC << endl;
}

#endif

