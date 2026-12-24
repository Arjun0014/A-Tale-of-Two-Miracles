"""Decode every frame and reject any extra stream including silent audio."""
import json, subprocess as sp, sys
def require(valid,msg):
    if not valid: raise SystemExit(msg)
p=sys.argv[1]
probe='--probe' in sys.argv
data=json.loads(sp.check_output(['ffprobe','-v','error','-count_frames','-show_streams','-show_format','-of','json',p]))
require(len(data['streams'])==1,'Exactly one stream allowed')
s=data['streams'][0]
for k,v in dict(codec_type='video',codec_name='h264',pix_fmt='yuv420p',color_space='bt709',color_primaries='bt709',color_transfer='bt709',sample_aspect_ratio='1:1',width=640 if probe else 1920,height=360 if probe else 1080,avg_frame_rate='24/1',nb_read_frames='24' if probe else '2304').items():
    require(s.get(k)==v,f'{k}: expected {v}, got {s.get(k)}')
require(abs(float(data['format']['duration'])-(1 if probe else 96))<.001,'duration mismatch')
pts=sp.check_output(['ffprobe','-v','error','-show_entries','frame=best_effort_timestamp_time','-of','json',p])
for i,f in enumerate(json.loads(pts)['frames']):
    require(abs(float(f['best_effort_timestamp_time'])-i/24)<.0001,'Nonuniform PTS at '+str(i))
sp.run(['ffmpeg','-v','error','-xerror','-i',p,'-f','null','-'],check=True)
print('Technical checks passed:',p,s['nb_read_frames'],'frames, one video stream, no audio.')
