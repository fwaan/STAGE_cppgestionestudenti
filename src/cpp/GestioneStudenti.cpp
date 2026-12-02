#include"GestioneStudenti.hpp"
#include <algorithm>

std::expected<void, std::string> GestioneStudenti::inserisciStudente(Studente studente) {
    const auto& nome = studente.getNome();
    const auto& cognome = studente.getCognome();
    const auto& matricola = studente.getMatricola();
    const auto& voti = studente.getVoti();

    if(nome.empty()) return std::unexpected("Nome non valido");
    if(cognome.empty()) return std::unexpected("Cognome non valido");
    if(matricola.empty()) return std::unexpected("Matricola non valida");
    const auto caratteriMatricola = std::count_if(
        matricola.begin(), matricola.end(),
        [](unsigned char carattere) {
            return (carattere & 0xC0) != 0x80;
        });
    if (caratteriMatricola > 12)
        return std::unexpected("Matricola troppo lunga (massimo 12 caratteri)");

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

std::expected<void, std::string> GestioneStudenti::inserisciVoto(
    const std::string& matricola, int voto)
{
    std::lock_guard<std::mutex> lock(mtx);
    const auto studente = mappa.find(matricola);
    if (studente == mappa.end())
        return std::unexpected("Studente non trovato");

    return studente->second->inserisciVoto(voto);
}

std::vector<std::shared_ptr<const Studente>> GestioneStudenti::cercaStudenti(const std::string& frammento) const
{
    std::lock_guard<std::mutex> lock(mtx);
    std::vector<std::shared_ptr<const Studente>> risultati;

    for (const auto& studente : studenti) {
        if (studente->getMatricola().find(frammento) != std::string::npos)
            risultati.push_back(studente);
    }

    return risultati;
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

std::optional<double> GestioneStudenti::calcolaMediaComplessiva() const
{
    std::vector<std::shared_ptr<Studente>> copia;
    {
        std::lock_guard<std::mutex> lock(mtx);
        copia = studenti;
    }

    double sommaMedie = 0.0;
    std::size_t studentiConVoti = 0;

    for (const auto& studente : copia) {
        if (studente->getVoti().empty())
            continue;

        sommaMedie += studente->calcolaMedia();
        ++studentiConVoti;
    }

    if (studentiConVoti == 0)
        return std::nullopt;

    return sommaMedie / static_cast<double>(studentiConVoti);
}

void GestioneStudenti::stampaStudenti() const {
    std::lock_guard<std::mutex> lock(mtx);
    for (const auto& studente : studenti) {
        std::cout << "Nome: " << studente->getNome() << ", Matricola: " << studente->getMatricola() << ", Media: " << studente->calcolaMedia() << "\n";
    }
}

