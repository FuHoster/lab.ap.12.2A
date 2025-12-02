#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

// Перелік спеціальностей
enum Speciality { CS, IT, MATH_ECON, PHYS_IT, LABOR_ED };

// Структура студента для рівня А
struct StudentA {
    char surname[50];
    int course;
    Speciality speciality;
    int physics;
    int math;
    int informatics;
};

// Функція для введення студентів у файл
void inputStudentsA(const string& filename, int n) {
    ofstream fout(filename, ios::binary);
    if (!fout) {
        cout << "Error opening file for writing.\n";
        return;
    }

    for (int i = 0; i < n; ++i) {
        StudentA s;
        cout << "Student " << i + 1 << " surname: ";
        cin >> s.surname;
        cout << "Course: ";
        cin >> s.course;
        int spec;
        cout << "Speciality (0-CS,1-IT,2-MATH_ECON,3-PHYS_IT,4-LABOR_ED): ";
        cin >> spec;
        s.speciality = static_cast<Speciality>(spec);

        cout << "Physics grade: ";
        cin >> s.physics;
        cout << "Math grade: ";
        cin >> s.math;
        cout << "Informatics grade: ";
        cin >> s.informatics;

        fout.write(reinterpret_cast<char*>(&s), sizeof(StudentA));
    }

    fout.close();
}

// Функція для виведення файлу на екран
void displayFileA(const string& filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        cout << "Error opening file for reading.\n";
        return;
    }

    cout << left << setw(5) << "No"
        << setw(15) << "Surname"
        << setw(7) << "Course"
        << setw(15) << "Speciality"
        << setw(8) << "Physics"
        << setw(8) << "Math"
        << setw(10) << "Informatics" << endl;

    StudentA s;
    int count = 1;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(StudentA))) {
        cout << setw(5) << count
            << setw(15) << s.surname
            << setw(7) << s.course;

        string specStr;
        switch (s.speciality) {
        case CS: specStr = "CS"; break;
        case IT: specStr = "IT"; break;
        case MATH_ECON: specStr = "MATH_ECON"; break;
        case PHYS_IT: specStr = "PHYS_IT"; break;
        case LABOR_ED: specStr = "LABOR_ED"; break;
        }

        cout << setw(15) << specStr
            << setw(8) << s.physics
            << setw(8) << s.math
            << setw(10) << s.informatics
            << endl;

        count++;
    }

    fin.close();
}

// Функція для обчислення кількості оцінок з фізики
void countPhysicsGradesA(const string& filename, int& cnt5, int& cnt4, int& cnt3) {
    ifstream fin(filename, ios::binary);
    cnt5 = cnt4 = cnt3 = 0;

    if (!fin) return;

    StudentA s;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(StudentA))) {
        if (s.physics == 5) cnt5++;
        else if (s.physics == 4) cnt4++;
        else if (s.physics == 3) cnt3++;
    }

    fin.close();
}

// Функція для обчислення кількості студентів з високими оцінками
int countHighGradesStudentsA(const string& filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) return 0;

    int count = 0;
    StudentA s;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(StudentA))) {
        if ((s.physics == 4 || s.physics == 5) && (s.math == 4 || s.math == 5))
            count++;
    }

    fin.close();
    return count;
}

int main() {
    string filename;
    cout << "Enter filename: ";
    cin >> filename;

    int n;
    cout << "Number of students: ";
    cin >> n;

    inputStudentsA(filename, n);

    cout << "\nStudent Table (Level A):\n";
    displayFileA(filename);

    int cnt5, cnt4, cnt3;
    countPhysicsGradesA(filename, cnt5, cnt4, cnt3);
    cout << "\nPhysics grades count: 5 -> " << cnt5
        << ", 4 -> " << cnt4
        << ", 3 -> " << cnt3 << endl;

    int highGradeCount = countHighGradesStudentsA(filename);
    cout << "Students with high grades in Physics & Math: " << highGradeCount << endl;

    return 0;
}
