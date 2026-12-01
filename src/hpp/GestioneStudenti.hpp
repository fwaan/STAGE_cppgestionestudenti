#pragma
#include<string>
#include<vector>
#include<unordered_map>
#include<memory>
#include<mutex>
#include<expected>
#include<optional>
#include<iostream>
#include<future>
#include"Studente.hpp"

class GestioneStudenti{
    private:
        std::vector<std::shared_ptr<Studente>> studenti;
        std::unordered_map<std::string, std::shared_ptr<Studente>> mappa;
        mutable std::mutex mtx;

    public:
        std::expected<void, std::string> inserisciStudente(Studente studente);
        std::optional<std::shared_ptr<const Studente>> cercaStudente(std::string matricola);
        std::vector<std::shared_ptr<Studente>> inline getStudenti() const { return studenti; };
        std::vector<std::pair<std::string, double>> calcolaMedie() const;
        void stampaStudenti() const;
};