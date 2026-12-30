const el = id => document.getElementById(id);
const root = el('game');
let frame = {};
const arrow = {ArrowUp:'n', ArrowDown:'s', ArrowLeft:'w', ArrowRight:'e'};
const compass = {n:'↑', s:'↓', w:'←', e:'→'};
const symbols = {'P':'hero', '@':'enemy', '?':'chest', '#':'wall'};

function board(text) {
  const map = el('board');
  if (!text) return;
  const rows = text.split('\n');
  map.style.setProperty('--size', Math.max(10, rows.length, rows[0].length));
  map.replaceChildren();
  for (const row of rows) {
    const line = document.createElement('div');
    for (const c of row) {
      const tile = document.createElement('span');
      tile.className = symbols[c] || '';
      tile.textContent = c;
      line.append(tile);
    }
    map.append(line);
  }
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
    button.append(kbd, next.board ? compass[key] : label);
    button.onclick = () => press(key);
    group.append(button);
  }
  if (focus && !next.board) group.firstChild.focus({preventScroll:true});
}

function display(next) {
  root.dataset.scene = next.scene;
  root.dataset.night = String(next.time?.startsWith('Night') || false);
  for (const name of ['heading','message','detail','skill','stamina','luck','gear','art'])
    el(name).textContent = next[name] || '';
  el('clock').textContent = next.time || '';
  el('count').textContent = next.time ? next.mode + ' · ' + next.remaining +
      (next.remaining === '1' ? ' goblin left' : ' goblins left') : '';
  el('hint').textContent = next.board ? 'Arrow keys or N S E W to move' :
      next.scene === 'title' ? 'Enter to start on Normal' : '';
  board(next.board);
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

document.addEventListener('keydown', event => {
  if (event.altKey || event.metaKey || event.ctrlKey) return;
  let key = event.key.toLowerCase();
  if (event.key in arrow && frame.board) key = arrow[event.key];
  if (key === 'escape') key = '\x1b';
  if (key === 'enter' || key === ' ') {
    if (!event.repeat && event.target instanceof HTMLButtonElement &&
        event.target.matches(':focus-visible')) return;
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
