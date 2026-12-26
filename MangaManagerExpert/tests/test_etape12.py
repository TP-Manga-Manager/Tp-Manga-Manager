"""Tests de regression sur une COPIE temporaire du catalogue fictif.
Usage : python tests/test_etape12.py ./manga_etape12.exe
Python est facultatif : l'application C++ n'en depend pas.
"""
import json
import pathlib
import shutil
import subprocess
import sys
import tempfile

exe = pathlib.Path(sys.argv[1]).resolve()
fixture = pathlib.Path(__file__).with_name("mangas_test_etape12.json")

def verifier(condition, message):
    if not condition:
        raise AssertionError(message)

with tempfile.TemporaryDirectory() as temp:
    racine = pathlib.Path(temp)
    db = racine / "mangas.json"
    bak = racine / "mangas.json.bak"
    shutil.copyfile(fixture, db)

    def run(*choix):
        p = subprocess.run([str(exe), str(db)],
                           input="\n".join(map(str, choix)) + "\n",
                           text=True, encoding="utf-8", errors="replace",
                           capture_output=True, cwd=racine, timeout=20)
        verifier(p.returncode == 0, f"Code retour {p.returncode}: {p.stderr}")
        return p.stdout + p.stderr

    def get():
        return json.loads(db.read_bytes())

    def manga(mid):
        return next(m for m in get()["data"] if m["mal_id"] == mid)

    def ids():
        return [m["mal_id"] for m in get()["data"]]

    original = db.read_bytes()
    # 1. Creation, sauvegarde, verification de la copie de secours.
    out = run(6, 1, 9001, "Manga test", 12, 8.5, "", 0)
    verifier("Manga ajoute et sauvegarde" in out, out)
    verifier(manga(9001)["title"] == "Manga test", "Ajout non persistant")
    verifier(bak.read_bytes() == original, "Sauvegarde precedente incorrecte")
    # 2. Un doublon est refuse sans ecriture.
    precedent = db.read_bytes()
    out = run(6, 1, 9001, "", 0)
    verifier("ID invalide ou deja utilise" in out and db.read_bytes() == precedent,
             "Doublon manga non refuse")
    # 3. Nouveau demarrage et modification.
    out = run(6, 2, 9001, "Manga modifie", 20, 9, "", 0)
    verifier("Manga modifie et sauvegarde" in out, out)
    verifier(manga(9001)["title"] == "Manga modifie" and manga(9001)["chapters"] == 20,
             "Modification non persistante")
    verifier(bak.read_bytes() == precedent, "Backup non actualise")
    # 4. Le personnage est cree, le doublon refuse, puis il est modifie.
    out = run(6, 4, 9001,
              1, 1, "Lina", -1, -1, "Exploratrice", "Fiche fictive", "Lecture, Cartographie", "",
              1, 1,
              2, 1, "Lina modifiee", 20, 168, "", "Description mise a jour", "", "",
              3, 1, 0,
              0, "", 0)
    for attendu in ("Personnage ajoute et sauvegarde",
                    "ID de personnage invalide ou deja utilise",
                    "Personnage modifie et sauvegarde", "Suppression annulee"):
        verifier(attendu in out, attendu + "\n" + out)
    p = manga(9001)["characters"][0]
    verifier(p["name"] == "Lina modifiee" and p["age"] == 20 and p["height"] == 168,
             "Modification personnage non persistante")
    verifier(p["abilities"] == ["Lecture", "Cartographie"] and p["image"] is None,
             "Champs facultatifs non conserves")
    # 5. Recherche sur une nouvelle execution.
    out = run(9, "Lina", "", 0)
    verifier("Lina modifiee" in out and "Personnages trouves : 1" in out, out)
    # 6. Suppression de personnage confirmee.
    out = run(6, 4, 9001, 3, 1, 1, 0, "", 0)
    verifier("Personnage supprime et sauvegarde" in out and manga(9001)["characters"] == [], out)
    # 7. Suppression manga annulee, puis confirmee.
    precedent = db.read_bytes()
    out = run(6, 3, 9001, 0, "", 0)
    verifier("Suppression annulee" in out and db.read_bytes() == precedent, out)
    out = run(6, 3, 9001, 1, "", 0)
    verifier("Manga supprime et sauvegarde" in out and 9001 not in ids(), out)
    # 8. Informations enrichies et inconnues conservees.
    m = manga(101)
    verifier(m["extra_test"] and m["characters"][0]["extra_test"] and
             m["media"]["extra_test"] and get()["version_test"] == "Etape12",
             "Des cles non modelisees ont ete perdues")
    verifier(m["characters"][0]["age"] is None, "Age inconnu perdu")
    # 9. Modification des champs enrichis (les autres restent inchanges).
    out = run(6, 5, 101, "", "", "Auteur de test", "", "", "", "", "", "", "", "", 0)
    verifier("Informations complementaires sauvegardees" in out, out)
    verifier(manga(101)["author"] == "Auteur de test" and
             manga(101)["media"]["cover"] == m["media"]["cover"], "Infos enrichies non persistantes")
    # 10. Erreur d'ecriture : bloquer le remplacement de .bak avec un dossier.
    precedent = db.read_bytes()
    ancien_backup = bak.read_bytes()
    bak.unlink()
    bak.mkdir()
    (bak / "temoin").write_text("ne pas toucher", encoding="utf-8")
    out = run(6, 1, 9002, "Ne doit pas etre ajoute", 1, 1, "", 1, "", 0)
    verifier("Operation annulee" in out and db.read_bytes() == precedent and
             9002 not in ids() and (bak / "temoin").exists(), "Ancienne sauvegarde ecrasee\n" + out)
    verifier("Total : 2 mangas." in out, "Collection en memoire modifiee en cas d'echec")
    verifier(not list(racine.glob(".manga-sauvegarde-*")), "Temporaires non nettoyes")
    shutil.rmtree(bak)
    bak.write_bytes(ancien_backup)
    # 11. Entrees invalides : aucune sauvegarde destructrice.
    document = get()
    document["data"].append(document["data"][0])
    db.write_text(json.dumps(document), encoding="utf-8")
    precedent = db.read_bytes()
    out = run(6, 1, 9003, "Refuse", 1, 1, "", 0)
    verifier("Sauvegarde refusee" in out and db.read_bytes() == precedent, out)
    # 12. Catalogue precedent recuperable via le backup.
    shutil.copyfile(bak, db)
    out = run(1, "", 0)
    verifier("Total : 2 mangas." in out, out)

print("12 scenarios OK : CRUD manga/personnage, redemarrage, doublons, "
      "annulations, sauvegarde et echec d'ecriture.")
