#!/usr/bin/env python3
"""audit.py <video> [first frame] : frame-to-frame change of a draft or master, at 160x90 grey. Prints sudden jumps (a frame whose change is far above its neighbours),
frozen runs and the ten largest changes. Decodes with ffmpeg only; no other packages."""
import subprocess, sys
v = sys.argv[1]; f0 = int(sys.argv[2]) if len(sys.argv) > 2 else 0; W, H = 160, 90; N = W * H
p = subprocess.Popen(['ffmpeg', '-v', 'error', '-i', v, '-vf', f'scale={W}:{H}:flags=area,format=gray', '-f', 'rawvideo', '-'], stdout=subprocess.PIPE, bufsize=N * 64)
prev = None; pp = None; d = []; m = []; d2 = []
while True:
    b = p.stdout.read(N)
    if len(b) < N: break
    m.append(sum(b) / N)
    if prev is not None: d.append(sum(abs(x - y) for x, y in zip(b, prev)) / N)
    if pp is not None: d2.append(sum(abs(x - y) for x, y in zip(b, pp)) / N)
    pp, prev = prev, b
n = len(m); print(f'{n} frames, mean luma {min(m):.1f}..{max(m):.1f}')
sp = [i for i in range(2, len(d) - 2) if d[i] > .35 and d[i] > 2.6 * max(d[i - 2], d[i - 1], d[i + 1], d[i + 2])]
st = [i for i in range(3, len(d) - 3) if d[i] > .5 and (d[i] > 3 * max(d[i - 3:i]) or d[i] > 3 * max(d[i + 1:i + 4]))]
print('single-frame jumps:', [f'{f0 + i + 1} ({d[i]:.2f})' for i in sp] or 'none'); print('sudden starts/stops:', [f'{f0 + i + 1} ({d[i]:.2f})' for i in st if i not in sp] or 'none')
sh = [(f0 + i + 1, d2[i] / max(1e-6, .5 * (d[i] + d[i + 1])), d[i]) for i in range(len(d2)) if d[i] > 4]; lo = sorted(sh, key=lambda q: q[1])[:8]
print('shimmer (change over two frames / change over one; 2 = smooth travel, 1 = frames do not match). lowest where change > 4 levels:', [f'{a}:{b:.2f} ({c:.1f})' for a, b, c in lo] or 'no fast passages')
run = 0; fr = []
for i, x in enumerate(d + [9]):
    if x == 0: run += 1
    else:
        if run >= 6: fr.append((f0 + i - run, run))
        run = 0
print('frozen runs (>= 6 identical frames at this size):', fr or 'none'); print('largest changes:', [f'{f0 + i + 1}:{d[i]:.2f}' for i in sorted(range(len(d)), key=lambda i: -d[i])[:10]])
