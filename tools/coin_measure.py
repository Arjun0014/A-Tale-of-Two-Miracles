"""Measure the coin in a last-frame PNG against a clean paper plate: bounding box, centre, width, tilt. Pixels from top left."""
import subprocess as sp, sys
W, H = 1920, 1080
def load(p): return sp.run(['ffmpeg', '-v', 'error', '-i', p, '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-'], stdout=sp.PIPE, check=True).stdout
a, b = load(sys.argv[1]), load(sys.argv[2]); thr = 60; xs0 = W; xs1 = 0; ys0 = H; ys1 = 0; cols = {}
for y in range(300, 700):
    for x in range(500, 1420):
        i = (y * W + x) * 3; d = abs(a[i] - b[i]) + abs(a[i + 1] - b[i + 1]) + abs(a[i + 2] - b[i + 2])
        if d > thr: xs0 = min(xs0, x); xs1 = max(xs1, x); ys0 = min(ys0, y); ys1 = max(ys1, y); c = cols.setdefault(x, [y, y]); c[1] = y
mid = lambda x: sum(cols[x]) / 2
print('x', xs0, xs1, 'y', ys0, ys1, '| centre', (xs0 + xs1 + 1) / 2, (mid(xs0 + 20) + mid(xs1 - 20)) / 2, '| width', xs1 - xs0 + 1, '| rim thickness mid', cols[960][1] - cols[960][0] + 1, '| slope px over 400:', round(mid(1160) - mid(760), 1))
