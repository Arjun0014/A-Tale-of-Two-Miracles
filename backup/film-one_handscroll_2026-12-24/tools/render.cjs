// Offline drawing harness. Artistic implementation belongs in src/film.cjs.
const fs=require('node:fs'), path=require('node:path');
const {createCanvas}=require('@napi-rs/canvas'), {spawn}=require('node:child_process'), {once}=require('node:events');
async function main(){
 const mode=process.argv[2], probe=mode==='probe';
 if(!['probe','film'].includes(mode))throw Error('Specify probe or film');
 const first=Number(process.argv[3]||0),end=Number(process.argv[4]||(probe?24:2304));
 if(!Number.isInteger(first)||!Number.isInteger(end)||first<0||end>2304||end<=first)throw Error('Bad frame range');
 const w=probe?640:1920,h=probe?360:1080;
 const stem=probe?'probe':first===0&&end===2304?'miracles':'part-'+first+'-'+end;
 fs.mkdirSync('out',{recursive:true});
 const src=path.resolve('src',probe?'probe.cjs':'film.cjs');
 if(!fs.existsSync(src))throw Error('Author src/film.cjs before rendering. Read CLAUDE.md.');
 const scene=require(src);
 if(scene.init)await scene.init({width:w,height:h,fps:24});
 let encoder,done;
 try {
  const faults=[];
  encoder=spawn('ffmpeg',['-hide_banner','-loglevel','error','-y','-f','image2pipe','-framerate','24','-vcodec','png','-i','pipe:0','-map','0:v:0','-an','-vf','scale=out_color_matrix=bt709:out_range=tv,format=yuv444p,colorspace=iall=bt709:itrc=iec61966-2-1:all=bt709:format=yuv420p,setsar=1','-c:v','libx264','-preset','medium','-crf','15','-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709','-metadata','title=A Tale of Two Miracles','-movflags','+faststart','out/'+stem+'.partial.mp4'],{stdio:['pipe','inherit','inherit']});
  done=once(encoder,'close');
  encoder.stdin.on('error',e=>faults.push(String(e)));
  for(let f=first;f<end;f++){
   const canvas=createCanvas(w,h);
   await scene.renderFrame(canvas,f);
   if(faults.length)throw Error(faults.join('\n'));
   const png=canvas.toBuffer('image/png');
   await new Promise((ok,bad)=>encoder.stdin.write(png,e=>e?bad(e):ok()));
   if(f===first||f===end-1||f%240===0)fs.writeFileSync('out/'+stem+'-'+f+'.png',png);
   if(f%120===0)console.log('Frame',f);
  }
  encoder.stdin.end();const [status]=await done;
  if(status!==0)throw Error('Encoding failed '+status);
  fs.renameSync('out/'+stem+'.partial.mp4','out/'+stem+'.mp4');
 }finally{if(encoder&&encoder.exitCode===null)encoder.kill();}
}
main().catch(e=>{console.error(e);process.exitCode=1});
