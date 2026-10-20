#!/usr/bin/env python3
"""Render build/symbol_map.json as a self-contained, searchable HTML code map.

    tools/symbol_map.py iso/SLUS_205.65      # first
    tools/code_map_page.py out.html
"""

from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

SUB_ORDER_HINT = {
    "Game code (Champions of Norrath)": ("Game", 0),
    "Snowblind engine (VI* classes)": ("Engine", 1),
    "SCE SDK (Sony runtime libraries)": ("Sony SDK", 2),
    "Data": ("Data", 3),
    "libxml2": ("libxml2", 4),
    "Crypto (RSA BSAFE / OpenSSL)": ("Crypto", 5),
    "C/C++ runtime (newlib, libstdc++, RTTI, EH)": ("C/C++ runtime", 6),
    "Online services (RealmService / GenericAPI)": ("Online", 7),
    "Network stack (inet/ppp/sockets)": ("Network", 8),
    "zlib": ("zlib", 9),
    "Sound": ("Sound", 10),
    "Video playback (SCE libmpeg / PSS)": ("Video", 11),
    "Pawn scripting (AMX)": ("Pawn scripts", 12),
}


def build_data():
    d = json.loads((ROOT / "build" / "symbol_map.json").read_text())
    subs = sorted(d["stats"]["by_subsystem"].items(), key=lambda kv: -kv[1]["bytes"])
    sub_index = {k: i for i, (k, _) in enumerate(subs)}
    subsystems = [dict(name=k, short=SUB_ORDER_HINT.get(k, (k, 99))[0], color=SUB_ORDER_HINT.get(k, (k, 13))[1],
                       bytes=v["bytes"], functions=v["functions"], units=v["files"]) for k, v in subs]

    funcs = []      # [pretty, raw-or-0, addr, size, unit]
    addr_to_func = {}
    units = []      # [file, sub, start, size, kind, first_func, nfuncs]
    for ui, p in enumerate(d["files"]):
        first = len(funcs)
        for f in p["functions"]:
            addr_to_func[f["addr"]] = len(funcs)
            funcs.append([f["pretty"], 0 if f["pretty"] == f["name"] else f["name"], f["addr"], f["size"], ui])
        units.append([p["file"], sub_index[p["subsystem"]], p["start"], p["end"] - p["start"], p["kind"], first, len(funcs) - first])

    classes = {}
    for name, c in d["classes"].items():
        methods = [addr_to_func[m["addr"]] for m in c["methods"] if m["addr"] in addr_to_func]
        slots = []
        if c["vtable"]:
            for s in c["vtable"]["slots"]:
                fi = addr_to_func.get(s["addr"], -1)
                slots.append([fi, 1 if s.get("own") else 0] if fi >= 0 else [s["pretty"] or (hex(s["addr"]) if s["addr"] else "0"), 0])
        if not methods and not slots and not c["bases"] and not c["derived"]:
            continue
        classes[name] = [sub_index.get(c["subsystem"], 0), c["bases"], c["derived"], methods, slots, len(c["statics"])]
    return dict(subsystems=subsystems, units=units, funcs=funcs, classes=classes, stats=d["stats"])


