#include <iostream>
#include <string>
#include <vector>
#include <chrono>

using namespace std;
using namespace std::chrono;

void solve() {
    string target;
    // Notre alphabet complet (Majuscules, minuscules, chiffres, symboles)
    string charset = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()";
    
    cout << "=== DECRYPTEUR UNIVERSEL ===" << endl;
    cout << "Entrez le mot de passe : ";
    cin >> target;

    auto start = high_resolution_clock::now();
    vector<int> indices(1, 0);
    long long attempts = 0;
    bool found = false;

    while (!found) {
        string guess = "";
        for (int idx : indices) guess += charset[idx];

        attempts++;
        
        // On affiche seulement tous les 10 millions pour ne pas ralentir le CPU
        if (attempts % 10000000 == 0) {
            cout << "Tentatives : " << attempts << " | Actuel : " << guess << "\r" << flush;
        }

        if (guess == target) {
            auto stop = high_resolution_clock::now();
            auto duration = duration_cast<seconds>(stop - start);
            cout << "\n\n[SUCCES] Trouve : " << guess << endl;
            cout << "Tentatives : " << attempts << endl;
            cout << "Temps : " << duration.count() << " secondes" << endl;
            found = true;
        }

        // Logique de progression simple
        int pos = indices.size() - 1;
        while (pos >= 0 && !found) {
            indices[pos]++;
            if (indices[pos] < charset.length()) break;
            indices[pos] = 0;
            if (pos == 0) indices.insert(indices.begin(), 0);
            pos--;
        }
    }
}

int main() {
    solve();
    return 0;
}