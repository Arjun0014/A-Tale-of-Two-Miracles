// Motion and colour test only. Never include this in the film.
exports.renderFrame=(canvas,f)=>{
 const ctx=canvas.getContext('2d');
 ctx.fillStyle='#F2E5CC';ctx.fillRect(0,0,640,360);
 ctx.fillStyle='#211e1c';ctx.fillRect(35+f*24,144,18,72);
}
