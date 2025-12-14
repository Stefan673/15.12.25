#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

struct Student {
    int matricola;
    string nume;
    string prenume;
    float note_mate[3];
    float note_fiz[3];
    float note_info[3];
    float med_mate;
    float med_fiz;
    float med_info;
    float med_gen;
};

int main() {
    ifstream fin("studenti.txt");

    int n;
    fin >> n;

    Student s[100];

    for (int i = 0; i < n; i++) {
        fin >> s[i].matricola >> s[i].nume >> s[i].prenume;

        float suma = 0;
        for (int j = 0; j < 3; j++) {
            fin >> s[i].note_mate[j];
            suma = suma + s[i].note_mate[j];
        }
        s[i].med_mate = suma / 3.0;

        suma = 0;
        for (int j = 0; j < 3; j++) {
            fin >> s[i].note_fiz[j];
            suma = suma + s[i].note_fiz[j];
        }
        s[i].med_fiz = suma / 3.0;

        suma = 0;
        for (int j = 0; j < 3; j++) {
            fin >> s[i].note_info[j];
            suma = suma + s[i].note_info[j];
        }
        s[i].med_info = suma / 3.0;

        s[i].med_gen = (s[i].med_mate + s[i].med_fiz + s[i].med_info) / 3.0;
    }
    fin.close();

    cout << "1.1 LISTA STUDENTI" << endl;
    cout << left << setw(10) << "Matricola" << setw(15) << "Nume" << setw(8) << "MediaG" << endl;
    for (int i = 0; i < n; i++) {
        cout << left << setw(10) << s[i].matricola
             << setw(15) << s[i].nume
             << fixed << setprecision(2) << setw(8) << s[i].med_gen << endl;
    }
    cout << endl;

    int sub4 = 0, intre4_6 = 0, intre6_8 = 0, peste8 = 0;
    for (int i = 0; i < n; i++) {
        if (s[i].med_gen < 4.00) sub4++;
        else if (s[i].med_gen <= 6.00) intre4_6++;
        else if (s[i].med_gen <= 8.00) intre6_8++;
        else peste8++;
    }
    cout << "1.3 STATISTICA MEDII" << endl;
    cout << "Sub 4.00: " << sub4 << endl;
    cout << "4.01 - 6.00: " << intre4_6 << endl;
    cout << "6.01 - 8.00: " << intre6_8 << endl;
    cout << "8.01 - 10.00: " << peste8 << endl << endl;

    int nepromovati = 0;
    for (int i = 0; i < n; i++) {
        bool picat = false;
        for (int j = 0; j < 3; j++) {
            if (s[i].note_mate[j] < 5 || s[i].note_fiz[j] < 5 || s[i].note_info[j] < 5) {
                picat = true;
            }
        }
        if (picat) nepromovati++;
    }
    cout << "1.4 STUDENTI NEPROMOVATI: " << nepromovati << endl << endl;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (s[j].matricola > s[j+1].matricola) {
                Student temp = s[j];
                s[j] = s[j+1];
                s[j+1] = temp;
            }
        }
    }

    cout << "1.5 ORDONAT DUPA MATRICOLA" << endl;
    for (int i = 0; i < n; i++) {
        cout << s[i].matricola << " " << s[i].nume << endl;
    }
    cout << endl;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (s[j].med_gen > s[j+1].med_gen) {
                Student temp = s[j];
                s[j] = s[j+1];
                s[j+1] = temp;
            }
        }
    }

    cout << "1.6 MEDIA > 5 (ORDONAT DUPA MEDIE)" << endl;
    for (int i = 0; i < n; i++) {
        if (s[i].med_gen > 5.00) {
            cout << s[i].nume << " - Media: " << s[i].med_gen << endl;
        }
    }
    cout << endl;

    Student picati[100];
    int k = 0;
    for(int i = 0; i < n; i++) {
        if(s[i].med_gen < 5.00) {
            picati[k] = s[i];
            k++;
        }
    }

    for (int i = 0; i < k - 1; i++) {
        for (int j = 0; j < k - i - 1; j++) {
            if (picati[j].nume > picati[j+1].nume) {
                Student temp = picati[j];
                picati[j] = picati[j+1];
                picati[j+1] = temp;
            }
        }
    }

    cout << "1.7 MEDIA < 5 (ALFABETIC)" << endl;
    for (int i = 0; i < k; i++) {
        cout << picati[i].nume << " - Media: " << picati[i].med_gen << endl;
    }

    return 0;
}
