#!/usr/bin/env python3
"""Contrôle le catalogue et les médias des trois versions, sans rien modifier.
Option --ffprobe : inspecte le codec, les dimensions et la durée des 100 MP4.
"""
from pathlib import Path
from hashlib import sha256
import argparse
import json
import subprocess

ROOT = Path(__file__).resolve().parents[1]
VERSIONS = ("ExtensionGraphique","MangaManagerExpert","MangaManagerFinal")
def check(probe=False):
    reference = None
    catalogue_reference = None
    for version in VERSIONS:
        root = ROOT/version
        data = json.loads((root/"mangas.json").read_text(encoding="utf-8-sig"))["data"]
        assert len(data)==100 and len({m["mal_id"] for m in data})==100, version
        if catalogue_reference is None:
            catalogue_reference = data
        assert data==catalogue_reference, "Catalogues différents"
        refs = json.loads((root/"assets/sources_affiches.json").read_text(encoding="utf-8"))
        assert set(refs)=={str(m["mal_id"]) for m in data}, version
        manifest = {}
        for m in data:
            id_ = m["mal_id"]
            assert m["synopsis"].strip() and m["title"].strip(), id_
            for key, extension in (("cover",".png"),("trailer",".mp4")):
                rel = m["media"][key]
                path = root/rel
                assert path.is_file() and path.suffix.lower()==extension and path.stem==str(id_), (version,rel)
                blob = path.read_bytes()
                assert blob, path
                if key=="cover":
                    assert blob[:8]==b"\x89PNG\r\n\x1a\n",path
                else:
                    assert b"ftyp" in blob[:32],path
                manifest[(id_,key)] = sha256(blob).hexdigest()
                if probe and key=="trailer" and reference is None:
                    out=subprocess.check_output(["ffprobe","-v","error","-show_streams","-show_format","-of","json",str(path)],text=True)
                    j=json.loads(out)
                    stream=next(s for s in j["streams"] if s["codec_type"]=="video")
                    assert (stream["codec_name"],stream["width"],stream["height"])==("h264",1280,720), path
                    assert abs(float(j["format"]["duration"])-20)<0.25,path
                    assert not any(s["codec_type"]=="audio" for s in j["streams"]),path
        if reference is None:
            reference = manifest
        assert manifest==reference,"Des médias diffèrent entre les versions"
        print(f"{version} : 100/100 couvertures, 100/100 vidéos, 100/100 synopsis")
    print("Médias identiques par empreinte SHA-256 ; vérification réussie.")
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("--ffprobe",action="store_true")
    check(p.parse_args().ffprobe)
