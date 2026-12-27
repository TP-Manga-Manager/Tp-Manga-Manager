"""Tests de la version console sur le catalogue livré. Aucun changement du projet."""
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import shutil

etape = 11
racine = Path(__file__).resolve().parents[1]
exe = Path(sys.argv[1]).resolve()
def lire(path):
    return json.loads(path.read_text(encoding="utf-8"))

livres = lire(racine / "mangas.json")["data"]
assert len(livres) == len({m["mal_id"] for m in livres}) == 100
for m in livres:
    personnages = m["characters"]
    assert personnages and len({p["id"] for p in personnages}) == len(personnages)
    assert all(p["description"] and p["name"] for p in personnages)
    media = m["media"]
    assert (racine / media["cover"]).read_bytes().startswith(b"\x89PNG")
    assert (racine / media["trailer"]).read_bytes()[4:8] == b"ftyp"
    assert (racine / media["audio"]["file"]).stat().st_size > 0

with tempfile.TemporaryDirectory() as tmp:
    base = Path(tmp)
    for fichier in ["mangas.json", "demo.json"]:
        shutil.copyfile(racine / fichier, base / fichier)

    def lancer(actions, fichier="mangas.json"):
        # Les deux dernières versions attendent Entrée après une opération.
        pause = "\n" if etape >= 11 else ""
        commandes = "".join(a+"\n"+pause for a in actions)+"0\n"
        p = subprocess.run([str(exe), str(base / fichier)], cwd=base, input=commandes,
                           capture_output=True, encoding="utf-8", errors="replace", timeout=15, check=True)
        assert "Au revoir" in p.stdout, p.stderr
        return p.stdout

    resultat = lancer(["9\ncAsCa", "5\n2\n4\n999\n2\n0\n0", "2\n1\nMiura",
                       "12\n3\n4\n6\n19\n5\n0", "14\n0", "13\n0"])
    for mot in ["100 mangas charges, 0 ignores", "Manga : Berserk", "Nom : Casca",
                "Personnage introuvable", "Age : Inconnu", "Resultats : 1",
                "[100/100]", "[19/100]", "Archives du Vent", "AMBIANCE"]:
        assert mot in resultat, mot
    s = lancer(["5\n102\n1\n2\n0", "5\n103\n1\n0"], racine/"tests/mangas_test_etape7.json")
    assert "Fichier media introuvable" in s and "Chemin refuse" in s and "Apercu texte" in s
    s = lancer(["5\n101\n4\n2\n0\n0"], racine/"tests/mangas_test_etape9.json")
    assert "Tilo" in s and "168.0 cm" in s and "Doublon a ignorer" not in s
    if etape >= 10:
        s = lancer(["f11\nesc\nq\n0\n10\n3\n0", "8\n1"])
        assert "Dimensions du terminal" in s and "Sortie annulee" in s and "100 mangas" in s
    if etape >= 11:
        for i, position in enumerate(["HAUT", "BAS", "GAUCHE", "DROITE"], 1):
            lancer(["11\n"+str(i)])
            assert lire(base/"config.json")["position_menu"] == position
            assert "Disposition : "+position in lancer([])
        (base/"config.json").write_text("{")
        assert "Disposition : HAUT" in lancer([])
print("OK - étape", etape)
