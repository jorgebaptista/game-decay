// Original pixel landscape. Draw at a fixed resolution so the silhouettes stay sharp.
(() => {
  const ctx = document.querySelector('#land').getContext('2d');
  let seed = 41;
  function random() {
    seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0;
    return seed / 4294967296;
  }
  function box(x, y, w, h, color) {
    ctx.fillStyle = color;
    ctx.fillRect(Math.floor(x), Math.floor(y), Math.ceil(w), Math.ceil(h));
  }
  function disc(x, y, r, color) {
    for (let i = -r; i <= r; ++i) {
      const width = Math.floor(Math.sqrt(r*r - i*i));
      box(x-width, y+i, 2*width+1, 1, color);
    }
  }
  function line(x1, y1, x2, y2, color) {
    const n = Math.max(Math.abs(x2-x1), Math.abs(y2-y1));
    for (let i = 0; i <= n; ++i)
      box(x1 + (x2-x1)*i/n, y1 + (y2-y1)*i/n, 1, 1, color);
  }
  const dark = '#090f18', ink = '#101725', gold = '#ffcb79';
  const sky = ctx.createLinearGradient(0,0,0,154);
  for (const [at, color] of [[0,'#080f1c'],[.32,'#24314a'],[.53,'#75445b'],
      [.68,'#cb6657'],[.82,'#f69762'],[1,'#ffcb83']]) sky.addColorStop(at, color);
  box(0,0,480,192,sky);
  for (let i = 0; i < 160; ++i) {
    let x = random()*480, y = random()*86;
    box(x,y,1,1,random() < .4 ? '#ffe3a7' : '#977d85');
    if (i % 22 === 0) {
      box(x-1,y,3,1,'#e1ac80'); box(x,y-2,1,5,'#edd19e');
    }
  }
  const glow = ctx.createRadialGradient(320,92,16,320,92,86);
  glow.addColorStop(0,'#ffac4eb0'); glow.addColorStop(1,'#ff864400');
  box(220,0,200,170,glow);
  disc(320,92,22,'#ffca73'); disc(320,91,21,'#ffe7a4');
  for (let i = 0; i < 56; ++i) {
    const x = random()*480, y = random()*58+59;
    const c = i%2 ? '#f5a46f66' : '#773f5766';
    box(x,y,12+random()*54,1,c);
    box(x+8,y-2,random()*30,2,c);
  }

  function ridge(points, color, light) {
    for (let i = 1; i < points.length; ++i) {
      let [x,y] = points[i-1], [end,to] = points[i];
      let noise = 0;
      for (let k = x; k < end; ++k) {
        noise = noise * .81 + random()*2.2 - 1.1;
        const top = y + (to-y)*(k-x)/(end-x) + noise;
        box(k,top,1,193-top,color);
        if (light && (to > y) === (k < 310))
          box(k,top,1,1 + random()*3,light);
      }
    }
  }
  ridge([[0,94],[54,79],[90,107],[128,88],[162,108],[176,103],[208,124],
    [246,106],[269,114],[291,101],[323,120],[392,92],[414,70],[444,92],[480,63]],
    '#824356','#b75859');
  ridge([[0,70],[25,79],[39,73],[107,128],[138,111],[181,133],[199,126],[227,139],
    [263,124],[305,136],[349,97],[378,126],[450,85],[480,100]],'#472e49','#764054');

  function tower(x,base,w,h,roof) {
    const top = base-h;
    box(x,top,w,h,ink);
    box(x,top,2,h,'#4d3042');
    if (roof) {
      for (let i = 0; i <= roof; ++i) {
        const r = Math.floor((w/2+2)*i/roof);
        box(x+w/2-r,top-roof+i,2*r+1,1,ink);
      }
      box(x+w/2,top-roof-8,1,10,ink);
    } else {
      for (let i=0; i<w; i+=4) box(x+i,top-3,2,4,ink);
    }
    for (let i=0; i<3; ++i)
      box(x+3+i*3,top+4,1,3,i*3+4<=w && random()>.35 ? gold : ink);
    if (h>28) box(x+3,top+14,2,4,'#e98954');
  }
  tower(355,118,15,37,20); tower(342,118,9,24,13); tower(370,117,10,30,15);
  tower(330,120,8,17,0); tower(380,119,8,19,0);
  box(334,104,51,18,ink); tower(350,118,10,19,0);
  for (let i=0; i<15; ++i) box(362+i,54+Math.sin(i*.45),1,i<11?4:2,'#ac4344');
  ridge([[0,108],[70,121],[130,138],[218,161],[264,150],[310,131],[337,114],
    [378,111],[403,125],[480,102]],'#241f35','#40243a');

  function pine(x,y,h,color) {
    box(x,y-h,1,h,color);
    for (let i=3;i<h-2;i++) {
      let r = Math.floor((i/h)*h*.19*(.6+(i%6)/10));
      box(x-r,y-h+i,2*r+1,1,color);
      if (i%3===0) box(x-r-1,y-h+i+1,2*r+3,1,color);
    }
  }
  for (let i=0;i<140;i++) {
    let x = random()*480;
    pine(x,166-Math.abs(x-228)*.21,6+random()*18,ink);
  }
  for (let i=0;i<28;i++) {
    let x=161+random()*171, y=161+random()*15-Math.max(0,x-253)*.25;
    box(x,y,9,7,'#17192a');
    for(let j=0;j<5;j++) box(x+4-j,y-5+j,1+j*2,1,ink);
    box(x+2,y+2,1,2,gold); box(x+6,y+2,1,2,'#db7545');
  }
  ridge([[0,114],[60,136],[102,138],[138,147],[191,169],[260,180],[340,153],
    [396,145],[433,118],[480,131]],dark);
  for (let i=0;i<86;i++) {
    const x = random()*480;
    const edge = Math.abs(x-240)/240;
    if (x<73 || x>365) pine(x,165-24*edge,10+random()*54*edge,dark);
    if (x>143 && x<365) pine(x,194-32*edge,10+random()*20,dark);
  }
  pine(16,142,102,dark); pine(452,151,87,dark); pine(474,147,116,dark);

  // The hero and a trailing scarf on the western ridge.
  box(101,114,10,10,dark); box(103,112,6,2,dark);
  box(108,114,3,3,'#da9a73'); box(109,118,3,1,gold);
  box(98,124,16,10,dark); box(113,125,2,8,'#cb8563');
  box(99,133,12,10,dark); box(109,134,5,10,dark);
  for (let j=0;j<17;j++) box(98-j*.55,125+j,9+j*.45,1,'#441e30');
  for (let j=0;j<29;j++) box(109-j,122+Math.sin(j*.29)*2,1,j<20?4:2,'#bc3d38');
  line(115,132,126,150,'#ecaf83'); line(116,132,127,150,'#8e5c4d');
  line(112,137,121,131,'#b48461');
  for (let i=0;i<5;i++) {
    const x=187+random()*72,y=80+random()*21;
    line(x-3,y-1,x,y+1,ink);line(x,y+1,x+3,y-1,ink);
  }
  const fade = ctx.createLinearGradient(0,158,0,192);
  fade.addColorStop(0,'#090f1800'); fade.addColorStop(1,dark);
  box(0,158,480,34,fade);

  const logo = document.querySelector('#logo').getContext('2d');
  const letters = [
    [254,99,97,97,97,97,97,97,97,99,254],
    [255,99,97,96,100,124,100,96,97,99,255],
    [63,99,193,192,192,192,192,192,193,99,62],
    [24,24,60,60,102,102,126,195,195,195,231],
    [231,195,195,102,102,60,24,24,24,24,60]
  ];
  for (const offset of [4,0]) letters.forEach((rows,i) => rows.forEach((mask,y) => {
    for (let x=0;x<8;x++) if (mask & (128>>x)) {
      logo.fillStyle = offset ? '#562e32' : y<6 ? '#fff1c5' : '#ffd695';
      logo.fillRect(10+i*52+x*5,2+y*4+offset,5,4);
    }
  }));

  // Typeset the same scene on a terminal grid. Sample colour across each cell,
  // but use the brightest point for tiny stars, lit windows and the sword.
  function typeset(source, columns, rows, wordmark) {
    const {width, height} = source.canvas;
    const rgb = source.getImageData(0, 0, width, height).data;
    const canvas = document.createElement('canvas');
    const cw = 12, ch = Math.round(cw * columns * height / (rows * width));
    canvas.width = columns * cw;
    canvas.height = rows * ch;
    const pen = canvas.getContext('2d');
    pen.font = 'bold ' + Math.round(cw * 1.64) + 'px Consolas, monospace';
    pen.textAlign = 'center';
    pen.textBaseline = 'middle';
    const shading = '  .,:;~-+<xouzX#%@@';
    for (let row = 0; row < rows; ++row) {
      for (let col = 0; col < columns; ++col) {
        const x0 = Math.floor(col * width / columns), x1 = Math.floor((col+1) * width / columns);
        const y0 = Math.floor(row * height / rows), y1 = Math.floor((row+1) * height / rows);
        let r=0, g=0, b=0, peak=0, brightest=0, dx=0, dy=0;
        const n = (x1-x0)*(y1-y0);
        for (let y=y0; y<y1; ++y) for (let x=x0; x<x1; ++x) {
          const i = (y*width+x)*4;
          if (!rgb[i+3]) continue;
          r+=rgb[i]; g+=rgb[i+1]; b+=rgb[i+2];
          const luma = (rgb[i]*3 + rgb[i+1]*5 + rgb[i+2]*2)/10;
          if (luma > peak) { peak=luma; brightest=i; }
          dx += luma*(x-(x0+x1-1)/2);
          dy += luma*(y-(y0+y1-1)/2);
        }
        r/=n; g/=n; b/=n;
        const light = (3*r+5*g+2*b)/10;
        const x = col*cw, y = row*ch;
        let glyph;
        if (wordmark) {
          if (light < 65) continue;
          glyph = light > 160 ? '#' : light > 100 ? '+' : ':';
        } else if (peak > 148 && peak > light*2) {
          glyph = peak > 200 ? '+' : '.';
          r=rgb[brightest]; g=rgb[brightest+1]; b=rgb[brightest+2];
        } else if (peak < 22) continue;
        else if (r > g * 2.4 && g < 80) glyph = '#';
        else if (Math.abs(dx) + Math.abs(dy) > n*35) {
          glyph = Math.abs(dx)>Math.abs(dy)*1.6 ? '|' : Math.abs(dy)>Math.abs(dx)*3 ? '-' :
            dx*dy>0 ? '/' : '\\';
        } else {
          const tone = Math.max(0, (light-15)/210);
          glyph = shading[Math.min(shading.length-1, Math.round(18*Math.pow(tone,.7) + random()-.5))];
        }
        if (wordmark || light > 26) {
          pen.fillStyle = 'rgba('+r+','+g+','+b+','+(wordmark ? .66 : .42)+')';
          pen.fillRect(x,y,cw,ch);
        }
        const boost = wordmark ? 1.25 : light < 70 ? 1.75 : 1.3;
        pen.fillStyle = 'rgb('+[r,g,b].map(v=>Math.min(255,v*boost)).join(',')+')';
        pen.fillText(glyph,x+cw/2,y+ch*.54,cw);
      }
    }
    return canvas;
  }

  const toggle = document.querySelector('#art-mode');
  const layers = [ctx, logo].map((source, i) => {
    const pixel = source.canvas;
    const ascii = i ? typeset(source,134,14,true) : typeset(source,240,64,false);
    ascii.id = pixel.id;
    ascii.setAttribute('aria-label', pixel.getAttribute('aria-label'));
    return {pixel, ascii};
  });
  function showArt(useAscii) {
    for (const {pixel,ascii} of layers) {
      if (useAscii) pixel.replaceWith(ascii);
      else ascii.replaceWith(pixel);
    }
    document.querySelector('#vista').classList.toggle('ascii', useAscii);
    toggle.textContent = useAscii ? 'Art: ASCII' : 'Art: Pixel';
    toggle.setAttribute('aria-pressed',String(useAscii));
  }
  toggle.onclick = () => showArt(toggle.getAttribute('aria-pressed') !== 'true');
  showArt(true);
})();
