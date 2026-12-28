// Tests of the real catalogue, without writes.
#include "../Bibliotheque.h"
#include "../MediaService.h"
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <iostream>
#include <set>
#include <stdexcept>
void check(bool condition, const char* message) { if (!condition) throw std::runtime_error(message); }
std::string lower(std::string s) { for(char& c:s) c=static_cast<char>(std::tolower(static_cast<unsigned char>(c)));return s; }
int main(int argc,char** argv) {
    try {
        Bibliotheque b;
        check(b.charger(argc>1?argv[1]:"mangas.json"),"Chargement");
        check(b.nombreMangas()==100,"100 mangas");
        std::set<int> ids;
        int np=0,ages=0,tailles=0;
        for(const auto& m:b.catalogue()) {
            check(ids.insert(m.getId()).second,"ID unique");
            check(!m.getTitre().empty() && !m.getSynopsis().empty() && !m.getGenres().empty(),"Titre, synopsis, genres");
            std::filesystem::path chemin;
            check(MediaService::verifier(m.getMedia().couverture,TypeMedia::Image,chemin),"Couverture");
            check(MediaService::verifier(m.getMedia().bandeAnnonce,TypeMedia::Video,chemin),"Video");
            std::set<int> pids;
            for(const auto& p:m.getPersonnages()) {
                check(pids.insert(p.getId()).second&&!p.getNom().empty()&&!p.getDescription().empty()&&!p.getRole().empty(),"Personnage");
                if(p.getAge()){check(*p.getAge()>=0,"Age valide");++ages;}
                if(p.getTaille()){check(*p.getTaille()>0,"Taille valide");++tailles;}
                check(!p.getImage().empty() && MediaService::verifier(p.getImage(),TypeMedia::Image,chemin),"Portrait importé");
                ++np;
            }
        }
        check(np>=104,"Personnages du catalogue");
        auto naruto=b.rechercherParId(11);check(naruto&&naruto->getTitre()=="Naruto","Recherche ID");
        check(naruto->getPersonnages().size()==2,"Naruto et Sasuke");
        check(naruto->getPersonnages()[0].getAge()==12,"Age Naruto");
        check(naruto->getPersonnages()[1].getTaille()==150.8,"Taille Sasuke");
        const auto r=b.rechercherParMotCle("nArUtO");
        check(std::any_of(r.begin(),r.end(),[](const Manga& m){return m.getId()==11;}),"Recherche insensible a la casse");
        check(b.rechercherParMotCle("zzzz_titre_introuvable").empty(),"Recherche vide");
        check(b.rechercherParMotCle("").size()==100,"Tous");
        b.trierParId();
        check(std::is_sorted(b.catalogue().begin(),b.catalogue().end(),[](const Manga&a,const Manga&b){return a.getId()<b.getId();}),"Tri ID");
        b.trierParTitre();
        check(std::is_sorted(b.catalogue().begin(),b.catalogue().end(),[](const Manga&a,const Manga&b){return lower(a.getTitre())<lower(b.getTitre());}),"Tri titre");
        b.trierParChapitres();
        check(std::is_sorted(b.catalogue().begin(),b.catalogue().end(),[](const Manga&a,const Manga&b){return a.getChapitres().value_or(-1)>b.getChapitres().value_or(-1);}),"Tri chapitres");
        b.trierParScore();check(std::is_sorted(b.catalogue().begin(),b.catalogue().end(),[](const Manga&a,const Manga&b){return a.getScore().value_or(-1)>b.getScore().value_or(-1);}),"Tri score");
        b.trierMultiCriteres();
        const auto filtresScore=b.filtrerParScore(9);
        check(!filtresScore.empty()&&filtresScore.size()<100,"Filtre score");
        for(const auto& m:filtresScore)check(m.getScore()&&*m.getScore()>=9,"Score minimum");
        check(b.filtrerParScore(11).empty(),"Filtre sans resultat");
        auto action=b.rechercherParMotCle("Action");
        check(!action.empty(),"Recherche genre");
        check(b.filtrerParScore(0).size()>=5,"Top 5 disponible");
        std::cout<<"PASS : 100 mangas, "<<np<<" personnages, "<<ages<<" ages, "<<tailles<<" tailles ; recherche, tris, filtres et medias.\n";
    } catch(const std::exception& e){std::cerr<<"FAIL : "<<e.what()<<'\n';return 1;}
}
