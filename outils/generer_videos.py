#!/usr/bin/env python3
"""Créer les fiches vidéo à partir du catalogue local (Pillow + FFmpeg).
Aucun téléchargement. Utilise les couvertures et les synopsis fournis.
Usage : python outils/generer_videos.py --version ExtensionGraphique
"""
import argparse
import concurrent.futures
import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

from PIL import Image, ImageDraw, ImageFont, ImageOps

ROOT = Path(__file__).resolve().parents[1]
VERSIONS = ("ExtensionGraphique", "MangaManagerExpert", "MangaManagerFinal")
W, H = 1280, 720

def font(size, bold=False):
    names = [
        "C:/Windows/Fonts/arialbd.ttf" if bold else "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf" if bold else "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
    ]
    for name in names:
        if Path(name).is_file():
            return ImageFont.truetype(name, size)
    return ImageFont.truetype("DejaVuSans-Bold.ttf" if bold else "DejaVuSans.ttf", size)

def wrap(draw, text, f, width):
    lines = []
    for para in str(text).splitlines():
        line = ""
        for word in para.split():
            trial = (line + " " + word).strip()
            if line and draw.textlength(trial, font=f) > width:
                lines.append(line)
                line = word
            else:
                line = trial
        if line:
            lines.append(line)
    return lines

def block(draw, text, x, y, width, height, size, minimum, color, bold=False):
    for s in range(size, minimum-1, -1):
        f = font(s, bold)
        lines = wrap(draw, text, f, width)
        line_height = s + max(7, s//4)
        if len(lines)*line_height <= height and all(draw.textlength(l,font=f)<=width for l in lines):
            for i,line in enumerate(lines):
                draw.text((x,y+i*line_height), line, font=f, fill=color, anchor="lt")
            return
    raise ValueError("Texte trop long pour la carte : " + str(text)[:80])

def carte(manga, cover):
    img = Image.new("RGB", (W, H), "#101725")
    d = ImageDraw.Draw(img)
    for y in range(H):
        d.line((0,y,W,y), fill=(15+int(y*8/H), 22+int(y*6/H), 36+int(y*9/H)))
    d.rounded_rectangle((30,30,1250,690), radius=24, outline="#2e3d57", width=2)
    d.rounded_rectangle((56,62,440,658), radius=18, fill="#0b111c")
    with Image.open(cover) as source:
        source = ImageOps.exif_transpose(source).convert("RGB")
        art = ImageOps.contain(source,(350,562), Image.Resampling.LANCZOS)
        x = 56 + (384-art.width)//2
        y = 62 + (596-art.height)//2
        img.paste(art,(x,y))
    d.line((474,65,474,656), fill="#35415b", width=2)
    d.text((510,65),"MANGA MANAGER  /  FICHE VIDÉO",font=font(17,True),fill="#a5b4fc",anchor="lt")
    block(d,manga["title"],510,103,700,105,42,24,"#f8fafc",True)
    score = manga.get("score")
    score_text = f"{score:g}/10" if isinstance(score,(int,float)) else "Non renseigné"
    meta = "Note : " + score_text + "   •   " + (str(manga.get("author") or "Auteur non renseigné"))
    block(d,meta,510,220,700,52,20,16,"#c5cfe0")
    genres = " · ".join(manga.get("genres") or ["Genres non renseignés"])
    block(d,genres,510,278,700,57,20,16,"#a5b4fc",True)
    d.line((510,346,1215,346),fill="#35415b",width=2)
    d.text((510,374),"SYNOPSIS",font=font(19,True),fill="#a5b4fc",anchor="lt")
    block(d,manga.get("synopsis") or "Synopsis non renseigné.",510,417,700,207,26,18,"#e5edf6")
    d.text((510,652),"Présentation du catalogue • ID " + str(manga["mal_id"]),font=font(16),fill="#94a3b8",anchor="lb")
    return img

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--version", choices=VERSIONS, default=VERSIONS[0])
    p.add_argument("--jobs", type=int, default=min(4,os.cpu_count() or 1))
    p.add_argument("--installer", action="store_true", help="Remplacer les vidéos après génération complète.")
    args = p.parse_args()
    root = ROOT / args.version
    data = json.loads((root/"mangas.json").read_text(encoding="utf-8-sig"))["data"]
    assert len({m["mal_id"] for m in data}) == len(data), "Identifiants dupliqués."
    checked = []
    for m in data:
        cover = root / m["media"]["cover"]
        target = root / m["media"]["trailer"]
        if not cover.is_file() or target.parent.resolve() != (root/"assets/videos").resolve() or target.suffix.lower() != ".mp4":
            raise ValueError(f"Chemin média invalide pour ID {m['mal_id']}")
        checked.append((m,cover,target))
    if len({target.name for _,_,target in checked}) != len(checked):
        raise ValueError("Noms de vidéos dupliqués.")
    out = root/"assets/videos_nouvelles"
    out.mkdir(parents=True,exist_ok=True)
    def generate(item):
        m,cover,target = item
        with tempfile.TemporaryDirectory() as tmp:
            card_path = Path(tmp)/"card.png"
            carte(m,cover).save(card_path)
            tempvid = out/(target.stem+".temp.mp4")
            subprocess.run(["ffmpeg","-nostdin","-y","-hide_banner","-loglevel","error",
                            "-loop","1","-framerate","12","-i",str(card_path),"-t","20",
                            "-c:v","libx264","-preset","veryfast","-crf","23","-threads","1",
                            "-pix_fmt","yuv420p","-an","-movflags","+faststart",str(tempvid)],check=True)
            tempvid.replace(out/target.name)
        return m["mal_id"]
    with concurrent.futures.ThreadPoolExecutor(max_workers=max(1,args.jobs)) as executor:
        for i,id_ in enumerate(executor.map(generate,checked),1):
            print(f"{i}/{len(checked)} — ID {id_} : OK",flush=True)
    if args.installer:
        for _,_,target in checked:
            shutil.copy2(out/target.name,target)
        for _,_,target in checked:
            (out/target.name).unlink()
        if not any(out.iterdir()):
            out.rmdir()
    print(f"{len(checked)} vidéos générées." + (" Installées." if args.installer else ""))

if __name__ == "__main__":
    main()
