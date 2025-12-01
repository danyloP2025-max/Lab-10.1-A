#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

enum Specialization {
    COMPUTER_SCIENCE,
    INFORMATICS,
    MATH_ECON,
    PHYS_INF,
    LABOR_TRAINING
};

string SpecToString(Specialization s) {
    switch (s) {
    case COMPUTER_SCIENCE: return "Computer Science";
    case INFORMATICS: return "Informatics";
    case MATH_ECON: return "Math & Economics";
    case PHYS_INF: return "Physics & Informatics";
    case LABOR_TRAINING: return "Labor Training";
    }
    return "";
}

struct Student {
    string surname;
    int course;
    Specialization spec;
    int physics;
    int math;
    int informatics;
};

void InputStudents(Student* arr, int n) {
    for (int i = 0; i < n; i++) {
        cout << "\nStudent #" << i + 1 << ":\n";
        cout << "Surname: ";
        cin >> arr[i].surname;
        cout << "Course: ";
        cin >> arr[i].course;

        int sp;
        cout << "Specialization (0-CS, 1-Inf, 2-ME, 3-PI, 4-LT): ";
        cin >> sp;
        arr[i].spec = (Specialization)sp;

        cout << "Physics grade: ";
        cin >> arr[i].physics;
        cout << "Math grade: ";
        cin >> arr[i].math;
        cout << "Informatics grade: ";
        cin >> arr[i].informatics;
    }
}

void PrintTable(const Student* arr, int n) {
    cout << "\n==================== Students Table ====================\n";
    cout << left
        << setw(5) << "No"
        << setw(15) << "Surname"
        << setw(6) << "Course"
        << setw(22) << "Specialization"
        << setw(8) << "Phys"
        << setw(10) << "Math"
        << setw(12) << "Inf" << endl;

    cout << string(80, '-') << endl;

    for (int i = 0; i < n; i++) {
        cout << setw(5) << i + 1
            << setw(15) << arr[i].surname
            << setw(6) << arr[i].course
            << setw(22) << SpecToString(arr[i].spec)
            << setw(8) << arr[i].physics
            << setw(10) << arr[i].math
            << setw(12) << arr[i].informatics
            << endl;
    }
}

int CountLowAverage(const Student* arr, int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        double avg = (arr[i].physics + arr[i].math + arr[i].informatics) / 3.0;
        if (avg < 4) count++;
    }
    return count;
}

string FindLowestAvgSubject(const Student* arr, int n) {
    double sumPhys = 0, sumMath = 0, sumInf = 0;
    for (int i = 0; i < n; i++) {
        sumPhys += arr[i].physics;
        sumMath += arr[i].math;
        sumInf += arr[i].informatics;
    }

    double avgPhys = sumPhys / n;
    double avgMath = sumMath / n;
    double avgInf = sumInf / n;

    double minVal = avgPhys;
    string result = "Physics";

    if (avgMath < minVal) { minVal = avgMath; result = "Mathematics"; }
    if (avgInf < minVal) { minVal = avgInf; result = "Informatics"; }

    return result;
}

int main() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;

    Student* arr = new Student[n];

    InputStudents(arr, n);
    PrintTable(arr, n);

    cout << "\nStudents with average < 4: "
        << CountLowAverage(arr, n) << endl;

    cout << "Subject with lowest average: "
        << FindLowestAvgSubject(arr, n) << endl;

    delete[] arr;
    return 0;
}

