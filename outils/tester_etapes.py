#!/usr/bin/env python3
"""Compilation et tests console des 12 jalons et des 3 versions graphiques.
Exécuter avec Python 3 et g++ C++17. Aucun catalogue réel n'est modifié.
Le test ne compile pas Qt : voir Tester_MangaManagerFinal.bat pour l'interface.
"""
from pathlib import Path
import json, os, re, subprocess, tempfile, shutil, concurrent.futures, argparse
ROOT=Path(__file__).resolve().parents[1]
STAGES=[f'Etape{i}' for i in range(1,10)]+[f'Etape_{i}' for i in range(10,13)]+['ExtensionGraphique','MangaManagerExpert','MangaManagerFinal']
def verifier(stage,build):
    src=ROOT/stage; dest=build/stage;dest.mkdir(parents=True,exist_ok=True)
    exclude={'main_graphique.cpp','InterfaceGraphique.cpp','InterfaceLecture.cpp','InterfaceApi.cpp','InterfaceAmbiance.cpp','ProfilLecture.cpp','ApiManga.cpp'}
    sources=[str(p) for p in sorted(src.glob('*.cpp')) if p.name not in exclude]
    exe=dest/('manga.exe' if os.name=='nt' else 'manga')
    compilation=subprocess.run(['g++','-std=c++17','-O0',*sources,'-o',str(exe)]+(['-lshell32','-lwinmm'] if os.name=='nt' and stage not in STAGES[:6] else []),capture_output=True,text=True,encoding='utf-8',errors='replace')
    (dest/'compilation.log').write_text(compilation.stdout+compilation.stderr,encoding='utf-8')
    if compilation.returncode: return {'etape':stage,'compilation':False,'tests':False,'detail':compilation.stderr[-1500:]}
    scenario=dest/'scenario';scenario.mkdir(exist_ok=True)
    shutil.copyfile(src/'mangas.json',scenario/'mangas.json')
    if (src/'config.json').is_file():shutil.copyfile(src/'config.json',scenario/'config.json')
    # Tests in a temporary folder, without opening external players or modifying project data.
    n=STAGES.index(stage)+1
    tests=[]
    if n<=3: tests=[('chargement et affichage','',('Naruto','100'))]
    else:
        tests=[('catalogue et sortie','1\n0\n',('Naruto','100')),
               ('recherche par titre','2\n1\nNaruto\n0\n',('Naruto',)),
               ('recherche par ID','2\n2\n11\n0\n',('Naruto',)),
               ('top 5','3\n0\n',('TOP',))]
        if n>=6:
            tests.append(('fiche et synopsis','5\n11\n'+('0\n' if n>=7 else '')+'0\n',('Naruto','Synopsis')))
        if n==8: tests.append(('menu audio','11\n0\n0\n',('Audio',)))
        if n>=9: tests.append(('recherche personnage','9\nNaruto\n0\n',('Naruto Uzumaki',)))
        if n>=10: tests.append(('dimensions console','10\n3\n0\n0\n',('AFFICHAGE',)))
        if n>=11: tests.append(('menu disposition','11\n0\n0\n',('DISPOSITION',)))
    results=[]
    for idx,(nom,entree,attendus) in enumerate(tests):
        try:
            p=subprocess.run([str(exe)],cwd=scenario,input=entree,capture_output=True,text=True,encoding='utf-8',errors='replace',timeout=8)
            log=p.stdout+'\n'+p.stderr
            (dest/f'test_{idx+1}.log').write_text(log,encoding='utf-8')
            success=p.returncode==0 and all(v.casefold() in log.casefold() for v in attendus)
            results.append({'test':nom,'ok':success,'detail':f'code {p.returncode}' if not success else ''})
        except subprocess.TimeoutExpired:results.append({'test':nom,'ok':False,'detail':'délai dépassé'})
    return {'etape':stage,'compilation':True,'tests':all(x['ok'] for x in results),'scenarios':results}
if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('--sortie',type=Path,default=ROOT/'rapports_etapes');parser.add_argument('--jobs',type=int,default=2)
    args=parser.parse_args(); dest=args.sortie.resolve();dest.mkdir(parents=True,exist_ok=True)
    with concurrent.futures.ThreadPoolExecutor(max_workers=max(1,args.jobs)) as pool:
        futures={pool.submit(verifier,s,dest):s for s in STAGES};r={}
        for f in concurrent.futures.as_completed(futures):
            res=f.result();r[res['etape']]=res
            print(res['etape'], 'PASS' if res['compilation'] and res['tests'] else 'ECHEC', flush=True)
    result=[r[s] for s in STAGES]
    (dest/'resultats.json').write_text(json.dumps(result,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    raise SystemExit(0 if all(x['compilation'] and x['tests'] for x in result) else 1)
