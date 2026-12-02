#include"Studente.hpp"

Studente::Studente(std::string nome, std::string cognome, std::string matricola, std::vector<int> voti) : nome(std::move(nome)), cognome(std::move(cognome)), matricola(std::move(matricola)), voti(std::move(voti)) {}

Studente::Studente(const Studente& other) : nome(other.nome), cognome(other.cognome), matricola(other.matricola), voti(other.voti) {}

Studente::Studente(Studente&& other) noexcept : nome(std::move(other.nome)), cognome(std::move(other.cognome)), matricola(std::move(other.matricola)), voti(std::move(other.voti)) {}

Studente& Studente::operator=(const Studente& other) {
    if (this != &other) {
        nome = other.nome;
        cognome = other.cognome;
        matricola = other.matricola;
        voti = other.voti;
    }
    return *this;
}

Studente::~Studente() = default;

const std::string& Studente::getNome() const {
    return nome;
}
const std::string& Studente::getCognome() const {
    return cognome;
}
const std::string& Studente::getMatricola() const {
    return matricola;
}
const std::vector<int>& Studente::getVoti() const {
    return voti;
}

std::expected<void, std::string> Studente::inserisciVoto(int voto) {
    if (voto < 18 || voto > 32) {
        return std::unexpected("Voto non valido :" + std::to_string(voto));
    }
    voti.push_back(voto);
    return {};
}

double Studente::calcolaMedia() const {
    if (voti.empty()) return 0.0;
    int somma = 0;
    for (int voto : voti) {
        somma += voto;
    }
    return static_cast<double>(somma) / voti.size();
}