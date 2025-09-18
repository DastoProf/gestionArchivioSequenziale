//questo codice sorgente gestisce un archivio organizzato ad accesso sequenziale
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
using namespace std;

int main() {
    // Apro in modalità append + input (per controllare se il file è vuoto)
    fstream file("studenti.txt", ios::in | ios::out | ios::app);

    if (!file) {
        cerr << "Errore nell'apertura del file!" << endl;
        return 1;
    }

    //scelta lettura/scrittura
    int scelta;
    cout << "inserire 1 per Scrivere sull'archivio, 2 per leggere, oppure un altro numero per selezionare un record specifico: ";
    cin >> scelta;
    cout << endl;

    if (scelta == 1) {

        int n;
        cout << "Quanti studenti vuoi inserire? ";
        cin >> n;

        for (int i = 0; i < n; i++) {
            int id;
            string nome, cognome, nascita, corso;

            cout << "\nStudente " << i + 1 << endl;
            cout << "ID: ";
            cin >> id;

            cout << "Nome: ";
            cin >> nome;

            cout << "Cognome: ";
            cin >> cognome;

            cout << "Data di nascita: ";
            cin >> nascita;

            cout << "Corso: ";
            cin >> corso;

            // scrittura su file con separatore di campi
            file << id <<",";
            file << nome << ",";
            file << cognome << ",";
            file << nascita << ",";
            file << corso << "\n";
        }
        cout << "\nDati aggiunti correttamente su studenti.txt" << endl;
    }
    else if (scelta == 2) {
        string rec;
        cout << "\n--- Contenuto di studenti.txt ---\n" << endl;
        // stampa nuova intestazione a video
        cout << "|  ID  |  Nome   |  Cognome   |   Nascita  |  Corso   |"
            << endl;

        string id, nome, cognome, nascita, corso;

        // lettura dei campi dal file
        while (getline(file, rec)) { 
            stringstream ss(rec);
            getline(ss, id, ',');
            getline(ss, nome, ',');
            getline(ss, cognome, ',');
            getline(ss, nascita, ',');
            getline(ss, corso, ',');

            cout << " " << id
                << " | " << nome
                << " | " << cognome
                << " | " << nascita
                << " | " << corso
                <<endl;
        }

    }
    else {
        string id, nome, cognome, nascita, corso;

        int numrec;
        cout << "inserisci il numero del record da leggere: ";
        cin >> numrec;
        cout << endl;

        string rec;
        for (int i = 0; i < numrec-1; i++) {
            if (!getline(file, rec)) {
                cout << "Errore, il record non esiste!" << endl;
                break;
            }
        }
        getline(file, id, ',');
        getline(file, nome, ',');
        getline(file, cognome, ',');
        getline(file, nascita, ',');
        getline(file, corso, ',');

        cout << " " << id
            << " | " << nome
            << " | " << cognome
            << " | " << nascita
            << " | " << corso
            << endl;
        //quindi per saltare ad un certo record bisogna visitare i precedenti
    }


    file.close();


    return 0;
}

/*
Come faccio ad aggiornare un record?
come faccio ad inserire un nuovo record in mezzo a 2 altri già esistenti?
come faccio a cancellare un record che non sia l'ultimo?

che succede se inserisco gli stessi dati per più record?
che succede se modifico il file studenti.txt direttamente?
*/
