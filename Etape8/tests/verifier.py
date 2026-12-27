"""Depuis Etape8, lancer python tests/verifier.py chemin_du_programme."""
import json,os,sys,subprocess,pathlib
P=pathlib.Path
exe=P(sys.argv[1]).resolve()
os.chdir(P(__file__).resolve().parents[1])
d=json.loads(P('mangas.json').read_text(encoding='utf8'))['data']
assert len(d)==len(set(x['mal_id'] for x in d))==100
assert len(set(x['media']['cover'] for x in d))==100
for m in d:
    assert P(m['media']['trailer']).read_bytes()[4:8]==b'ftyp'
    assert P(m['media']['cover']).read_bytes().startswith(b'\x89PNG\r\n\x1a\n')
def run(inputs,*files):
    p=subprocess.run([str(exe),*files],input=inputs,text=True,capture_output=True,timeout=15,check=True)
    assert 'Au revoir' in p.stdout
    return p.stdout
s=run('9\n3\n4\n6\n19\n5\n0\n5\n144267\n0\n0\n')
for key in ('100 mangas charges, 0 ignores','[100/100]','[19/100]','144267','Kaoru Hana'):
    assert key in s,key
s=run('5\n102\n1\n2\n0\n5\n103\n1\n0\n0\n','tests/mangas_test_etape7.json')
assert s.count('Fichier media introuvable')==2 and 'Chemin refuse' in s and 'Apercu texte' in s
s=run('10\n0\n0\n')
for k in ('cover','trailer'):
    path=json.loads(P('demo.json').read_text())['data'][0]['media'][k]
    assert P(path).stat().st_size>0 and path in s
print('OK : catalogue, galerie, fiches, repli, chemins et demo.')
