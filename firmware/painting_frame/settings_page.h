// Generated from web/settings.html by `python -m painter firmware-data`.
#pragma once

static const char SETTINGS_PAGE[] = R"WP(<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Weather Painting</title>
<style>
:root { --bg:#f4f1ea; --card:#fff; --ink:#1f1f1f; --muted:#6a655c; --line:#e0dacd; --accent:#34589c; --ok:#2f6b45; --bad:#a5241e; }
* { box-sizing:border-box; }
body { margin:0; background:var(--bg); color:var(--ink); font:16px/1.5 -apple-system, system-ui, "Segoe UI", sans-serif; }
main { max-width:720px; margin:0 auto; padding:24px 16px 64px; }
header h1 { font-size:26px; margin:0 0 4px; }
header p { margin:0; color:var(--muted); }
section { background:var(--card); border:1px solid var(--line); border-radius:12px; padding:18px; margin-top:16px; }
h2 { font-size:18px; margin:0 0 10px; }
label { display:block; font-weight:600; margin:12px 0 4px; }
input[type=text], input[type=password], input[type=url], select { width:100%; font:inherit; padding:9px 10px; border:1px solid var(--line); border-radius:8px; background:#fff; }
button { font:inherit; padding:9px 16px; border-radius:8px; border:1px solid var(--accent); background:var(--accent); color:#fff; cursor:pointer; margin-top:12px; }
button.quiet { background:#fff; color:var(--accent); }
button:disabled { opacity:.5; cursor:default; }
.row { display:flex; gap:8px; align-items:center; flex-wrap:wrap; }
.note { color:var(--muted); font-size:14px; margin:6px 0 0; }
.msg { font-size:14px; margin:8px 0 0; min-height:1em; }
.msg.ok { color:var(--ok); } .msg.bad { color:var(--bad); }
.choice { display:flex; gap:10px; align-items:flex-start; padding:10px; border:1px solid var(--line); border-radius:8px; margin-top:8px; cursor:pointer; }
.choice input { margin-top:5px; }
.choice b { display:block; }
#drop { margin-top:12px; border:2px dashed var(--line); border-radius:10px; padding:22px; text-align:center; color:var(--muted); }
#drop.over { border-color:var(--accent); color:var(--accent); }
table { width:100%; border-collapse:collapse; margin-top:12px; font-size:14px; }
td { padding:5px 4px; border-top:1px solid var(--line); vertical-align:top; }
td.state { white-space:nowrap; text-align:right; }
.have { color:var(--ok); } .need { color:var(--bad); } .optional { color:var(--muted); }
.gallery { display:grid; grid-template-columns:repeat(auto-fill, minmax(190px, 1fr)); gap:10px; margin-top:10px; }
.pick { margin:0; font-weight:400; border:1px solid var(--line); border-radius:8px; padding:8px; cursor:pointer; }
.pick:has(input:checked) { border-color:var(--accent); box-shadow:0 0 0 1px var(--accent); }
.pick img { display:block; width:100%; aspect-ratio:4/3; object-fit:cover; border-radius:4px; background:var(--line); margin-bottom:6px; }
.pick span { display:block; font-size:14px; color:var(--muted); }
code { background:#f0ece3; padding:1px 4px; border-radius:4px; }
footer { color:var(--muted); font-size:13px; margin-top:24px; text-align:center; }
</style>
</head>
<body>
<main>
  <header>
    <h1>Weather Painting</h1>
    <p id="status">Loading…</p>
  </header>

  <section id="wifi">
    <h2>Wi-Fi</h2>
    <label for="ssid">Network</label>
    <div class="row"><select id="ssid" style="flex:1"><option value="">Looking for networks…</option></select>
      <button class="quiet" id="rescan" type="button" style="margin-top:0">Look again</button></div>
    <label for="password">Password</label>
    <input id="password" type="password" autocomplete="off" placeholder="Leave empty to keep the saved one">
    <button id="saveWifi" type="button">Save Wi-Fi</button>
    <p class="msg" id="wifiMsg"></p>
  </section>

  <section>
    <h2>Where the weather comes from</h2>
    <label for="location">City</label>
    <input id="location" type="text" placeholder="Cincinnati,OH,US">
    <p class="note">City, then state or region, then country, separated by commas.</p>
    <button id="saveLocation" type="button">Save city</button>
    <p class="msg" id="locationMsg"></p>
    <p class="note" id="report"></p>
    <p class="note">Weather from <a href="https://open-meteo.com/">Open-Meteo</a>, airport reports from the
      <a href="https://aviationweather.gov/">Aviation Weather Center</a>, and radar from
      <a href="https://www.rainviewer.com/">RainViewer</a>.</p>
  </section>

  <section>
    <h2>Painting</h2>
    <label class="choice"><input type="radio" name="source" value="default">
      <span><b>Julia Hendrickson's painting</b>A tree through the seasons. Updates by itself when new layers are published.</span></label>
    <label class="choice"><input type="radio" name="source" value="gallery">
      <span><b>From the gallery</b>Paintings by people who make these frames, chosen by the project.</span></label>
    <div id="galleryBox" hidden>
      <p class="msg" id="galleryMsg"></p>
      <div class="gallery" id="galleryList"></div>
      <p class="note">Painted your own? <a href="https://github.com/Canterrain/weather-painting/issues/new?template=painting.yml">Submit it to the gallery</a>.</p>
    </div>
    <label class="choice"><input type="radio" name="source" value="mine">
      <span><b>My own painting</b>Layers you paint and upload here. Stays on the frame's memory card.</span></label>
    <label class="choice"><input type="radio" name="source" value="site">
      <span><b>Another site</b>A painting published with the project's tools, by its web address.</span></label>
    <div id="siteBox" hidden><label for="siteUrl">Site address</label><input id="siteUrl" type="url" placeholder="https://…/my_painting/"></div>
    <button id="savePainting" type="button">Use this painting</button>
    <p class="msg" id="paintingMsg"></p>

    <div id="mineBox" hidden>
      <h2 style="margin-top:20px">Upload your layers</h2>
      <p class="note">PNG files, <span id="canvasSize">1600×1200</span>, with transparency, named as in the painting guide
        (for example <code>sky_clear.png</code>, <code>ground_summer.png</code>, <code>tree_summer.png</code>).
        Only <b>sky_clear</b> and <b>ground_summer</b> are needed to start; every other layer is optional.
        The frame works out the moon's phases from <code>moon.png</code> by itself.</p>
      <div id="drop">Drop PNG files here, or <button class="quiet" id="pick" type="button" style="margin:0">choose files</button>
        <input id="files" type="file" accept="image/png" multiple hidden></div>
      <p class="msg" id="uploadMsg"></p>
      <table id="layerTable"></table>
      <button class="quiet" id="clearMine" type="button">Remove all uploaded layers</button>
    </div>
  </section>

  <section>
    <h2>See every kind of weather</h2>
    <p class="note">Shows each season and weather in turn on the frame, about 45 seconds each. On the frame,
      the middle button skips to the next season and the top button goes back to the real weather.</p>
    <button id="demo" type="button">Start the demo</button>
  </section>

  <section>
    <h2>Software</h2>
    <p id="fwVersion" class="note"></p>
    <p id="battery" class="note"></p>
    <label class="choice" style="cursor:default"><input type="checkbox" id="autoUpdate">
      <span><b>Install updates automatically</b>The frame checks once a day.</span></label>
    <div class="row"><button id="checkUpdate" type="button">Check for an update</button>
      <button class="quiet" id="installUpdate" type="button" hidden>Install it now</button></div>
    <p class="msg" id="updateMsg"></p>
    <details style="margin-top:10px"><summary class="note">Install from a file</summary>
      <p class="note">For a <code>firmware.bin</code> you downloaded.</p>
      <input id="fwFile" type="file" accept=".bin"><button class="quiet" id="fwUpload" type="button">Install file</button>
    </details>
  </section>

  <section>
    <h2>Done?</h2>
    <p class="note">The frame closes this page and draws the painting. Press its bottom button to come back here later.</p>
    <button id="done" type="button">Close settings</button>
    <p class="msg" id="doneMsg"></p>
  </section>

  <footer>Weather Painting by Josh Hendrickson · Painting © Julia Hendrickson</footer>
</main>

<script>
"use strict";
const $ = id => document.getElementById(id);
let state = null;

function say(id, text, good) {
  const el = $(id);
  el.textContent = text || "";
  el.className = "msg" + (text ? (good === false ? " bad" : " ok") : "");
}

// a Blob goes as the raw request body, with its file name in X-Name
async function api(path, data, name) {
  const opts = data instanceof Blob ? { method: "POST", body: data,
                                        headers: { "Content-Type": "application/octet-stream", "X-Name": name || "" } }
             : data ? { method: "POST", body: new URLSearchParams(data) } : {};
  const r = await fetch(path, opts);
  let j = {};
  try { j = await r.json(); } catch (e) {}
  if (!r.ok || j.ok === false) throw new Error(j.error || ("The frame said " + r.status));
  return j;
}

async function refresh() {
  state = await api("/api/state");
  $("status").textContent = state.setupMode
    ? (state.online ? "Connected to " + state.ssid + ". Finish below, then close settings." : "Setting up. Start with your Wi-Fi.")
    : "On " + state.ssid + (state.ip ? " at " + state.ip : "") + " · Weather for " + (state.location || "(no city yet)");
  $("location").value = $("location").value || state.location;
  $("report").textContent = state.report
    ? "Rain, snow, thunder, and fog are checked against weather radar and nearby airports' reports. Last check: " + state.report + "."
    : state.reportChecked
    ? "No radar or airport reports nearby, so the forecast alone decides whether it's raining or snowing right now."
    : "Not checked yet. At its next update, the frame checks weather radar and nearby airports' reports for rain, snow, thunder, and fog.";
  $("autoUpdate").checked = state.autoUpdate;
  $("fwVersion").textContent = "This frame has version " + state.version + ".";
  $("battery").textContent = state.batteryLow
    ? "Battery low, please charge soon. The painting shows a label until it's charged."
    : "Battery about " + state.batteryPercent + "% when this page opened. It reads full while the frame is plugged in.";
  $("canvasSize").textContent = state.canvas[0] + "×" + state.canvas[1];
  const src = state.source === 1 ? "mine" : !state.siteUrl ? "default" : isGallery(state.siteUrl) ? "gallery" : "site";
  if (!document.querySelector("input[name=source]:checked")) {
    document.querySelector(`input[name=source][value=${src}]`).checked = true;
    $("siteUrl").value = state.siteUrl;
  }
  showSource();
  drawLayerTable();
}

async function scan() {
  const sel = $("ssid");
  sel.innerHTML = "<option value=''>Looking for networks…</option>";
  try {
    const nets = await api("/api/scan");
    const seen = new Set();
    sel.innerHTML = "<option value=''>Choose your network</option>";
    nets.sort((a, b) => b.rssi - a.rssi).forEach(n => {
      if (seen.has(n.ssid)) return;
      seen.add(n.ssid);
      const o = document.createElement("option");
      o.value = n.ssid; o.textContent = n.ssid + (n.open ? " (open)" : "");
      if (state && n.ssid === state.ssid) o.selected = true;
      sel.appendChild(o);
    });
    if (state && state.ssid && !seen.has(state.ssid)) {
      const o = document.createElement("option");
      o.value = state.ssid; o.textContent = state.ssid + " (saved, not seen now)"; o.selected = true;
      sel.appendChild(o);
    }
  } catch (e) { sel.innerHTML = "<option value=''>Couldn't look for networks</option>"; }
}

$("rescan").onclick = scan;
$("saveWifi").onclick = async () => {
  try {
    await api("/api/wifi", { ssid: $("ssid").value, password: $("password").value });
    $("password").value = "";
    if (state.setupMode) {
      say("wifiMsg", "Saved. Trying to connect…");
      for (let i = 0; i < 20; i++) {
        await new Promise(r => setTimeout(r, 1500));
        await refresh();
        if (state.online) { say("wifiMsg", "Connected. Now set your city below."); return; }
      }
      say("wifiMsg", "Saved, but it didn't connect. Check the password and try again.", false);
    } else {
      say("wifiMsg", "Saved. The frame uses it from now on.");
    }
  } catch (e) { say("wifiMsg", e.message, false); }
};

$("saveLocation").onclick = async () => {
  try {
    const r = await api("/api/location", { location: $("location").value });
    say("locationMsg", r.found ? "Found " + r.found + "." : "Saved. It's looked up once the frame is online.");
    refresh();
  } catch (e) { say("locationMsg", e.message, false); }
};

function chosenSource() { return document.querySelector("input[name=source]:checked")?.value; }
function showSource() {
  $("siteBox").hidden = chosenSource() !== "site";
  $("mineBox").hidden = chosenSource() !== "mine";
  $("galleryBox").hidden = chosenSource() !== "gallery";
  if (chosenSource() === "gallery") loadGallery();
}

// ---- the gallery ------------------------------------------------------------
// Approved paintings, each published as a GitHub release; the list comes from
// the project's site, so this needs the internet, not just the frame.
const GALLERY = "https://canterrain.github.io/weather-painting/gallery.json";
let galleryLoaded = false;
function isGallery(url) { return url.includes("/releases/download/gallery-"); }

async function loadGallery() {
  if (galleryLoaded) return;
  say("galleryMsg", "Loading the gallery…");
  let list;
  try {
    const r = await fetch(GALLERY, { cache: "no-cache" });
    if (!r.ok) throw new Error();
    list = (await r.json()).paintings || [];
  } catch (e) {
    say("galleryMsg", "The gallery couldn't be loaded. It needs this phone or computer to be on the internet.", false);
    return;
  }
  galleryLoaded = true;
  say("galleryMsg", list.length ? "" : "There are no paintings in the gallery yet.");
  const box = $("galleryList");
  box.innerHTML = "";
  list.forEach(p => {
    const label = document.createElement("label");
    label.className = "pick";
    const img = document.createElement("img");
    img.src = p.cover; img.alt = ""; img.loading = "lazy";
    const radio = document.createElement("input");
    radio.type = "radio"; radio.name = "galleryPick"; radio.value = p.url;
    radio.checked = state && state.siteUrl === p.url;
    const title = document.createElement("b");
    title.textContent = " " + p.title;
    const by = document.createElement("span");
    by.textContent = "by " + p.artist;
    label.append(img, radio, title, by);
    box.appendChild(label);
  });
}
document.querySelectorAll("input[name=source]").forEach(r => r.onchange = showSource);

$("savePainting").onclick = async () => {
  const src = chosenSource();
  const picked = document.querySelector("input[name=galleryPick]:checked");
  if (src === "gallery" && !picked) return say("paintingMsg", "Choose a painting from the gallery first.", false);
  const siteUrl = src === "site" ? $("siteUrl").value : src === "gallery" ? picked.value : "";
  try {
    await api("/api/painting", { source: src === "mine" ? 1 : 0, siteUrl });
    say("paintingMsg", src === "mine" ? "Saved. Upload your layers below if you haven't." : "Saved.");
    refresh();
  } catch (e) { say("paintingMsg", e.message, false); }
};

// ---- uploading layers -------------------------------------------------------
// The frame stores layers in its own format (.wpl, see painter/wpl.py), turned
// to the panel's orientation. The browser does that conversion; the frame
// only saves the result.

// growth maps for the moon's phases are made here from moon.png's shape, so
// painters only upload the moon itself (see painter/moon.py)
const isMoonGrowth = name => /_(waxing|waning)_growth\.png$/.test(name || "");

function drawLayerTable() {
  const have = new Set(state.uploaded.map(u => u.name));
  const rows = [], seen = new Set();
  for (const layer of state.layers) {
    for (const f of layer.files) {
      if (seen.has(f.png)) continue;   // one painted moon serves both phases
      seen.add(f.png);
      const ok = have.has(f.wpl);
      const cls = ok ? "have" : (layer.required ? "need" : "optional");
      const word = ok ? "uploaded" : (layer.required ? "needed" : "optional");
      const extra = f.reveal && !isMoonGrowth(f.reveal) ? ` + <code>${f.reveal}</code>` : "";
      rows.push(`<tr><td><code>${f.png}</code>${extra}</td><td class="state ${cls}">${word}</td></tr>`);
    }
  }
  $("layerTable").innerHTML = rows.join("");
}

async function readPixels(file) {
  const bmp = await createImageBitmap(file, { premultiplyAlpha: "none", colorSpaceConversion: "none" });
  const c = document.createElement("canvas");
  c.width = bmp.width; c.height = bmp.height;
  const ctx = c.getContext("2d", { willReadFrequently: true });
  ctx.drawImage(bmp, 0, 0);
  return { w: bmp.width, h: bmp.height, rgba: ctx.getImageData(0, 0, bmp.width, bmp.height).data };
}

// turn a canvas-sized buffer onto the portrait panel, like publish.to_panel
function toPanel(src, w, h, channels, rotate) {
  const pw = rotate % 180 ? h : w, ph = rotate % 180 ? w : h;
  const out = new Uint8Array(pw * ph * channels);
  for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) {
    let px, py;
    if (rotate === 90) { px = pw - 1 - y; py = x; }
    else if (rotate === 180) { px = pw - 1 - x; py = ph - 1 - y; }
    else if (rotate === 270) { px = y; py = ph - 1 - x; }
    else { px = x; py = y; }
    const s = (y * w + x) * channels, d = (py * pw + px) * channels;
    for (let c = 0; c < channels; c++) out[d + c] = src[s + c];
  }
  return { data: out, w: pw, h: ph };
}

function gray(rgba) {   // PIL's convert("L")
  const g = new Uint8Array(rgba.length / 4);
  for (let i = 0; i < g.length; i++)
    g[i] = (rgba[4 * i] * 19595 + rgba[4 * i + 1] * 38470 + rgba[4 * i + 2] * 7471 + 0x8000) >> 16;
  return g;
}

// painter/moon.py's growth_maps(): across each row of the painted disc, 255 at
// the edge that lights first and 0 at the other
function moonGrowth(rgba, w, h, waxing) {
  let x0 = w, x1 = -1, y0 = h, y1 = -1;
  for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) if (rgba[4 * (y * w + x) + 3]) {
    if (x < x0) x0 = x; if (x > x1) x1 = x; if (y < y0) y0 = y; if (y > y1) y1 = y;
  }
  if (x1 < 0) throw new Error("moon.png has no painted pixels");
  const cx = (x0 + x1) / 2, cy = (y0 + y1) / 2, r = Math.max(x1 - x0, y1 - y0) / 2 + 0.5;
  const g = new Uint8Array(w * h);
  for (let y = 0; y < h; y++) {
    const half = Math.sqrt(Math.max(r * r - (y + 0.5 - cy) ** 2, 1e-6));
    for (let x = 0; x < w; x++) {
      const xn = Math.min(1, Math.max(-1, (x + 0.5 - cx) / half));
      g[y * w + x] = Math.round((waxing ? 1 - xn : 1 + xn) / 2 * 255);
    }
  }
  return g;
}

// the same bytes painter/wpl.py's encode() + write() produce
function encodeWpl(rgba, growth, w, h) {
  let x0 = w, y0 = h, x1 = -1, y1 = -1;
  for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) if (rgba[(y * w + x) * 4 + 3]) {
    if (x < x0) x0 = x; if (x > x1) x1 = x; if (y < y0) y0 = y; if (y > y1) y1 = y;
  }
  if (x1 < 0) { x0 = 0; y0 = 0; x1 = 0; y1 = 0; }
  const bw = x1 - x0 + 1, bh = y1 - y0 + 1;
  const at = (x, y) => ((y0 + y) * w + x0 + x) * 4;

  // pixel form: one color (ALPHA), all opaque (RGB), or RGBA
  let mode = 2, solid = null, allOpaque = true, boxOpaque = true;
  for (let y = 0; y < bh; y++) for (let x = 0; x < bw; x++) {
    const i = at(x, y), a = rgba[i + 3];
    if (a !== 255) boxOpaque = false;
    if (!a) continue;
    if (a !== 255) allOpaque = false;
    if (!solid) solid = [rgba[i], rgba[i + 1], rgba[i + 2]];
    else if (mode === 2 && (rgba[i] !== solid[0] || rgba[i + 1] !== solid[1] || rgba[i + 2] !== solid[2])) mode = -1;
  }
  if (!solid) solid = [0, 0, 0];
  if (mode === -1) mode = allOpaque ? 1 : 0;
  if (mode !== 2) solid = [0, 0, 0];
  const bpp = mode === 0 ? 4 : mode === 1 ? 3 : 1;

  const parts = [], offsets = [];
  let pos = 0;
  for (let y = 0; y < bh; y++) {
    const spans = [];
    let start = -1;
    for (let x = 0; x <= bw; x++) {
      const painted = x < bw && rgba[at(x, y) + 3] > 0;
      if (painted && start < 0) start = x;
      if (!painted && start >= 0) { spans.push([start, x - start]); start = -1; }
    }
    let n = 0;
    for (const s of spans) n += s[1];
    const row = new Uint8Array(2 + spans.length * 4 + n * bpp + (growth ? n : 0));
    const dv = new DataView(row.buffer);
    dv.setUint16(0, spans.length, true);
    spans.forEach((s, k) => { dv.setUint16(2 + k * 4, s[0], true); dv.setUint16(4 + k * 4, s[1], true); });
    let o = 2 + spans.length * 4;
    for (const [sx, len] of spans) for (let x = sx; x < sx + len; x++) {
      const i = at(x, y);
      if (mode === 0) { row[o++] = rgba[i]; row[o++] = rgba[i + 1]; row[o++] = rgba[i + 2]; row[o++] = rgba[i + 3]; }
      else if (mode === 1) { row[o++] = rgba[i]; row[o++] = rgba[i + 1]; row[o++] = rgba[i + 2]; }
      else row[o++] = rgba[i + 3];
    }
    if (growth) for (const [sx, len] of spans) for (let x = sx; x < sx + len; x++) row[o++] = growth[(y0 + y) * w + x0 + x];
    offsets.push(pos);
    pos += row.length;
    parts.push(row);
  }
  const head = new Uint8Array(32 + 4 * bh);
  const hv = new DataView(head.buffer);
  head.set([87, 80, 76, 50]);   // "WPL2"
  hv.setUint16(4, x0, true); hv.setUint16(6, y0, true); hv.setUint16(8, bw, true); hv.setUint16(10, bh, true);
  head[12] = (growth ? 1 : 0) | (boxOpaque ? 2 : 0);
  head[13] = mode;
  head[14] = solid[0]; head[15] = solid[1]; head[16] = solid[2];
  offsets.forEach((v, k) => hv.setUint32(32 + 4 * k, v, true));
  return new Blob([head, ...parts]);
}

async function uploadFiles(fileList) {
  const files = new Map([...fileList].map(f => [f.name.toLowerCase(), f]));
  const jobs = [], known = new Set();
  for (const layer of state.layers) for (const f of layer.files) {
    known.add(f.png); if (f.reveal) known.add(f.reveal);
    if (files.has(f.png)) jobs.push(f);
  }
  const unknown = [...files.keys()].filter(n => !known.has(n));
  if (!jobs.length) {
    say("uploadMsg", "None of these names are layers in the painting guide" +
        (unknown.length ? " (" + unknown.join(", ") + ")" : "") + ".", false);
    return;
  }
  const [W, H] = state.canvas;
  let done = 0;
  const problems = [];
  for (const job of jobs) {
    say("uploadMsg", `Converting and sending ${job.png} (${done + 1} of ${jobs.length})…`);
    try {
      const img = await readPixels(files.get(job.png));
      if (img.w !== W || img.h !== H) throw new Error(`${job.png} is ${img.w}×${img.h}; it needs to be ${W}×${H}`);
      let growth = null;
      if (job.reveal) {
        const rev = files.get(job.reveal);
        let g;
        if (rev) {
          const r = await readPixels(rev);
          if (r.w !== W || r.h !== H) throw new Error(`${job.reveal} needs to be ${W}×${H}`);
          g = gray(r.rgba);
        } else if (isMoonGrowth(job.reveal)) {
          g = moonGrowth(img.rgba, W, H, job.reveal.includes("_waxing_"));
        } else throw new Error(`${job.png} also needs ${job.reveal} in the same upload`);
        growth = toPanel(g, W, H, 1, state.rotate).data;
      }
      const panel = toPanel(img.rgba, W, H, 4, state.rotate);
      const blob = encodeWpl(panel.data, growth, panel.w, panel.h);
      await api("/api/upload", blob, job.wpl);
      done++;
    } catch (e) { problems.push(e.message); }
  }
  await refresh();
  const lines = [`Uploaded ${done} of ${jobs.length}.`];
  if (problems.length) lines.push(problems.join(". "));
  if (unknown.length) lines.push("Not in the painting guide, so skipped: " + unknown.join(", "));
  say("uploadMsg", lines.join(" "), problems.length ? false : true);
}

$("pick").onclick = () => $("files").click();
$("files").onchange = e => uploadFiles(e.target.files);
const drop = $("drop");
drop.ondragover = e => { e.preventDefault(); drop.classList.add("over"); };
drop.ondragleave = () => drop.classList.remove("over");
drop.ondrop = e => { e.preventDefault(); drop.classList.remove("over"); uploadFiles(e.dataTransfer.files); };
$("clearMine").onclick = async () => {
  if (!confirm("Remove every uploaded layer from the frame?")) return;
  await api("/api/delete", { name: "*" });
  refresh();
};

// ---- demo, updates, done ----------------------------------------------------

$("demo").onclick = async () => {
  await api("/api/demo", {});
  document.body.innerHTML = "<main><h1>Starting the demo</h1><p>The first picture takes about a minute. " +
    "On the frame, the middle button skips a season, the top button goes back to the weather.</p></main>";
};

$("autoUpdate").onchange = () => api("/api/options", { autoUpdate: $("autoUpdate").checked ? 1 : 0 });

$("checkUpdate").onclick = async () => {
  say("updateMsg", "Checking…");
  try {
    const r = await api("/api/check-update", {});
    $("installUpdate").hidden = !r.newer;
    say("updateMsg", r.newer ? `Version ${r.latest} is available.` : `Up to date (${r.current}).`);
  } catch (e) { say("updateMsg", e.message, false); }
};
$("installUpdate").onclick = async () => {
  say("updateMsg", "Downloading and installing. This takes a minute; the frame restarts afterward.");
  try { await api("/api/install-update", {}); say("updateMsg", "Installed. The frame is restarting."); }
  catch (e) { say("updateMsg", e.message, false); }
};
$("fwUpload").onclick = async () => {
  const f = $("fwFile").files[0];
  if (!f) return;
  say("updateMsg", "Sending " + f.name + "…");
  try { await api("/api/firmware", f, "firmware.bin"); say("updateMsg", "Installed. The frame is restarting."); }
  catch (e) { say("updateMsg", e.message, false); }
};

$("done").onclick = async () => {
  await api("/api/done", {});
  document.body.innerHTML = "<main><h1>All set</h1><p>The frame is drawing your painting. " +
    "You can close this page.</p></main>";
};

refresh().then(scan).catch(e => { $("status").textContent = "Couldn't reach the frame: " + e.message; });
</script>
</body>
</html>
)WP";