HTML = r"""<title>Norrath Code Map</title>
<link rel="preconnect" href="https://fonts.googleapis.com">
<link rel="preconnect" href="https://fonts.gstatic.com" crossorigin>
<link rel="stylesheet" href="https://fonts.googleapis.com/css2?family=Bricolage+Grotesque:opsz,wght@12..96,500;12..96,700&family=IBM+Plex+Sans:wght@400;500;600&family=JetBrains+Mono:wght@400;500&display=swap">
<style>
/* Layout: a debugger-style workspace. Summary strip on top, tabbed panes below; class pane is list + detail. */
:root {
  --bg: #f3f5f7; --panel: #ffffff; --ink: #18212b; --muted: #5b6774; --line: #dbe1e7; --soft: #e9eef2;
  --accent: #1d5f7a; --accent-ink: #ffffff; --own: #1d7a4f;
  --c0:#2f6fb0; --c1:#7a4fb5; --c2:#5f6b7a; --c3:#a3abb5; --c4:#c98a14; --c5:#c0466a; --c6:#178a86; --c7:#3b9bd1; --c8:#2aa7b8; --c9:#7f8f2a; --c10:#d36b24; --c11:#b5449d; --c12:#3d9a4a;
  --display: "Bricolage Grotesque", "Avenir Next", system-ui, sans-serif;
  --body: "IBM Plex Sans", system-ui, -apple-system, "Segoe UI", sans-serif;
  --mono: "JetBrains Mono", ui-monospace, "SF Mono", Menlo, monospace;
}
@media (prefers-color-scheme: dark) { :root:not([data-theme="light"]) {
  --bg: #0f1418; --panel: #161d23; --ink: #e3e9ee; --muted: #94a2af; --line: #26323c; --soft: #1c252d;
  --accent: #5fb2d4; --accent-ink: #0b1216; --own: #5cc790;
  --c0:#5d9be0; --c1:#a585e0; --c2:#8d99a8; --c3:#5d6772; --c4:#e2a838; --c5:#e2748f; --c6:#3fbcb6; --c7:#6bbbe6; --c8:#55c6d4; --c9:#a9b94e; --c10:#ee8c4a; --c11:#d470bd; --c12:#6cc277;
  color-scheme: dark; } }
:root[data-theme="dark"] {
  --bg: #0f1418; --panel: #161d23; --ink: #e3e9ee; --muted: #94a2af; --line: #26323c; --soft: #1c252d;
  --accent: #5fb2d4; --accent-ink: #0b1216; --own: #5cc790;
  --c0:#5d9be0; --c1:#a585e0; --c2:#8d99a8; --c3:#5d6772; --c4:#e2a838; --c5:#e2748f; --c6:#3fbcb6; --c7:#6bbbe6; --c8:#55c6d4; --c9:#a9b94e; --c10:#ee8c4a; --c11:#d470bd; --c12:#6cc277;
  color-scheme: dark; }
* { box-sizing: border-box; }
body { background: var(--bg); color: var(--ink); font: 14px/1.5 var(--body); }
.wrap { max-width: 1240px; margin: 0 auto; padding-inline: 20px; padding-block: 24px 48px; display: grid; gap: 20px; }
@media (max-width: 600px) { .wrap { padding-inline: 16px; } }
h1 { font: 700 clamp(26px, 4vw, 36px)/1.1 var(--display); margin: 0; letter-spacing: -0.01em; text-wrap: balance; }
.sub { color: var(--muted); margin: 6px 0 0; max-width: 70ch; }
.mono { font-family: var(--mono); font-size: 12.5px; }
.num { font-variant-numeric: tabular-nums; }
header { display: grid; gap: 14px; }
.facts { display: flex; flex-wrap: wrap; gap: 8px 28px; }
.fact b { font: 600 20px/1.2 var(--display); display: block; }
.fact span { color: var(--muted); font-size: 12px; text-transform: uppercase; letter-spacing: .06em; }
.bar { display: flex; height: 22px; border-radius: 4px; overflow: hidden; background: var(--soft); }
.bar i { display: block; height: 100%; min-width: 2px; cursor: pointer; }
.bar i:hover { filter: brightness(1.12); }
.legend { display: grid; grid-template-columns: repeat(auto-fill, minmax(210px, 1fr)); gap: 4px 18px; }
.legend button { all: unset; display: flex; gap: 8px; align-items: baseline; cursor: pointer; padding: 2px 4px; border-radius: 4px; min-width: 0; }
.legend button:hover, .legend button[aria-pressed="true"] { background: var(--soft); }
.legend button:focus-visible { outline: 2px solid var(--accent); }
.legend .lab { flex: 1; min-width: 0; overflow: hidden; text-overflow: ellipsis; white-space: nowrap; }
.legend .kb { color: var(--muted); font-size: 12px; }
.dot { width: 10px; height: 10px; border-radius: 2px; flex: none; align-self: center; }
nav { display: flex; gap: 4px; border-bottom: 1px solid var(--line); flex-wrap: wrap; }
nav button { all: unset; cursor: pointer; padding: 8px 14px; font-weight: 500; color: var(--muted); border-bottom: 2px solid transparent; margin-bottom: -1px; }
nav button[aria-selected="true"] { color: var(--ink); border-color: var(--accent); }
nav button:focus-visible { outline: 2px solid var(--accent); }
.pane { display: grid; gap: 12px; min-width: 0; }
.tools { display: flex; gap: 8px; flex-wrap: wrap; align-items: center; }
input[type=search], select { font: inherit; color: var(--ink); background: var(--panel); border: 1px solid var(--line); border-radius: 6px; padding: 7px 10px; min-width: 0; }
input[type=search] { flex: 1 1 260px; }
input:focus-visible, select:focus-visible { outline: 2px solid var(--accent); outline-offset: 1px; }
.count { color: var(--muted); font-size: 12.5px; }
.split { display: grid; grid-template-columns: minmax(220px, 300px) 1fr; gap: 16px; align-items: start; min-width: 0; }
@media (max-width: 820px) { .split { grid-template-columns: 1fr; } }
.list { background: var(--panel); border: 1px solid var(--line); border-radius: 8px; max-height: 70vh; overflow: auto; }
.list button { all: unset; display: flex; gap: 8px; align-items: center; width: 100%; box-sizing: border-box; padding: 6px 12px; cursor: pointer; border-bottom: 1px solid var(--soft); }
.list button:hover { background: var(--soft); }
.list button[aria-current="true"] { background: var(--accent); color: var(--accent-ink); }
.list button:focus-visible { outline: 2px solid var(--accent); outline-offset: -2px; }
.list .n { flex: 1; min-width: 0; overflow: hidden; text-overflow: ellipsis; white-space: nowrap; font-family: var(--mono); font-size: 12.5px; }
.list .m { font-size: 12px; opacity: .75; }
.detail { background: var(--panel); border: 1px solid var(--line); border-radius: 8px; padding: 18px 20px; min-width: 0; display: grid; gap: 16px; }
.detail h2 { font: 700 22px/1.2 var(--display); margin: 0; word-break: break-word; }
.chip { display: inline-flex; gap: 6px; align-items: center; font-size: 12px; padding: 2px 8px; border-radius: 999px; background: var(--soft); color: var(--ink); }
.trail { display: flex; flex-wrap: wrap; gap: 4px 6px; align-items: center; }
.trail .sep { color: var(--muted); }
a.cls { color: var(--accent); text-decoration: none; font-family: var(--mono); font-size: 12.5px; cursor: pointer; }
a.cls:hover { text-decoration: underline; }
h3 { font: 600 12px/1.2 var(--body); text-transform: uppercase; letter-spacing: .07em; color: var(--muted); margin: 0 0 6px; }
.tbl { overflow-x: auto; }
table { border-collapse: collapse; width: 100%; }
th, td { text-align: left; padding: 5px 10px 5px 0; border-bottom: 1px solid var(--soft); vertical-align: top; }
th { font-size: 11.5px; color: var(--muted); font-weight: 600; text-transform: uppercase; letter-spacing: .05em; }
td.sig { font-family: var(--mono); font-size: 12.5px; word-break: break-word; }
td.raw { color: var(--muted); }
.own { color: var(--own); font-weight: 600; }
.inh { color: var(--muted); }
.empty { color: var(--muted); padding: 24px; text-align: center; }
.derived { display: flex; flex-wrap: wrap; gap: 4px 12px; }
details.unit { background: var(--panel); border: 1px solid var(--line); border-radius: 6px; }
details.unit + details.unit { margin-top: 6px; }
details.unit summary { cursor: pointer; padding: 8px 12px; display: grid; grid-template-columns: 12px minmax(0, 1fr) auto auto; gap: 10px; align-items: center; }
details.unit summary .n { font-family: var(--mono); font-size: 12.5px; overflow: hidden; text-overflow: ellipsis; white-space: nowrap; }
details.unit .body { padding: 0 12px 10px; }
.tree ul { list-style: none; margin: 0; padding-left: 18px; border-left: 1px solid var(--line); }
.tree > ul { padding-left: 0; border: 0; }
.tree li { padding: 2px 0; }
.tree summary { cursor: pointer; }
.hint { color: var(--muted); font-size: 12.5px; }
.more { color: var(--muted); font-size: 12.5px; padding: 8px 0; }
@media (prefers-reduced-motion: reduce) { * { transition: none !important; } }
</style>

<div class="wrap">
  <header>
    <div>
      <h1>Norrath Code Map</h1>
      <p class="sub">Every named function in <span class="mono">SLUS_205.65</span>, the retail <i>Champions of Norrath</i> executable, grouped by original object file and subsystem. Class hierarchy comes from the game's own RTTI; vtable slots come from its virtual tables.</p>
    </div>
    <div class="facts" id="facts"></div>
    <div class="bar" id="bar" role="img" aria-label="Code and data size by subsystem"></div>
    <div class="legend" id="legend"></div>
  </header>

  <nav role="tablist">
    <button role="tab" id="tab-classes" aria-selected="true" data-pane="classes">Classes</button>
    <button role="tab" id="tab-tree" aria-selected="false" data-pane="tree">Hierarchy</button>
    <button role="tab" id="tab-units" aria-selected="false" data-pane="units">Units</button>
    <button role="tab" id="tab-funcs" aria-selected="false" data-pane="funcs">Functions</button>
  </nav>

  <section class="pane" id="pane-classes">
    <div class="tools">
      <input type="search" id="cls-q" placeholder="Filter classes, e.g. Goblin, VIScene, Skill" aria-label="Filter classes">
      <span class="count" id="cls-count"></span>
    </div>
    <div class="split">
      <div class="list" id="cls-list" role="listbox" aria-label="Classes"></div>
      <article class="detail" id="cls-detail"></article>
    </div>
  </section>

  <section class="pane" id="pane-tree" hidden>
    <p class="hint">Inheritance recovered from <span class="mono">__tf&lt;Class&gt;()</span>: each type-info function calls its base classes' before registering itself. Click a class to open it.</p>
    <div class="tree" id="tree"></div>
  </section>

  <section class="pane" id="pane-units" hidden>
    <div class="tools">
      <input type="search" id="unit-q" placeholder="Filter units by name or function" aria-label="Filter units">
      <span class="count" id="unit-count"></span>
    </div>
    <div id="units"></div>
  </section>

  <section class="pane" id="pane-funcs" hidden>
    <div class="tools">
      <input type="search" id="fn-q" placeholder="Search 14,370 functions by name or hex address" aria-label="Search functions">
      <span class="count" id="fn-count"></span>
    </div>
    <div class="tbl"><table><thead><tr><th>Address</th><th>Size</th><th>Function</th><th>Unit</th></tr></thead><tbody id="fn-rows"></tbody></table></div>
    <div class="more" id="fn-more"></div>
  </section>
</div>

<script id="data" type="application/json">__DATA__</script>
<script>
(() => {
const D = JSON.parse(document.getElementById('data').textContent);
const S = D.subsystems, U = D.units, F = D.funcs, C = D.classes;
const $ = id => document.getElementById(id);
const hex = n => n.toString(16).toUpperCase().padStart(8, '0');
const esc = s => String(s).replace(/[&<>"]/g, c => ({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;'}[c]));
const col = i => `var(--c${S[i].color})`;
const kb = b => b >= 1048576 ? (b / 1048576).toFixed(2) + ' MB' : Math.round(b / 1024).toLocaleString() + ' KB';
let subFilter = null;

// summary
const total = S.reduce((a, s) => a + s.bytes, 0);
const gameClasses = Object.values(C).filter(c => S[c[0]].short === 'Game').length;
$('facts').innerHTML = [
  [D.stats.functions.toLocaleString(), 'named functions'],
  [D.stats.files.toLocaleString(), 'object files'],
  [Object.keys(C).length.toLocaleString(), 'C++ classes'],
  [D.stats.with_vtable.toLocaleString(), 'with vtables'],
  [kb(total), 'code + inline data'],
].map(([b, s]) => `<div class="fact"><b class="num">${b}</b><span>${s}</span></div>`).join('');
$('bar').innerHTML = S.map((s, i) => `<i style="width:${(100 * s.bytes / total).toFixed(3)}%;background:${col(i)}" title="${esc(s.name)}: ${kb(s.bytes)}" data-i="${i}"></i>`).join('');
function drawLegend() {
  $('legend').innerHTML = S.map((s, i) => `<button data-i="${i}" aria-pressed="${subFilter === i}" title="${esc(s.name)}"><span class="dot" style="background:${col(i)}"></span><span class="lab">${esc(s.name)}</span><span class="kb num">${kb(s.bytes)}</span></button>`).join('');
}
drawLegend();
const toggleSub = i => { subFilter = subFilter === i ? null : i; drawLegend(); renderClasses(); renderUnits(); };
$('legend').addEventListener('click', e => { const b = e.target.closest('button'); if (b) toggleSub(+b.dataset.i); });
$('bar').addEventListener('click', e => { const b = e.target.closest('i'); if (b) toggleSub(+b.dataset.i); });

// tabs
function showTab(name) {
  document.querySelectorAll('nav button').forEach(b => b.setAttribute('aria-selected', b.dataset.pane === name));
  ['classes', 'tree', 'units', 'funcs'].forEach(p => $('pane-' + p).hidden = p !== name);
  try { localStorage.setItem('ncm-tab', name); } catch (e) {}
}
document.querySelector('nav').addEventListener('click', e => { const b = e.target.closest('button'); if (b) showTab(b.dataset.pane); });

// classes
const names = Object.keys(C).sort((a, b) => C[b][3].length - C[a][3].length || a.localeCompare(b));
let current = null;
function renderClasses() {
  const q = $('cls-q').value.trim().toLowerCase();
  const list = names.filter(n => (subFilter === null || C[n][0] === subFilter) && (!q || n.toLowerCase().includes(q)));
  $('cls-count').textContent = `${list.length.toLocaleString()} classes` + (subFilter !== null ? ` in ${S[subFilter].short}` : '');
  const shown = list.slice(0, 600);
  $('cls-list').innerHTML = shown.map(n => `<button role="option" data-n="${esc(n)}" aria-current="${n === current}"><span class="dot" style="background:${col(C[n][0])}"></span><span class="n">${esc(n)}</span><span class="m num">${C[n][3].length}</span></button>`).join('')
    + (list.length > shown.length ? `<div class="more" style="padding:8px 12px">${(list.length - shown.length).toLocaleString()} more; refine the filter</div>` : '')
    || '<div class="empty">No classes match.</div>';
}
function chain(n) { const out = []; let c = n, guard = 0; while (C[c] && C[c][1].length && guard++ < 20) { c = C[c][1][0]; out.unshift(c); } return out; }
const clsLink = n => C[n] ? `<a class="cls" data-n="${esc(n)}">${esc(n)}</a>` : `<span class="mono">${esc(n)}</span>`;
function fnRow(fi) {
  const f = F[fi];
  return `<tr><td class="mono num">${hex(f[2])}</td><td class="num">${f[3]}</td><td class="sig">${esc(f[0])}${f[1] ? `<div class="raw">${esc(f[1])}</div>` : ''}</td></tr>`;
}
function openClass(n) {
  if (!C[n]) return;
  current = n;
  const [si, bases, derived, methods, slots, statics] = C[n];
  const up = chain(n);
  const units = [...new Set(methods.map(fi => U[F[fi][4]][0]))];
  $('cls-detail').innerHTML = `
    <div style="display:grid;gap:8px">
      <h2 class="mono">${esc(n)}</h2>
      <div class="trail"><span class="chip"><span class="dot" style="background:${col(si)}"></span>${esc(S[si].name)}</span>
        <span class="chip num">${methods.length} methods</span>${slots.length ? `<span class="chip num">${slots.length} virtual slots</span>` : ''}${statics ? `<span class="chip num">${statics} static members</span>` : ''}</div>
    </div>
    <div><h3>Inherits from</h3><div class="trail">${up.length ? up.map(clsLink).join('<span class="sep">›</span>') + '<span class="sep">›</span>' : ''}<b class="mono">${esc(n)}</b>${bases.length > 1 ? `<span class="hint">&nbsp;(also ${bases.slice(1).map(clsLink).join(', ')})</span>` : ''}</div></div>
    ${derived.length ? `<div><h3>Derived classes (${derived.length})</h3><div class="derived">${derived.map(clsLink).join('')}</div></div>` : ''}
    ${units.length ? `<div><h3>Object files</h3><div class="derived">${units.map(u => `<span class="mono">${esc(u)}</span>`).join('')}</div></div>` : ''}
    ${slots.length ? `<div><h3>Virtual table</h3><div class="tbl"><table><thead><tr><th>Slot</th><th>Function</th><th></th></tr></thead><tbody>${slots.map((s, i) => `<tr><td class="num">${i}</td><td class="sig">${typeof s[0] === 'number' ? esc(F[s[0]][0]) : esc(s[0])}</td><td class="${s[1] ? 'own' : 'inh'}">${s[1] ? 'own' : 'inherited'}</td></tr>`).join('')}</tbody></table></div></div>` : ''}
    <div><h3>Methods</h3>${methods.length ? `<div class="tbl"><table><thead><tr><th>Address</th><th>Bytes</th><th>Signature</th></tr></thead><tbody>${methods.map(fnRow).join('')}</tbody></table></div>` : '<p class="hint">No methods of its own (data-only or fully inline).</p>'}</div>`;
  renderClasses();
  try { localStorage.setItem('ncm-class', n); } catch (e) {}
}
$('cls-q').addEventListener('input', renderClasses);
$('cls-list').addEventListener('click', e => { const b = e.target.closest('button'); if (b) openClass(b.dataset.n); });
document.addEventListener('click', e => { const a = e.target.closest('a.cls'); if (a) { e.preventDefault(); showTab('classes'); openClass(a.dataset.n); $('cls-detail').scrollIntoView({block: 'nearest'}); } });

// hierarchy
function treeHTML(n, depth, seen) {
  if (seen.has(n) || depth > 10) return '';
  seen.add(n);
  const kids = (C[n] ? C[n][2] : []).slice().sort();
  const label = `${clsLink(n)} <span class="hint num">${C[n] ? C[n][3].length : 0}</span>`;
  if (!kids.length) return `<li>${label}</li>`;
  return `<li><details ${depth < 1 ? 'open' : ''}><summary>${label} <span class="hint">· ${kids.length} derived</span></summary><ul>${kids.map(k => treeHTML(k, depth + 1, seen)).join('')}</ul></details></li>`;
}
const roots = names.filter(n => !C[n][1].length && C[n][2].length).sort((a, b) => C[b][2].length - C[a][2].length);
const seen = new Set();
$('tree').innerHTML = S.map((s, si) => {
  const r = roots.filter(n => C[n][0] === si);
  if (!r.length) return '';
  return `<h3 style="margin-top:14px"><span class="dot" style="display:inline-block;background:${col(si)}"></span> ${esc(s.name)}</h3><ul>${r.map(n => treeHTML(n, 0, seen)).join('')}</ul>`;
}).join('');

// units
function renderUnits() {
  const q = $('unit-q').value.trim().toLowerCase();
  const list = [];
  U.forEach((u, i) => {
    if (subFilter !== null && u[1] !== subFilter) return;
    if (q && !u[0].toLowerCase().includes(q)) {
      let hit = false;
      for (let k = u[5]; k < u[5] + u[6] && !hit; k++) hit = F[k][0].toLowerCase().includes(q);
      if (!hit) return;
    }
    list.push(i);
  });
  $('unit-count').textContent = `${list.length.toLocaleString()} units`;
  const shown = list.slice(0, 250);
  $('units').innerHTML = shown.map(i => { const u = U[i]; return `<details class="unit" data-i="${i}"><summary><span class="dot" style="background:${col(u[1])}"></span><span class="n" title="${esc(u[0])}">${esc(u[0])}</span><span class="mono num">${hex(u[2])}</span><span class="num hint">${u[6]} fn · ${kb(u[3])}</span></summary><div class="body"></div></details>`; }).join('')
    + (list.length > shown.length ? `<div class="more">${(list.length - shown.length).toLocaleString()} more; refine the filter</div>` : '');
}
$('units').addEventListener('toggle', e => {
  const d = e.target; if (!d.open || d.dataset.done) return;
  const u = U[+d.dataset.i]; d.dataset.done = 1;
  d.querySelector('.body').innerHTML = u[6] ? `<div class="tbl"><table><tbody>${Array.from({length: u[6]}, (_, k) => fnRow(u[5] + k)).join('')}</tbody></table></div>` : `<p class="hint">${u[4] === 'data' ? 'Data (vtables, constants, tables) stored inside the .srs code region.' : u[4] === 'blob' ? 'Encrypted DNAS code or VU microcode, kept as raw bytes.' : 'No named functions.'}</p>`;
}, true);
$('unit-q').addEventListener('input', renderUnits);

// functions
function renderFuncs() {
  const q = $('fn-q').value.trim().toLowerCase();
  const addr = /^(0x)?[0-9a-f]{5,8}$/.test(q) ? parseInt(q, 16) : null;
  const out = [];
  let n = 0;
  for (let i = 0; i < F.length; i++) {
    const f = F[i];
    const ok = !q || (addr !== null ? (addr >= f[2] && addr < f[2] + Math.max(f[3], 4)) : (f[0].toLowerCase().includes(q) || (f[1] && f[1].toLowerCase().includes(q))));
    if (!ok) continue;
    if (n++ < 300) out.push(`<tr><td class="mono num">${hex(f[2])}</td><td class="num">${f[3]}</td><td class="sig">${esc(f[0])}${f[1] ? `<div class="raw">${esc(f[1])}</div>` : ''}</td><td class="mono">${esc(U[f[4]][0])}</td></tr>`);
  }
  $('fn-rows').innerHTML = out.join('');
  $('fn-count').textContent = `${n.toLocaleString()} matches`;
  $('fn-more').textContent = n > 300 ? `Showing the first 300 of ${n.toLocaleString()}.` : '';
}
let fnTimer; $('fn-q').addEventListener('input', () => { clearTimeout(fnTimer); fnTimer = setTimeout(renderFuncs, 120); });

// initial state
renderClasses(); renderUnits(); $('fn-q').value = 'msg_run'; renderFuncs();
let startClass = 'Creature', startTab = 'classes';
try { startClass = localStorage.getItem('ncm-class') || startClass; startTab = localStorage.getItem('ncm-tab') || startTab; } catch (e) {}
const h = location.hash.slice(1); if (['classes', 'tree', 'units', 'funcs'].includes(h)) startTab = h;
openClass(C[startClass] ? startClass : 'Creature'); showTab(startTab);
})();
</script>
"""


def main():
    out = Path(sys.argv[1] if len(sys.argv) > 1 else ROOT / "build" / "code-map.html")
    data = json.dumps(build_data(), separators=(",", ":")).replace("</", "<\\/")
    out.write_text(HTML.replace("__DATA__", data))
    print(f"wrote {out} ({out.stat().st_size / 1e6:.1f} MB)")


if __name__ == "__main__":
    main()
