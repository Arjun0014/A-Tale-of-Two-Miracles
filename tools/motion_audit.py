"""Find pops, flashes and freezes: per-frame mean luma and mean absolute difference at 160x90.
usage: motion_audit.py film.mp4 [first_frame]   prints outliers against the local median."""
import subprocess as sp, sys, statistics as st
p = sys.argv[1]; base = int(sys.argv[2]) if len(sys.argv) > 2 else 0; W, H = 160, 90; n = W * H
raw = sp.run(['ffmpeg', '-v', 'error', '-i', p, '-vf', f'scale={W}:{H}:flags=area,format=gray', '-f', 'rawvideo', '-'], stdout=sp.PIPE, check=True).stdout
F = [raw[i:i + n] for i in range(0, len(raw), n)]; mean = [sum(f) / n for f in F]
d = [0.0] + [sum(abs(a - b) for a, b in zip(F[i], F[i - 1])) / n for i in range(1, len(F))]
bad = []
for i in range(1, len(F)):
    lo, hi = max(1, i - 6), min(len(F), i + 7); med = st.median(d[lo:i] + d[i + 1:hi]) if hi - lo > 2 else d[i]
    if d[i] > 2.5 * med + .35: bad.append((i + base, 'spike', round(d[i], 2), round(med, 2)))
    if i > 1 and d[i] < .004 and i + base < 2300: bad.append((i + base, 'frozen', round(d[i], 4), round(med, 3)))
    if abs(mean[i] - mean[i - 1]) > 4: bad.append((i + base, 'luma jump', round(mean[i - 1], 1), round(mean[i], 1)))
print(len(F), 'frames; outliers:', len(bad)); [print(*b) for b in bad]
print('mean diff per second:', ' '.join(f'{sum(d[s:s+24])/max(1,len(d[s:s+24])):.2f}' for s in range(0, len(d), 24)))
