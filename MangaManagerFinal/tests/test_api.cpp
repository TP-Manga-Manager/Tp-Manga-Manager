#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../ApiManga.h"
#include "../json.hpp"
#include <cassert>
#include <iostream>
int main(){
    const std::string brut=R"({"data":{"mal_id":101,"title":"Les Archives du Vent","title_japanese":"Titre fictif","title_english":"Wind Archives","authors":[{"name":"Auteur fictif"}],"genres":[{"name":"Aventure"}],"published":{"from":"2025-01-01T00:00:00+00:00"},"status":"Finished","chapters":24,"score":9.2,"synopsis":"Texte ne devant pas être sauvegardé","images":{"jpg":{"image_url":"https://example.org/image.jpg"}}}})";
    DonneesApi d; std::string err; assert(ApiManga::lire(brut,101,d,err));
    assert(d.id==101 && d.auteur=="Auteur fictif" && d.date=="2025-01-01" && d.chapitres==24);
    auto cache=ApiManga::serialiser(d);
    assert(cache.find("synopsis")==std::string::npos && cache.find("image_url")==std::string::npos);
    DonneesApi e; assert(ApiManga::lireCache(cache,101,e,err));
    Manga m(101,"Les Archives du Vent",std::nullopt,8.5);
    Media med; med.audio="assets/audio/piste.mp3"; m.setMedia(med);
    m.setInformationsComplementaires("",{},"Auteur déjà saisi","","","Synopsis local",{});
    assert(ApiManga::enrichir(m,e)>0);
    assert(m.getChapitres()==24 && m.getScore()==8.5 && m.getAuteur()=="Auteur déjà saisi");
    assert(m.getSynopsis()=="Synopsis local" && m.getMedia().audio==med.audio);
    assert(ApiManga::enrichir(m,e)==0);
    Manga autre(101,"Un autre titre",std::nullopt,std::nullopt);
    assert(ApiManga::enrichir(autre,e)==0);
    assert(!ApiManga::lire(brut,102,d,err));
    assert(!ApiManga::lire("{}",101,d,err));
    assert(!ApiManga::lireCache("{invalide",101,e,err));
    assert(ApiManga::lire(R"({"data":{"mal_id":102,"title":"Aurore","score":null,"chapters":null}})",102,d,err));
    assert(!d.score && !d.chapitres);
    assert(!ApiManga::lire(R"({"data":{"mal_id":102,"title":"Aurore","explicit_genres":[{"name":"Hentai"}]}})",102,d,err));
    std::cout<<"API : identité, données absentes, cache, conservation du catalogue, réponses invalides : OK\n";
}
