"""Write out/manifest.json: every delivered file with size and SHA-256, the film's measured stream properties, and the exact source revision."""
import hashlib, json, os, subprocess as sp
def h(p):
    d = hashlib.sha256()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''): d.update(b)
    return {'path': p, 'bytes': os.path.getsize(p), 'sha256': d.hexdigest()}
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
s = json.loads(sp.check_output(['ffprobe', '-v', 'error', '-count_packets', '-show_streams', '-show_format', '-of', 'json', 'out/miracles.mp4']))
v = s['streams'][0]; walk = lambda d: sorted(os.path.join(r, f) for r, _, fs in os.walk(d) for f in fs)
ver = lambda c: sp.check_output(c, text=True).splitlines()[0]
m = {'title': 'A Tale of Two Miracles', 'film': {**{k: v[k] for k in ('codec_name', 'profile', 'width', 'height', 'pix_fmt', 'color_space', 'color_range', 'avg_frame_rate', 'sample_aspect_ratio')}, 'frames': int(v['nb_read_packets']), 'duration_s': float(s['format']['duration']), 'streams': len(s['streams']), 'bit_rate': int(s['format']['bit_rate'])},
     'seed': 20481225, 'renderer': 'original C++20 software renderer in src/ (CPU, OpenMP; no GPU, no image input)', 'versions': {'compiler': ver(['g++', '--version']), 'ffmpeg': ver(['ffmpeg', '-version']), 'python': ver(['python3', '--version'])},
     'rebuild': ['make -j4', 'bin/miracles bake all', 'JOBS=4 THREADS=2 tools/render_film.sh', 'CRF=14 tools/encode_master.sh', 'tools/deliver.sh', 'python3 tools/manifest.py'],
     'delivered': [h(p) for p in ['out/miracles.mp4', 'out/last.png', 'out/paper.png', 'out/coin.json', 'out/contact.png', 'out/source-revision.txt'] + walk('out/review')],
     'source': [h(p) for p in walk('src') + walk('tools') + ['Makefile', 'package.json', 'package-lock.json']]}
json.dump(m, open('out/manifest.json', 'w'), indent=1); print(len(m['delivered']), 'delivered files,', len(m['source']), 'source files,', m['film'])
