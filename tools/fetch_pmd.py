#!/usr/bin/env python3
"""Download PMD SpriteCollab sheets into tools/pmd_cache (committed to the repo).

After this, pack_pmd.py works fully offline. Fetches AnimData.xml plus the sheet
of every action pack_pmd.py knows about (ACTIONS_ALL, including Attack/Hop/Sit
even though the default pack leaves them out), for normal and shiny.

  .venv/bin/python tools/fetch_pmd.py              # 1..386
  .venv/bin/python tools/fetch_pmd.py 152 251      # a dex range (inclusive)
  .venv/bin/python tools/fetch_pmd.py 25 25        # one species

Sprites: PMD SpriteCollab (CC BY-NC). See CREDITS.md.
"""
import os
import sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(__file__))
import pack_pmd as P

THREADS = 12


def get(url, dest, tries=3):
    if os.path.exists(dest):
        return 'have'
    for _ in range(tries):
        try:
            if P.fetch(url, dest):
                return 'new'
        except Exception:
            pass
    return 'missing'


def one(job):
    dexnum, shiny = job
    sub = '/0000/0001' if shiny else ''
    folder = os.path.join(P.CACHE, f'{dexnum:04d}{"s" if shiny else ""}')
    base = f'{P.BASE}/{dexnum:04d}{sub}'
    if get(f'{base}/AnimData.xml', os.path.join(folder, 'AnimData.xml')) == 'missing':
        return (job, 'no AnimData')
    anims = P.load_animdata(folder)
    miss = []
    for aid, name, row in P.ACTIONS_ALL:
        a = anims.get(name)
        if not a:
            continue
        src = a[3]
        if get(f'{base}/{src}-Anim.png', os.path.join(folder, f'{src}-Anim.png')) == 'missing':
            miss.append(src)
    return (job, ','.join(miss) if miss else 'ok')


if __name__ == '__main__':
    lo, hi = (int(sys.argv[1]), int(sys.argv[2])) if len(sys.argv) >= 3 else (1, 386)
    jobs = [(n, s) for n in range(lo, hi + 1) for s in (False, True)]
    bad = 0
    with ThreadPoolExecutor(THREADS) as ex:
        for i, (job, res) in enumerate(ex.map(one, jobs), 1):
            if res != 'ok':
                bad += 1
                print(f'#{job[0]:03d}{" shiny" if job[1] else ""}: {res}')
            if i % 50 == 0:
                print(f'... {i}/{len(jobs)}', flush=True)
    print(f'done: {len(jobs)} sets, {bad} with something missing')
