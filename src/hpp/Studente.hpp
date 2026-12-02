#pragma
#include<string>
#include<vector>
#include<unordered_map>
#include<memory>
#include<mutex>
#include<expected>


class Studente{
    private:
        std::string nome;
        std::string cognome;
        std::string matricola;
        std::vector<int> voti;

    public:
        Studente(std::string nome, std::string cognome, std::string matricola, std::vector<int> voti);
        Studente(const Studente& other);
        Studente(Studente&& other) noexcept;
        Studente& operator=(const Studente& other);
        ~Studente();

        const std::string& getNome() const;
        const std::string& getCognome() const;
        const std::string& getMatricola() const;
        const std::vector<int>& getVoti() const;

        std::expected<void, std::string> inserisciVoto(int voto);
        double calcolaMedia() const;
};