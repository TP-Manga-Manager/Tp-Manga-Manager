#!/usr/bin/env python3
"""Import authorized, user-supplied character portraits; no network access.
Example: python outils/importer_portraits.py C:/MesPortraits --autorises
Files named <mal_id>_<character_id>.png, .jpg, .jpeg or .webp.
Requires Pillow. Does not overwrite existing imported images unless --remplacer.
"""
from pathlib import Path
import argparse,json,io
from PIL import Image, ImageOps
ROOT=Path(__file__).resolve().parents[1]
VERSIONS=("ExtensionGraphique","MangaManagerExpert","MangaManagerFinal")
p=argparse.ArgumentParser(description=__doc__)
p.add_argument("dossier",type=Path)
p.add_argument("--autorises",action="store_true",help="Confirme que vous avez l'autorisation d'utiliser les fichiers")
p.add_argument("--remplacer",action="store_true")
args=p.parse_args()
if not args.autorises or not args.dossier.is_dir():p.error("Dossier existant et confirmation --autorises requis.")
catalogues=[json.loads((ROOT/v/"mangas.json").read_text(encoding="utf-8-sig")) for v in VERSIONS]
if any(c!=catalogues[0] for c in catalogues[1:]):p.error("Les catalogues diffèrent ; importer individuellement depuis l'application.")
d=catalogues[0]
valides={}
for m in d["data"]:
 for ch in m["characters"]:
  k=f"{m['mal_id']}_{ch['id']}"
  if ch.get("image") and not args.remplacer:continue
  matches=[args.dossier/(k+ext) for ext in (".png",".jpg",".jpeg",".webp") if (args.dossier/(k+ext)).is_file()]
  if len(matches)>1:p.error(f"Plusieurs images pour {k} : choisissez-en une.")
  if not matches:continue
  with Image.open(matches[0]) as im:
   if im.width>12000 or im.height>12000:p.error(f"Image trop grande : {matches[0]}")
   im=ImageOps.exif_transpose(im).convert("RGB");im.thumbnail((800,800))
   buf=io.BytesIO();im.save(buf,format="PNG");valides[k]=buf.getvalue()
  ch["image"]=f"assets/images/personnages/{k}.png"
if not valides:
 print("Aucun nouveau portrait fourni. Les fichiers sont inchangés.");raise SystemExit(0)
encoded=(json.dumps(d,ensure_ascii=False,indent=2)+"\n").encode()
for v in VERSIONS:
 root=ROOT/v
 for k,blob in valides.items():
  dst=root/"assets/images/personnages"/(k+".png")
  dst.parent.mkdir(parents=True,exist_ok=True)
  tmp=dst.with_suffix(".png.tmp");tmp.write_bytes(blob);tmp.replace(dst)
 tmp=root/"mangas.json.tmp";tmp.write_bytes(encoded);tmp.replace(root/"mangas.json")
print(f"{len(valides)} portraits importés dans les 3 versions.")
