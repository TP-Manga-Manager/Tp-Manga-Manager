"""Découpe des illustrations originales en 100 ressources PNG, sans réseau.
Les fichiers générés sont exclusivement ceux de la nouvelle version V4.
"""
from pathlib import Path
import argparse
import json
import hashlib
from PIL import Image
ROOT = Path(__file__).resolve().parents[1]
VERSIONS = ("ExtensionGraphique", "MangaManagerExpert", "MangaManagerFinal")
parser = argparse.ArgumentParser()
parser.add_argument("--version", choices=VERSIONS, action="append")
args = parser.parse_args()
vers = args.version or VERSIONS
data = json.loads((ROOT/"Etape_12"/"mangas.json").read_text(encoding="utf-8-sig"))["data"]
assert len(data) == len(set(m["mal_id"] for m in data)) == 100
repertoire = ROOT/"IllustrationsV4"
def cellules(im, colonnes, lignes):
    for n in range(colonnes*lignes):
        x,y = n%colonnes,n//colonnes
        # 2px pour retirer les très fins traits de grille de la planche.
        box = (round(x*im.width/colonnes)+2, round(y*im.height/lignes)+2,
               round((x+1)*im.width/colonnes)-2, round((y+1)*im.height/lignes)-2)
        yield im.crop(box).convert("RGB")
images = []
for n in range(1, 5):
    with Image.open(repertoire/f"atlas-{n}.jpg") as im:
        assert im.width>=1000 and im.height>=1000
        images.extend(cellules(im,5,5))
assert len(images)==100
with Image.open(repertoire/"portraits.jpg") as im:
    portraits = list(cellules(im,3,2))
assert len(portraits)==6
with Image.open(repertoire/"banniere.jpg") as im:
    banniere = im.convert("RGB").copy()
for v in vers:
    catalogue = ROOT/v
    dossier = catalogue/"assets"/"images"
    dossier.mkdir(parents=True, exist_ok=True)
    decor = catalogue/"assets"/"illustrations"
    decor.mkdir(parents=True, exist_ok=True)
    for m, im in zip(data, images):
        id = m["mal_id"]
        path = dossier/f"{id}.png"
        im.resize((256,256), Image.Resampling.LANCZOS).save(path, optimize=True)
    for i, im in enumerate(portraits,1):
        im.save(decor/f"portrait-{i}.jpg",quality=92,optimize=True)
    banniere.save(decor/"banniere-13.jpg",quality=92,optimize=True)
    # Vérification d'un fichier différent, décodable, pour chaque fiche.
    empreintes = set()
    for m in data:
        p = dossier/f"{m['mal_id']}.png"
        with Image.open(p) as im:
            assert im.size==(256,256)
            im.verify()
        empreintes.add(hashlib.sha256(p.read_bytes()).hexdigest())
    assert len(empreintes)==100
    print(f"{v}: 100 illustrations distinctes, panorama, 6 illustrations de rôles.")
