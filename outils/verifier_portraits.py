#!/usr/bin/env python3
"""Vérifier les 104 portraits importés, leur correspondance par ID et leurs sources, sans modifier de fichier."""
from pathlib import Path
import json,hashlib
from PIL import Image
ROOT=Path(__file__).resolve().parents[1]
VERSIONS=('Etape9','Etape_10','Etape_11','Etape_12','ExtensionGraphique','MangaManagerExpert','MangaManagerFinal')
reference=None; files0=None; metadata0=None
for v in VERSIONS:
 p=ROOT/v
 data=json.loads((p/'mangas.json').read_text(encoding='utf-8-sig'))['data']
 metadata=json.loads((p/'assets/sources_personnages.json').read_text())
 assert len(data)==100 and len({m['mal_id'] for m in data})==100
 current={}; hashes={}
 for m in data:
  for c in m['characters']:
   k=f"{m['mal_id']}_{c['id']}"
   assert k not in current and c['name'].strip() and c['role'].strip() and c['description'].strip()
   path=p/c['image'];assert path==p/'assets/images/personnages'/f'{k}.png'
   with Image.open(path) as im:
    im.load();assert im.format=='PNG' and 0<im.width<=800 and 0<im.height<=800
   current[k]=c;hashes[k]=hashlib.sha256(path.read_bytes()).hexdigest()
   if c['age'] is not None or c['height'] is not None:
    ref=metadata[k];assert ref['nom']==c['name'] and ref['age']==c['age'] and ref['taille_cm']==c['height'] and ref['source'].startswith('https://')
 assert len(current)==104
 if reference is None:reference,files0,metadata0=current,hashes,metadata
 else:assert current==reference and files0==hashes and metadata==metadata0
 print(f"{v}: {len(current)}/104 portraits lisibles ; {sum(c['age'] is not None for c in current.values())} ages, {sum(c['height'] is not None for c in current.values())} tailles")
print("PASS : caractères, références et PNG identiques des étapes 9–12 à la version finale.")
