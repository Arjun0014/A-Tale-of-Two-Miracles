#!/usr/bin/env python3
"""check.py <file.mp4> <width> <height> <fps> [seconds=120] : verifies the encoded master. Exit 0 only if every line says ok."""
import json, struct, subprocess, sys
f, W, H, FPS = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4]); SEC = int(sys.argv[5]) if len(sys.argv) > 5 else 120
j = json.loads(subprocess.check_output(['ffprobe', '-v', 'error', '-count_packets', '-show_streams', '-show_format', '-of', 'json', f])); st = j['streams']; v = st[0]; bad = 0
def t(name, ok, got):
    global bad; bad += not ok; print(('ok   ' if ok else 'FAIL ') + name + ': ' + str(got))
t('one stream, video only (no audio, no subtitles)', len(st) == 1 and v['codec_type'] == 'video', [s['codec_type'] for s in st])
t('codec', v['codec_name'] == 'h264', v['codec_name'] + ' ' + v.get('profile', '')); t('size', (v['width'], v['height']) == (W, H), f"{v['width']}x{v['height']}"); t('square pixels', v.get('sample_aspect_ratio', '1:1') in ('1:1', '0:1'), v.get('sample_aspect_ratio'))
t('pixel format', v['pix_fmt'] == 'yuv420p', v['pix_fmt']); t('colour', (v.get('color_space'), v.get('color_primaries'), v.get('color_transfer'), v.get('color_range')) == ('bt709', 'bt709', 'bt709', 'tv'), (v.get('color_space'), v.get('color_primaries'), v.get('color_transfer'), v.get('color_range')))
t('constant frame rate', v['r_frame_rate'] == v['avg_frame_rate'] == f'{FPS}/1', v['r_frame_rate'] + ' ' + v['avg_frame_rate']); t('frame count', int(v['nb_read_packets']) == FPS * SEC, v['nb_read_packets']); t('duration', abs(float(j['format']['duration']) - SEC) < 1e-3, j['format']['duration'])
order = []
with open(f, 'rb') as h:
    pos = 0; h.seek(0, 2); end = h.tell()
    while pos < end:
        h.seek(pos); n, k = struct.unpack('>I4s', h.read(8)); n = struct.unpack('>Q', h.read(8))[0] if n == 1 else n; order.append(k.decode('latin1')); pos += n or end
t('fast start (moov before mdat)', order.index('moov') < order.index('mdat'), order)
r = subprocess.run(['ffmpeg', '-v', 'error', '-xerror', '-i', f, '-f', 'null', '-'], capture_output=True, text=True); t('decodes completely without errors', r.returncode == 0 and not r.stderr, r.stderr[:200] or 'clean')
print(f"size {int(j['format']['size'])/1e6:.1f} MB, {int(j['format']['bit_rate'])/1e6:.1f} Mbit/s"); print('PASSED' if not bad else f'{bad} FAILED'); sys.exit(bool(bad))
