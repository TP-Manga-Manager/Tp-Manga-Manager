import json, pathlib, sys, subprocess, os
P=pathlib.Path
exe=P(sys.argv[1]).resolve()
os.chdir(P(__file__).resolve().parents[1])
def run(s,nom='mangas.json',ok=True):
    p=subprocess.run([str(exe),nom],input=s,text=True,encoding='utf8',capture_output=True,timeout=15)
    assert (p.returncode==0)==ok,(nom,p.stderr)
    return p.stdout
d=json.load(open('mangas.json',encoding='utf8'))['data']
assert len(d)==len({m['mal_id'] for m in d})==100
for m in d:
    assert all(m[k] for k in ['author','genres','date','original_title','synopsis','characters'])
    if m['mal_id'] in [117195,107237]: assert 'à confirmer' in m['synopsis']
    assert isinstance(m['characters'],list) and 'audio' in m['media']
    a=run('5\n%d\n0\n'%m['mal_id'])
    assert m['title'] in a and (m['synopsis'] or 'Non renseigne') in a
    assert (m['original_title'] or 'Non renseigne') in a
assert 'Monster' in run('2\n1\nurasawa\n0\n')
assert 'Naruto' in run('2\n1\nAventure\n0\n')
assert 'Kimetsu no Yaiba' in run('2\n1\nDemon Slayer\n0\n')
assert 'Exemple ancien' in run('5\n1001\n0\n','tests/mangas_ancien_format.json')
a=run('5\n101\n5\n103\n5\n105\n0\n','tests/mangas_test_etape6.json')
for k in ['5 mangas charges, 2 ignores','Nara','Tilo','Score : 0.00','Chapitres : Inconnu','Score : Inconnu']:assert k in a,k
run('0\n','tests/json_invalide.json',False)
print('OK : 100 fiches, recherches, ancien format, valeurs absentes, zero, doublon et JSON invalide.')
