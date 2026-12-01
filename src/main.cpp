#include"GestioneStudenti.hpp"
#include <iostream>
#include <thread>

std::mutex coutMtx;

void utenteInserisce(GestioneStudenti& gestione, Studente studente) {
    const std::string nome = studente.getNome();
    const std::string matricola = studente.getMatricola();
    auto result = gestione.inserisciStudente(std::move(studente));
    std::lock_guard<std::mutex> lock(coutMtx);
    if (result) {
        std::cout << "Studente inserito: " << nome << ", Matricola: " << matricola << "\n";
    } else {
        std::cout << "Errore inserimento studente: " << result.error() << "\n";
    }
}

void utenteCerca(GestioneStudenti& gestione, const std::string& matricola) {
    auto studenteOpt = gestione.cercaStudente(matricola);
    std::lock_guard<std::mutex> lock(coutMtx);
    if (studenteOpt) {
        const Studente& studente = **studenteOpt;
        std::cout << "Studente trovato: " << studente.getNome() << ", Matricola: " << studente.getMatricola() << "\n";
    } else {
        std::cout << "Studente con matricola " << matricola << " non trovato.\n";
    }
}

int main() {
    GestioneStudenti gestione;

    std::thread t1(utenteInserisce, std::ref(gestione), Studente("Mario", "Mario", "12345", std::vector<int>{28, 30, 27}));
    std::thread t2(utenteInserisce, std::ref(gestione), Studente("Luigi", "Mario", "12346", std::vector<int>{25, 29, 30}));
    std::thread t3(utenteInserisce, std::ref(gestione), Studente("Giovanni", "Giametta", "12347", std::vector<int>{32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32}));
    std::thread t4(utenteCerca, std::ref(gestione), "12345");
    std::thread t5(utenteCerca, std::ref(gestione), "12347");

    t1.join(); t2.join(); t3.join(); t4.join(); t5.join();

    return 0;
}