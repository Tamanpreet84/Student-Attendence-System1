#include <iostream>
#include <unordered_map>
#include <vector>
#include <ctime>
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <sstream>

using namespace std;

struct Student {
    string name;
    string course;
    vector<string> attendance_dates;
    double attendance_percentage;
};

unordered_map<string, Student> students;

string get_current_date() {
    time_t now = time(0);
    tm *ltm = localtime(&now);
    
    char date[11];
    sprintf(date, "%04d-%02d-%02d",
            1900 + ltm->tm_year,
            1 + ltm->tm_mon,
            ltm->tm_mday);
    return string(date);
}

void save_data() {
    ofstream file("attendance_data.txt");
    for (const auto& pair : students) {
        file << pair.first << "," << pair.second.name << "," << pair.second.course << ",";
        for (const string& date : pair.second.attendance_dates) {
            file << date << ";";
        }
        file << "\n";
    }
    file.close();
    cout << "✅ Data saved successfully!\n";
}

void load_data() {
    ifstream file("attendance_data.txt");
    if (!file) return;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string roll, name, course, dates;
        getline(ss, roll, ',');
        getline(ss, name, ',');
        getline(ss, course, ',');
        getline(ss, dates);

        Student student;
        student.name = name;
        student.course = course;

        stringstream dates_ss(dates);
        string date;
        while (getline(dates_ss, date, ';')) {
            if (!date.empty()) {
                student.attendance_dates.push_back(date);
            }
        }

        students[roll] = student;
    }
    file.close();
}

void add_student() {
    string roll, name, course;
    cout << "Enter roll number: ";
    getline(cin, roll);
    
    if (students.find(roll) != students.end()) {
        cout << "❌ Student already exists!\n";
        return;
    }

    cout << "Enter student name: ";
    getline(cin, name);
    cout << "Enter course: ";
    getline(cin, course);

    Student student;
    student.name = name;
    student.course = course;
    students[roll] = student;

    cout << "✅ Student added successfully!\n";
    save_data();
}

void mark_attendance() {
    string roll;
    cout << "Enter roll number: ";
    getline(cin, roll);

    if (students.find(roll) == students.end()) {
        cout << "❌ Student not found!\n";
        return;
    }

    string today = get_current_date();
    auto& student = students[roll];

    if (find(student.attendance_dates.begin(), student.attendance_dates.end(), today) == student.attendance_dates.end()) {
        student.attendance_dates.push_back(today);
        cout << "✅ Attendance marked for " << student.name << " (Roll No. " << roll << ") on " << today << "\n";
        save_data();
    } else {
        cout << "⚠️ Attendance already marked today for " << student.name << "\n";
    }
}

void view_attendance() {
    string roll;
    cout << "Enter roll number: ";
    getline(cin, roll);

    if (students.find(roll) == students.end()) {
        cout << "❌ Student not found!\n";
        return;
    }

    const auto& student = students[roll];
    cout << "\n📋 Attendance Report\n";
    cout << "Name: " << student.name << "\n";
    cout << "Course: " << student.course << "\n";
    cout << "Total Days Present: " << student.attendance_dates.size() << "\n";
    
    // Calculate attendance percentage (assuming 75% is required)
    time_t now = time(0);
    tm *ltm = localtime(&now);
    int current_month = 1 + ltm->tm_mon;
    int total_working_days = current_month * 20; // Assuming 20 working days per month
    double percentage = (student.attendance_dates.size() * 100.0) / total_working_days;
    
    cout << "Attendance Percentage: " << fixed << setprecision(2) << percentage << "%\n";
    if (percentage < 75.0) {
        cout << "⚠️ Warning: Attendance below 75%!\n";
    }

    cout << "\nAttendance Dates:\n";
    for (const auto& date : student.attendance_dates) {
        cout << " - " << date << "\n";
    }
}

void generate_report() {
    cout << "\n📊 Attendance Report for All Students\n";
    cout << setw(15) << "Roll No." << setw(20) << "Name" << setw(15) << "Course" 
         << setw(15) << "Days Present" << setw(15) << "Percentage" << "\n";
    cout << string(80, '-') << "\n";

    for (const auto& pair : students) {
        const string& roll = pair.first;
        const auto& student = pair.second;
        
        time_t now = time(0);
        tm *ltm = localtime(&now);
        int current_month = 1 + ltm->tm_mon;
        int total_working_days = current_month * 20;
        double percentage = (student.attendance_dates.size() * 100.0) / total_working_days;

        cout << setw(15) << roll
             << setw(20) << student.name
             << setw(15) << student.course
             << setw(15) << student.attendance_dates.size()
             << setw(15) << fixed << setprecision(2) << percentage << "%\n";
    }
}

int main() {
    load_data();

    while (true) {
        cout << "\n=== Student Attendance System ===\n";
        cout << "1. Add New Student\n";
        cout << "2. Mark Attendance\n";
        cout << "3. View Student Attendance\n";
        cout << "4. Generate Report\n";
        cout << "5. Exit\n";
        cout << "Enter your choice (1-5): ";

        string choice;
        getline(cin, choice);

        if (choice == "1") {
            add_student();
        } else if (choice == "2") {
            mark_attendance();
        } else if (choice == "3") {
            view_attendance();
        } else if (choice == "4") {
            generate_report();
        } else if (choice == "5") {
            cout << "👋 Thank you for using Student Attendance System!\n";
            break;
        } else {
            cout << "❗ Invalid choice. Please try again.\n";
        }
    }

    return 0;
}
