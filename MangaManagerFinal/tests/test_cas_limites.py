"""Vérifie les cas limites du guide, sans modifier le catalogue réel.
Usage : python tests/test_cas_limites.py chemin_vers_manga_etape12
"""
import json
import pathlib
import subprocess
import sys
import tempfile

exe = pathlib.Path(sys.argv[1]).resolve()
with tempfile.TemporaryDirectory() as tmp:
    racine = pathlib.Path(tmp)
    db = racine / "mangas.json"

    def run(*choix):
        return subprocess.run(
            [str(exe), str(db)], cwd=racine,
            input="\n".join(map(str, choix)) + "\n", text=True,
            encoding="utf-8", errors="replace", capture_output=True, timeout=10
        )

    p = run(0)
    assert p.returncode == 1 and "impossible d'ouvrir" in p.stderr, p
    print("1. Fichier absent : OK")

    db.write_text('{"data": [', encoding="utf-8")
    p = run(0)
    assert p.returncode == 1 and "Erreur" in p.stderr, p
    print("2. JSON invalide : OK")

    data = {"data": [
        {"mal_id": 101, "title": "Manga fictif A", "chapters": None, "score": None,
         "media": {"cover": "assets/images/introuvable.png", "trailer": "assets/videos/introuvable.mp4"}},
        {"mal_id": 102, "title": "Manga fictif B", "chapters": 10},
        {"mal_id": 102, "title": "Doublon", "chapters": 2, "score": 8}
    ]}
    db.write_text(json.dumps(data), encoding="utf-8")
    avant = db.read_bytes()
    p = run(5, 101, 1, 2, 0, "", 0)
    assert p.returncode == 0 and "Chapitres : Inconnu" in p.stdout and "Score : Inconnu" in p.stdout, p
    print("3. Valeurs null : OK")
    p = run(5, 102, 0, "", 0)
    assert p.returncode == 0 and "Score : Inconnu" in p.stdout, p
    print("4. Score absent : OK")
    assert "ID invalide/duplique" in p.stderr and "2 mangas charges, 1 ignores" in p.stdout, p
    print("5. ID dupliqué : OK")
    p = run(5, 101, 1, 2, 0, "", 0)
    assert p.returncode == 0 and p.stdout.count("Fichier media introuvable") == 2 and "Au revoir" in p.stdout, p
    assert db.read_bytes() == avant
    print("6. Chemins médias inexistants, catalogue inchangé : OK")

print("6 cas limites du guide : OK")
