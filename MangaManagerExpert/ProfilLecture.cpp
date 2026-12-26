#include "ProfilLecture.h"
#include "json.hpp"
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <cmath>
using nlohmann::json;
namespace {
std::string normaliser(std::string s) {
    const auto debut=s.find_first_not_of(" \t\r\n");
    if(debut==std::string::npos) return {};
    s=s.substr(debut,s.find_last_not_of(" \t\r\n")-debut+1);
    for(char& c:s) c=static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}
}
GestionProfils::GestionProfils() { profils.push_back(ProfilLecture{"Lecteur",{}, {}, {}}); }
ProfilLecture& GestionProfils::courant() { return profils.at(actif); }
const ProfilLecture& GestionProfils::courant() const { return profils.at(actif); }
bool GestionProfils::ajouter(const std::string& nom) {
    auto cle=normaliser(nom);
    if(cle.empty() || nom.size()>160) return false;
    for(const auto& p:profils) if(normaliser(p.nom)==cle) return false;
    profils.push_back(ProfilLecture{nom,{}, {}, {}});
    actif=profils.size()-1;
    return true;
}
bool GestionProfils::suivre(const Manga& m,int chapitre) {
    if(chapitre<0 || chapitre>1000000 || (m.getChapitres() && chapitre>*m.getChapitres())) return false;
    courant().chapitresLus[m.getId()]=chapitre;
    return true;
}
std::optional<double> GestionProfils::progression(const Manga& m) const {
    if(!m.getChapitres() || *m.getChapitres()<=0) return std::nullopt;
    auto it=courant().chapitresLus.find(m.getId());
    int lu=it==courant().chapitresLus.end()?0:it->second;
    return std::min(100.0,100.0*lu/(*m.getChapitres()));
}
std::vector<SuggestionLecture> GestionProfils::recommander(const std::vector<Manga>& catalogue) const {
    std::set<std::string> preferences;
    for(const auto& g:courant().genres) if(!normaliser(g).empty()) preferences.insert(normaliser(g));
    for(const auto& m:catalogue)
        if(courant().favoris.count(m.getId()))
            for(const auto& g:m.getGenres()) if(!normaliser(g).empty()) preferences.insert(normaliser(g));
    std::vector<SuggestionLecture> r;
    for(const auto& m:catalogue) {
        if(courant().favoris.count(m.getId())) continue;
        auto lu=courant().chapitresLus.find(m.getId());
        if(lu!=courant().chapitresLus.end() && m.getChapitres() && *m.getChapitres()>0 && lu->second>=*m.getChapitres()) continue;
        std::set<std::string> communs;
        for(const auto& g:m.getGenres()) if(preferences.count(normaliser(g))) communs.insert(normaliser(g));
        // Chaque genre correspondant compte pour 3 points; le score reste un critère.
        r.push_back({m.getId(),m.getScore().value_or(0)+3.0*communs.size(),static_cast<int>(communs.size())});
    }
    std::sort(r.begin(),r.end(),[](const auto& a,const auto& b){
        if(a.pertinence!=b.pertinence) return a.pertinence>b.pertinence;
        return a.id<b.id;
    });
    return r;
}
std::string GestionProfils::serialiser() const {
    json j={{"version",1},{"actif",actif},{"profils",json::array()}};
    for(const auto& p:profils) {
        json suivi=json::array();
        for(const auto& e:p.chapitresLus) suivi.push_back({{"id",e.first},{"chapitre",e.second}});
        j["profils"].push_back({{"nom",p.nom},{"genres",p.genres},{"favoris",p.favoris},{"suivi",suivi}});
    }
    return j.dump(4)+"\n";
}
bool GestionProfils::charger(const std::string& contenu,std::string& erreur) {
    try {
        auto j=json::parse(contenu);
        if(!j.is_object() || j.at("version")!=1 || !j.at("profils").is_array() || j.at("profils").empty())
            throw std::runtime_error("Format de profils non reconnu.");
        GestionProfils nouvelle;
        nouvelle.profils.clear();
        for(const auto& v:j.at("profils")) {
            auto nom=v.at("nom").get<std::string>();
            if(!nouvelle.ajouter(nom)) throw std::runtime_error("Profil invalide ou dupliqué.");
            auto& p=nouvelle.courant();
            p.genres=v.at("genres").get<std::vector<std::string>>();
            if(!v.at("favoris").is_array() || !v.at("suivi").is_array()) throw std::runtime_error("Données de lecture invalides.");
            for(const auto& ident:v.at("favoris")) {
                if(!ident.is_number_integer()) throw std::runtime_error("Identifiant invalide.");
                long long id=ident.get<long long>();
                if(id<1 || id>2147483647LL) throw std::runtime_error("Identifiant invalide.");
                p.favoris.insert(static_cast<int>(id));
            }
            for(const auto& e:v.at("suivi")) {
                if(!e.at("id").is_number_integer() || !e.at("chapitre").is_number_integer()) throw std::runtime_error("Suivi invalide.");
                long long id=e.at("id").get<long long>(), ch=e.at("chapitre").get<long long>();
                if(id<1 || id>2147483647LL || ch<0 || ch>1000000) throw std::runtime_error("Suivi invalide.");
                if(!p.chapitresLus.emplace(static_cast<int>(id),static_cast<int>(ch)).second) throw std::runtime_error("Suivi dupliqué.");
            }
        }
        if(!j.at("actif").is_number_integer()) throw std::runtime_error("Profil actif invalide.");
        long long idx=j.at("actif").get<long long>();
        if(idx<0 || static_cast<size_t>(idx)>=nouvelle.profils.size()) throw std::runtime_error("Profil actif inexistant.");
        nouvelle.actif=static_cast<size_t>(idx);
        *this=std::move(nouvelle);
        erreur.clear();
        return true;
    } catch(const std::exception& e) { erreur=e.what(); return false; }
}
