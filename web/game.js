const el = id => document.getElementById(id);
const root = el('game');
let frame = {};
const arrow = {ArrowUp:'n', ArrowDown:'s', ArrowLeft:'w', ArrowRight:'e'};
const symbols = {'P':'hero', '@':'enemy', '?':'chest', '#':'wall'};

// Each side clips a run of characters to the responsive map frame.
for (const edge of document.querySelectorAll('.edge')) {
  const horizontal = edge.matches('.top, .bottom');
  const marks = document.createElement('i');
  marks.textContent = horizontal ? '-'.repeat(80) : '|\n'.repeat(48);
  edge.append(marks);
}

// One low-resolution light layer behind the letters. The terrain is already
// clipped by the game, so the glow can never reveal another square.
function lamplight(rows) {
  const scale = 6;
  const light = document.createElement('canvas');
  light.width = rows[0].length * scale;
  light.height = rows.length * scale;
  light.setAttribute('aria-hidden', 'true');
  const y = rows.findIndex(row => row.includes('P'));
  const x = rows[y].indexOf('P');
  const ctx = light.getContext('2d');
  const rings = ['#ffc15a99','#f7a43c83','#f7943264','#ec86274d','#db762236',
                 '#c3652026','#ad501b17','#9e47110b'];
  for (let j = 0; j < light.height; ++j) {
    for (let i = 0; i < light.width; ++i) {
      const dx = (i + .5) / scale - (x + .5);
      const dy = (j + .5) / scale - (y + .5);
      const band = Math.floor(Math.hypot(dx, dy) * 2);
      if (band >= rings.length) continue;
      ctx.fillStyle = rings[band];
      ctx.fillRect(i, j, 1, 1);
    }
  }
  return light;
}

function board(text, gridSize, night) {
  const map = el('board');
  const tiles = el('tiles');
  tiles.replaceChildren();
  if (!text) return;
  const rows = text.split('\n');
  // Keep the scale fixed even as the visible area clips against a wall or night falls.
  map.style.setProperty('--size', gridSize);
  const terrain = document.createElement('div');
  terrain.className = 'terrain';
  if (night) terrain.append(lamplight(rows));
  for (const row of rows) {
    const line = document.createElement('div');
    line.className = 'row';
    for (const c of row) {
      const tile = document.createElement('span');
      tile.className = symbols[c] || '';
      tile.textContent = c;
      line.append(tile);
    }
    terrain.append(line);
  }
  tiles.append(terrain);
}

function press(key) {
  if (!frame.scene) return;
  if (frame.scene === 'quit') Module._beginGame(crypto.getRandomValues(new Uint32Array(1))[0]);
  else Module._press(key.charCodeAt(0));
}

function actions(next) {
  if (next.actions === frame.actions && next.scene === frame.scene) return;
  const group = el('actions');
  const focus = group.contains(document.activeElement) && document.activeElement.matches(':focus-visible');
  group.replaceChildren();
  for (const action of (next.actions || 'r:Return to title').split('|')) {
    const key = action[0], label = action.slice(2);
    const button = document.createElement('button');
    button.dataset.key = key;
    button.setAttribute('aria-label', label);
    const kbd = document.createElement('kbd');
    kbd.textContent = key === ' ' ? 'Enter' : key.toUpperCase();
    button.append(kbd);
    if (!next.board) button.append(label);
    button.onclick = () => press(key);
    group.append(button);
  }
  if (focus && !next.board) group.firstChild.focus({preventScroll:true});
}

function portrait(next) {
  const art = el('art');
  if (next.scene === 'chest') {
    if (frame.scene === 'chest' && next.art === frame.art) return;
    art.dataset.closed = next.closedChest;
    const reveal = document.createElement('span');
    reveal.textContent = next.art;
    art.replaceChildren(reveal);
    return;
  }
  delete art.dataset.closed;
  if (next.scene !== 'battle' || next.period !== 'night') {
    art.textContent = next.art || '';
    return;
  }
  // Keep the plain ASCII drawing intact, including its spacing and line breaks.
  const parts = next.art.split('*');
  art.textContent = parts.shift();
  for (const part of parts) {
    const eye = document.createElement('span');
    eye.className = 'eye';
    eye.textContent = '*';
    art.append(eye, part);
  }
}

function display(next) {
  root.dataset.scene = next.scene;
  root.dataset.period = next.period || '';
  portrait(next);
  for (const name of ['heading','rolls','message','risk','detail','skill','stamina','luck','gear'])
    el(name).textContent = next[name] || '';
  if (next.scene === 'chest') {
    const detail = el('detail');
    detail.replaceChildren();
    for (const part of next.detail.split(/(\([+-]\d+\))/)) {
      if (!part.startsWith('(')) detail.append(part);
      else {
        const change = document.createElement('b');
        change.className = part[1] === '+' ? 'gain' : 'loss';
        change.textContent = part;
        detail.append(change);
      }
    }
  }
  el('time').textContent = next.time || '';
  el('hour').textContent = next.hour ? 'Hour ' + next.hour : '';
  el('change').textContent = next.change || '';
  el('count').textContent = next.time ? next.mode + '  /  ' + next.remaining +
      (next.remaining === '1' ? ' goblin left' : ' goblins left') : '';
  el('hint').textContent = next.board ? 'Arrow keys or N S E W to move' :
      next.scene === 'title' ? 'Enter to start on Normal' : '';
  board(next.board, next.gridSize, next.period === 'night');
  actions(next);
  frame = next;
}

var Module = {
  display,
  onRuntimeInitialized() {
    this._beginGame(crypto.getRandomValues(new Uint32Array(1))[0]);
  },
  onAbort() { el('message').textContent = 'Could not load Decay. Reload with WebAssembly enabled.'; }
};

// A pointer click must not redirect the next roll to the last button clicked.
// Keyboard activation has zero detail and keeps its Tab focus.
document.addEventListener('click', event => {
  if (event.detail > 0) event.target.closest('button')?.blur();
}, true);

document.addEventListener('keydown', event => {
  if (event.altKey || event.metaKey || event.ctrlKey) return;
  let key = event.key.toLowerCase();
  if (event.key in arrow && frame.board) key = arrow[event.key];
  if (key === 'escape') key = '\x1b';
  if (key === 'enter' || key === ' ') {
    if (!event.repeat && event.target instanceof HTMLButtonElement &&
        event.target.offsetHeight && event.target.matches(':focus-visible')) return;
    key = ' ';
  }
  if (key.length !== 1) return;
  event.preventDefault();
  if (!event.repeat) press(key);
});
el('guide').onclick = () => press('?');
el('restart').onclick = () => press('r');
el('quit').onclick = () => press('q');
el('full').hidden = !document.fullscreenEnabled;
el('full').onclick = async () => {
  try {
    if (document.fullscreenElement) await document.exitFullscreen();
    else await document.documentElement.requestFullscreen();
  } catch {
    el('hint').textContent = 'Fullscreen unavailable in this window.';
  }
};
