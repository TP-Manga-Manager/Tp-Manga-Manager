#include "ApiManga.h"
#include "json.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <stdexcept>
#include <set>
using json=nlohmann::json;
namespace {
std::string propre(const json& v) {
    if(!v.is_string()) return {};
    auto s=v.get<std::string>();
    if(s.size()>500) return {};
    if(s.find_first_not_of(" \t\r\n")==std::string::npos) return {};
    return s;
}
std::string champ(const json& objet,const char* cle) {
    auto it=objet.find(cle); return it==objet.end()?std::string{}:propre(*it);
}
std::string cleTitre(const std::string& s) {
    std::string r;
    for(unsigned char c:s) {
        if(c>=128) r+=static_cast<char>(c);
        else if(std::isalnum(c)) r+=static_cast<char>(std::tolower(c));
    }
    return r;
}
void ajouterUnique(std::vector<std::string>& liste,const std::string& s) {
    if(!s.empty() && liste.size()<60 && std::find(liste.begin(),liste.end(),s)==liste.end()) liste.push_back(s);
}
std::vector<std::string> noms(const json& j,const char* cle) {
    std::vector<std::string> v;
    if(j.contains(cle) && j[cle].is_array()) for(const auto& e:j[cle]) if(e.is_object()) ajouterUnique(v,champ(e,"name"));
    return v;
}
std::string joindre(const std::vector<std::string>& v) {
    std::string r; for(const auto& n:v) { if(!r.empty()) r+=", "; r+=n; if(r.size()>500) break; } return r.size()>500?"":r;
}
bool dateValide(const std::string& s) {
    if(s.size()<10 || s[4]!='-' || s[7]!='-') return false;
    for(size_t i=0;i<10;++i) if(i!=4 && i!=7 && !std::isdigit(static_cast<unsigned char>(s[i]))) return false;
    int m=std::stoi(s.substr(5,2)), j=std::stoi(s.substr(8,2));
    return m>=1 && m<=12 && j>=1 && j<=31;
}
void valeursNumeriques(const json& j,DonneesApi& d) {
    if(j.contains("chapters") && j["chapters"].is_number_integer()) {
        auto n=j["chapters"].get<long long>(); if(n>=0 && n<=1000000) d.chapitres=static_cast<int>(n);
    }
    if(j.contains("score") && j["score"].is_number()) {
        double n=j["score"].get<double>(); if(std::isfinite(n) && n>=0 && n<=10) d.score=n;
    }
}
void verifierId(const json& j,int id) {
    if(!j.is_object() || !j.contains("mal_id") || !j["mal_id"].is_number_integer() || j["mal_id"].get<long long>()!=id || id<=0)
        throw std::runtime_error("Identifiant différent du manga demandé.");
}
bool explicite(const std::string& s) {
    auto c=cleTitre(s);
    return c=="hentai" || c=="erotica" || c=="adult" || c=="pornographic";
}
}
bool ApiManga::lire(const std::string& reponse,int idAttendu,DonneesApi& sortie,std::string& erreur) {
    try {
        if(reponse.size()>1024*1024) throw std::runtime_error("Réponse trop volumineuse.");
        auto racine=json::parse(reponse);
        const auto& j=racine.at("data"); verifierId(j,idAttendu);
        // Ne pas enrichir des notices à caractère explicitement adulte.
        if(j.contains("explicit_genres") && j["explicit_genres"].is_array() && !j["explicit_genres"].empty())
            throw std::runtime_error("Notice non prise en charge.");
        DonneesApi d; d.id=idAttendu;
        d.titre=champ(j,"title");
        if(d.titre.empty()) throw std::runtime_error("Titre absent.");
        d.original=champ(j,"title_japanese");
        ajouterUnique(d.alternatives,champ(j,"title_english"));
        if(j.contains("titles") && j["titles"].is_array()) for(const auto& t:j["titles"]) if(t.is_object()) ajouterUnique(d.alternatives,champ(t,"title"));
        if(j.contains("title_synonyms") && j["title_synonyms"].is_array()) for(const auto& t:j["title_synonyms"]) ajouterUnique(d.alternatives,propre(t));
        d.alternatives.erase(std::remove(d.alternatives.begin(),d.alternatives.end(),d.titre),d.alternatives.end());
        d.auteur=joindre(noms(j,"authors"));
        if(j.contains("published") && j["published"].is_object()) {
            auto s=champ(j["published"],"from"); if(dateValide(s)) d.date=s.substr(0,10);
        }
        auto st=champ(j,"status");
        if(st=="Publishing") d.statut="En cours";
        else if(st=="Finished") d.statut="Terminé";
        else if(st=="On Hiatus") d.statut="En pause";
        else if(st=="Discontinued") d.statut="Interrompu";
        else if(st=="Not yet published") d.statut="À paraître";
        d.genres=noms(j,"genres");
        for(const auto& g:d.genres) if(explicite(g)) throw std::runtime_error("Notice non prise en charge.");
        valeursNumeriques(j,d);
        sortie=std::move(d); erreur.clear(); return true;
    } catch(const std::exception& e) { erreur=e.what(); return false; }
}
std::string ApiManga::serialiser(const DonneesApi& d) {
    json j={{"version",1},{"source","Jikan / MyAnimeList"},{"mal_id",d.id},{"title",d.titre},{"original",d.original},
        {"alternatives",d.alternatives},{"author",d.auteur},{"date",d.date},{"status",d.statut},{"genres",d.genres},
        {"chapters",d.chapitres?json(*d.chapitres):json(nullptr)},{"score",d.score?json(*d.score):json(nullptr)}};
    return j.dump(2)+"\n";
}
bool ApiManga::lireCache(const std::string& contenu,int idAttendu,DonneesApi& sortie,std::string& erreur) {
    try {
        if(contenu.size()>1024*1024) throw std::runtime_error("Cache trop volumineux.");
        auto j=json::parse(contenu); verifierId(j,idAttendu);
        if(j.at("version")!=1) throw std::runtime_error("Version de cache inconnue.");
        DonneesApi d; d.id=idAttendu; d.titre=champ(j,"title"); if(d.titre.empty()) throw std::runtime_error("Titre absent.");
        d.original=champ(j,"original"); d.auteur=champ(j,"author"); d.date=champ(j,"date"); d.statut=champ(j,"status");
        if(!d.date.empty() && !dateValide(d.date)) d.date.clear();
        if(j.contains("alternatives") && j["alternatives"].is_array()) for(const auto& v:j["alternatives"]) ajouterUnique(d.alternatives,propre(v));
        if(j.contains("genres") && j["genres"].is_array()) for(const auto& v:j["genres"]) {
            auto g=propre(v); if(explicite(g)) throw std::runtime_error("Notice non prise en charge."); ajouterUnique(d.genres,g);
        }
        valeursNumeriques(j,d); sortie=std::move(d); erreur.clear(); return true;
    } catch(const std::exception& e) { erreur=e.what(); return false; }
}
bool ApiManga::titreCorrespond(const Manga& m,const DonneesApi& d) {
    if(m.getId()!=d.id) return false;
    auto cle=cleTitre(m.getTitre());
    if(cle.empty()) return false;
    if(cle==cleTitre(d.titre) || cle==cleTitre(d.original)) return true;
    for(const auto& a:d.alternatives) if(cle==cleTitre(a)) return true;
    return false;
}
int ApiManga::enrichir(Manga& m,const DonneesApi& d) {
    if(!titreCorrespond(m,d)) return 0;
    int n=0;
    auto chaine=[&](const std::string& ancienne,const std::string& nouvelle) {
        if(ancienne.empty() && !nouvelle.empty()) { ++n; return nouvelle; } return ancienne;
    };
    auto liste=[&](const std::vector<std::string>& ancienne,const std::vector<std::string>& nouvelle) {
        if(ancienne.empty() && !nouvelle.empty()) { ++n; return nouvelle; } return ancienne;
    };
    if(!m.getChapitres() && d.chapitres) { m.setChapitres(d.chapitres); ++n; }
    if(!m.getScore() && d.score) { m.setScore(d.score); ++n; }
    m.setInformationsComplementaires(chaine(m.getTitreOriginal(),d.original),liste(m.getTitresAlternatifs(),d.alternatives),
        chaine(m.getAuteur(),d.auteur),chaine(m.getDatePublication(),d.date),chaine(m.getStatut(),d.statut),
        m.getSynopsis(),liste(m.getGenres(),d.genres));
    return n;
}
