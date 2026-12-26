#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../ProfilLecture.h"
#include <cassert>
#include <iostream>
int main(){
    Manga a(101,"Archives",24,9.2), b(102,"Aurore",std::nullopt,9.2), c(103,"Atlas",10,8.0);
    a.setInformationsComplementaires("",{},"","","","",{"Aventure"});
    b.setInformationsComplementaires("",{},"","","","",{"Mystere"});
    c.setInformationsComplementaires("",{},"","","","",{"Aventure"});
    GestionProfils g;
    assert(g.ajouter("Iman")); assert(!g.ajouter("iman")); assert(!g.ajouter(" "));
    g.courant().genres={"aventure"};
    assert(g.suivre(a,6)); assert(g.progression(a)==25.0);
    assert(!g.suivre(a,25)); assert(!g.suivre(a,-1));
    assert(g.suivre(b,10)); assert(!g.progression(b));
    g.courant().favoris.insert(101);
    auto r=g.recommander({a,b,c}); assert(r.size()==2 && r[0].id==103 && r[0].genresCommuns==1);
    assert(g.suivre(c,10)); r=g.recommander({a,b,c}); assert(r.size()==1 && r[0].id==102);
    assert(g.ajouter("Autre")); assert(g.courant().favoris.empty()); assert(g.courant().chapitresLus.empty());
    g.actif=1;
    GestionProfils relu; std::string err;
    assert(relu.charger(g.serialiser(),err));
    assert(relu.courant().nom=="Iman" && relu.courant().favoris.count(101) && relu.progression(a)==25.0);
    auto avant=relu.serialiser();
    assert(!relu.charger("{}",err)); assert(relu.serialiser()==avant);
    assert(!relu.charger("{invalide",err)); assert(relu.serialiser()==avant);
    std::cout<<"Profils, isolation, favoris, progression, recommandations, persistance et JSON invalide : OK\n";
}
