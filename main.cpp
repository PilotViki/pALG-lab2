#include <iostream>
#include <fstream>
#include <random>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>

using namespace std;

int main() {
    vector<int> dimensiuni = {1000, 10000, 100000, 1000000};
    vector<string> tipuri = {"lista", "coada", "stiva"};

    ofstream raport("REZULTATE.txt");
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(0, 1000000);

    for (int n : dimensiuni) {
        for (string tip : tipuri) {

            cout << "generare vector " << tip << " de dim " << n << "... ";
            vector<int> v(n);
            for (int i = 0; i < n; ++i) {
                v[i] = dis(gen);
            }


            string nume_fisier = "viki_" + tip + "_" + to_string(n) + ".txt";


            ofstream fisier(nume_fisier);
            if (fisier.is_open()) {
                for (int i = 0; i < n; ++i) {
                    fisier << v[i] << (i < n - 1 ? " " : "");
                }
                fisier.close();
                cout << "Salvat: " << nume_fisier << endl;
            }

            vector<int> v_read(n);
            ifstream f_in(nume_fisier);
            if (f_in.is_open()) {
                auto start = chrono::high_resolution_clock::now();

                for (int i = 0; i < n; ++i) {
                    f_in >> v_read[i];
                }

                auto end = chrono::high_resolution_clock::now();
                f_in.close();

                chrono::duration<double> duration = end - start;

                if (raport.is_open()) {
                    raport << "Structura: " << tip << " | Dimensiune: " << n << "\n";
                    raport << "Timp executie citire: " << fixed << setprecision(6) << duration.count() << " sec\n";
                    raport << "------------------------------------------\n";
                }
                cout << "Citire finalizata in " << duration.count() << " sec\n\n";
            }
        }
    }

    raport.close();
    return 0;
}
