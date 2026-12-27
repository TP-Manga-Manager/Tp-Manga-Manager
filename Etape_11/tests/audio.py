"""Lancer avec Python 3 sous Windows, depuis le dossier Etape_11."""
import subprocess,sys,pathlib
exe=pathlib.Path(sys.argv[1]).resolve()
def test(keys,*args):
    p=subprocess.run([str(exe),*args],input=''.join(str(k)+'\n' for k in keys),
                     encoding='utf-8',errors='replace',capture_output=True,check=True,timeout=25)
    assert 'Au revoir' in p.stdout
    return p.stdout
s=test([13,1,0,"",5,13,3,1,2,3,7,0,7,100,7,101,6,-1,6,100,4,8,1,8,0,0,"",13,2,3,5,5,0,"",0])
for msg in ['Lecture en cours','Lecture en pause','Lecture reprise','Volume piste : 0 %','Volume piste : 100 %','Volume invalide','Lecture arretee','Son desactive']:
    assert msg in s,msg
assert s.count('Lecture en pause')==2
assert 'Fichier media introuvable' in test([5,102,3,1,0,0,"",0],'tests/mangas_test_etape8.json')
print('OK : deux lecteurs, pause, reprise, arret, coupure, limites et fichier absent.')
