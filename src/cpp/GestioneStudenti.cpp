#include"GestioneStudenti.hpp"

std::expected<void, std::string> GestioneStudenti::inserisciStudente(Studente studente) {
    const auto& nome = studente.getNome();
    const auto& cognome = studente.getCognome();
    const auto& matricola = studente.getMatricola();
    const auto& voti = studente.getVoti();

    if(nome.empty()) return std::unexpected("Nome non valido");
    if(cognome.empty()) return std::unexpected("Cognome non valido");
    if(matricola.empty()) return std::unexpected("Matricola non valida");
    for(const auto& v : voti) {
        if (v<18 || v>32) {
            return std::unexpected("Voto non valido :" + std::to_string(v));
        }
    }

    std::lock_guard<std::mutex> lock(mtx);
    if (mappa.contains(matricola)){
        return std::unexpected("Matricola già esiste.");
    }

    const std::string chiave = matricola;
    auto studentes = std::make_shared<Studente>(std::move(studente));
    studenti.push_back(studentes);
    mappa[chiave] = studentes;
    return {};
}

std::optional<std::shared_ptr<const Studente>> GestioneStudenti::cercaStudente(std::string matricola) {
    std::lock_guard<std::mutex> lock(mtx);
    if (mappa.contains(matricola)){
        return mappa[matricola];
    }
    return {};
}

std::vector<std::pair<std::string, double>> GestioneStudenti::calcolaMedie() const {

    std::vector<std::shared_ptr<Studente>> copia;
    {
        std::lock_guard<std::mutex> lock(mtx);
        copia = studenti;
    }
 

    std::vector<std::future<double>> futures;
    for (const auto& s : copia)
        futures.push_back(std::async(std::launch::async, [s] { return s->calcolaMedia(); }));


    std::vector<std::pair<std::string, double>> medie;
    for (size_t i = 0; i < copia.size(); ++i)
        medie.emplace_back(copia[i]->getMatricola(), futures[i].get());
    return medie;
}

void GestioneStudenti::stampaStudenti() const {
    std::lock_guard<std::mutex> lock(mtx);
    for (const auto& studente : studenti) {
        std::cout << "Nome: " << studente->getNome() << ", Matricola: " << studente->getMatricola() << ", Media: " << studente->calcolaMedia() << "\n";
    }
}

