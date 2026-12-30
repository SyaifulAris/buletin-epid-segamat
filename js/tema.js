// 10 templat latar. Setiap satu: palet + corak halaman + pencahayaan ilustrasi 3D.
// art: fail ilustrasi (gelap dirender khas; cerah guna set "putih" yang didarab dengan warna kertas).
export const TEMA = [
  { id: 'merah', nama: 'Merah Darah', gelap: 1, art: 'merah', bg: '#0C080E', bg2: '#22151A', tx: '#F6EEE8', tx2: '#BFAEA8', red: '#E8261C', amb: '#FFB31A', mut: '#6E5357', grn: '#56C596', drd: '#7D110E', org: '#FF6B3A', on: '#F6EEE8', hi: '#FFB31A' },
  { id: 'putih', nama: 'Putih Klinikal', art: 'putih', bg: '#FFFFFF', bg2: '#F5EDED', tx: '#1C1013', tx2: '#6A5559', red: '#D3141A', amb: '#B04A00', mut: '#CDBBBD', grn: '#127A3C', drd: '#8E0F14', org: '#C62F10', on: '#FFFFFF', hi: '#1C1013' },
  { id: 'biru', nama: 'Biru Radar', gelap: 1, art: 'biru', bg: '#050B1E', bg2: '#0F1D40', tx: '#EDF4FF', tx2: '#A3B6D6', red: '#FF4B3E', amb: '#5CE1FF', mut: '#3C5688', grn: '#5FE0A0', drd: '#12357E', org: '#FF8A5C', on: '#EDF4FF', hi: '#5CE1FF' },
  { id: 'kuning', nama: 'Kuning Amaran', art: 'putih', bg: '#FFCB1F', bg2: '#FFDD6B', tx: '#17120A', tx2: '#55430A', red: '#B3140C', amb: '#8A1B00', mut: '#D3A00C', grn: '#0B5B2A', drd: '#17120A', org: '#A31906', on: '#FFFFFF', hi: '#17120A' },
  { id: 'hijau', nama: 'Hijau Toksik', gelap: 1, art: 'hijau', bg: '#050D08', bg2: '#10241A', tx: '#EFFBEF', tx2: '#A5C4AC', red: '#FF4A36', amb: '#B9F23C', mut: '#3E6A4E', grn: '#5FE08C', drd: '#134A27', org: '#FF8B4A', on: '#EFFBEF', hi: '#B9F23C' },
  { id: 'pudina', nama: 'Hijau Klinik', art: 'putih', bg: '#E3F4EC', bg2: '#C9E8DA', tx: '#0B2A22', tx2: '#3E6257', red: '#C71F1F', amb: '#9A4300', mut: '#A3CDBB', grn: '#0B6B3C', drd: '#0C5946', org: '#B8300E', on: '#FFFFFF', hi: '#0B2A22' },
  { id: 'ungu', nama: 'Ungu Mikroskop', gelap: 1, art: 'ungu', bg: '#0D0616', bg2: '#22123A', tx: '#F7EEFF', tx2: '#BBA6D0', red: '#FF4C6A', amb: '#FF9CF0', mut: '#62457F', grn: '#6FE3B4', drd: '#581A78', org: '#FF8E62', on: '#F7EEFF', hi: '#FFC4F6' },
  { id: 'akhbar', nama: 'Akhbar Harian', art: 'putih', kelabu: 1, bg: '#EFEFEC', bg2: '#DEDEDA', tx: '#121212', tx2: '#4C4C4A', red: '#C4120F', amb: '#A31310', mut: '#B9B9B4', grn: '#1D5F35', drd: '#121212', org: '#B0200D', on: '#FFFFFF', hi: '#121212' },
  { id: 'songket', nama: 'Songket Emas', gelap: 1, art: 'songket', bg: '#100A06', bg2: '#2A1C10', tx: '#FFF6E3', tx2: '#CDB794', red: '#EE4030', amb: '#F0BC4B', mut: '#75582F', grn: '#7CD39A', drd: '#6B1512', org: '#FF8248', on: '#FFF6E3', hi: '#F0BC4B' },
  { id: 'jingga', nama: 'Jingga Fajar', art: 'putih', bg: '#FFE3CF', bg2: '#FFD0B0', tx: '#2B120A', tx2: '#744636', red: '#C81E10', amb: '#A33A00', mut: '#E3AE8D', grn: '#1C6B37', drd: '#93230F', org: '#B92A0C', on: '#FFFFFF', hi: '#2B120A' },
];
export const cariTema = id => TEMA.find(t => t.id === id) || TEMA[0];

export const MW = 8.268, MH = 11.693; // A4 dalam inci
const rgba = (h, a) => `rgba(${parseInt(h.slice(1, 3), 16)},${parseInt(h.slice(3, 5), 16)},${parseInt(h.slice(5, 7), 16)},${a})`;
const rawak = s => () => (s = (s * 16807) % 2147483647) / 2147483647;

// ---------- Corak latar ----------
const CORAK = {
  merah(c, W, H, t) { const r = rawak(7); for (let i = 0; i < 46; i++) { const x = r() * W, y = r() * H, a = r() * 3.14, s = 26 + r() * 74; c.save(); c.translate(x, y); c.rotate(a); c.scale(1, .55 + r() * .4); const g = c.createRadialGradient(0, 0, s * .12, 0, 0, s); g.addColorStop(0, rgba('#7D110E', .03)); g.addColorStop(.7, rgba('#7D110E', .20)); g.addColorStop(1, rgba('#7D110E', 0)); c.fillStyle = g; c.beginPath(); c.arc(0, 0, s, 0, 7); c.fill(); c.restore(); } },
  putih(c, W, H) { c.fillStyle = 'rgba(180,20,26,.055)'; for (let y = 40; y < H; y += 62) for (let x = 40; x < W; x += 62) { c.fillRect(x - 5, y - 1.4, 10, 2.8); c.fillRect(x - 1.4, y - 5, 2.8, 10); } },
  biru(c, W, H) { c.strokeStyle = 'rgba(92,225,255,.055)'; c.lineWidth = 1.5; for (let x = 0; x < W; x += 62) { c.beginPath(); c.moveTo(x, 0); c.lineTo(x, H); c.stroke(); } for (let y = 0; y < H; y += 62) { c.beginPath(); c.moveTo(0, y); c.lineTo(W, y); c.stroke(); } c.strokeStyle = 'rgba(92,225,255,.10)'; for (let i = 1; i < 9; i++) { c.beginPath(); c.arc(W * .9, H * .93, i * 105, 0, 7); c.stroke(); } const g = c.createRadialGradient(W * .9, H * .93, 0, W * .9, H * .93, 700); g.addColorStop(0, 'rgba(38,110,220,.30)'); g.addColorStop(1, 'rgba(38,110,220,0)'); c.fillStyle = g; c.fillRect(0, 0, W, H); },
  kuning(c, W, H) { const j = (y, h) => { c.save(); c.beginPath(); c.rect(0, y, W, h); c.clip(); c.fillStyle = '#17120A'; for (let x = -80; x < W + 80; x += 72) { c.beginPath(); c.moveTo(x, y + h); c.lineTo(x + 36, y + h); c.lineTo(x + 36 + h, y); c.lineTo(x + h, y); c.fill(); } c.restore(); }; j(0, 30); j(H - 30, 30); },
  hijau(c, W, H) { const s = 46, r = rawak(5); for (let j = -1; j * s * 1.5 < H + s; j++) for (let i = -1; i * s * 1.732 < W + s; i++) { const x = i * s * 1.732 + (j & 1 ? s * .866 : 0), y = j * s * 1.5; c.beginPath(); for (let k = 0; k < 6; k++) { const a = Math.PI / 3 * k + Math.PI / 6; c[k ? 'lineTo' : 'moveTo'](x + (s - 3) * Math.cos(a), y + (s - 3) * Math.sin(a)); } c.closePath(); const v = r(); if (v > .86) { c.fillStyle = 'rgba(95,224,140,.075)'; c.fill(); } c.strokeStyle = 'rgba(95,224,140,.06)'; c.lineWidth = 1.5; c.stroke(); } },
  pudina(c, W, H) { for (let i = 0; i < 5; i++) { c.fillStyle = `rgba(12,89,70,${.028 + i * .006})`; c.beginPath(); c.moveTo(0, H); for (let x = 0; x <= W; x += 10) c.lineTo(x, H - 300 + i * 58 + Math.sin(x / 190 + i * 1.2) * 48); c.lineTo(W, H); c.fill(); } },
  ungu(c, W, H) { const r = rawak(11); for (let i = 0; i < 90; i++) { const x = r() * W, y = r() * H, s = 6 + r() * r() * 95; const g = c.createRadialGradient(x, y, 0, x, y, s), k = r() > .5 ? '200,80,255' : '255,110,200'; g.addColorStop(0, `rgba(${k},.13)`); g.addColorStop(.8, `rgba(${k},.07)`); g.addColorStop(1, `rgba(${k},0)`); c.fillStyle = g; c.beginPath(); c.arc(x, y, s, 0, 7); c.fill(); } },
  akhbar(c, W, H) { c.fillStyle = 'rgba(0,0,0,.10)'; for (let y = 0; y < H; y += 13) for (let x = (y / 13 & 1) * 6.5; x < W; x += 13) { const d = Math.max(0, (x / W * .5 + y / H - .85) * 2.2); if (d > .02) { c.beginPath(); c.arc(x, y, Math.min(4.6, d * 4.4), 0, 7); c.fill(); } } },
  songket(c, W, H) { const s = 62; const m = (x, y, k, a) => { c.save(); c.translate(x, y); c.fillStyle = `rgba(240,188,75,${a})`; for (let i = 0; i < 4; i++) { c.rotate(Math.PI / 2); c.beginPath(); c.moveTo(0, -k * .16); c.lineTo(k * .16, -k * .48); c.lineTo(0, -k * .8); c.lineTo(-k * .16, -k * .48); c.fill(); } c.rotate(Math.PI / 4); c.fillRect(-k * .12, -k * .12, k * .24, k * .24); for (let i = 0; i < 4; i++) { c.rotate(Math.PI / 2); c.fillRect(-k * .05, k * .3, k * .1, k * .28); } c.restore(); };
    for (let j = 0; j * s < H + s; j++) for (let i = 0; i * s < W + s; i++) if ((i + j) % 2 === 0) m(i * s, j * s, s * .5, .055); for (let x = 20; x < W + 30; x += 40) { m(x, 16, 26, .8); m(x, H - 16, 26, .8); } c.fillStyle = 'rgba(240,188,75,.8)'; c.fillRect(0, 31, W, 2); c.fillRect(0, H - 33, W, 2); },
  jingga(c, W, H) { c.strokeStyle = 'rgba(163,58,0,.10)'; c.lineWidth = 2; for (let i = 1; i < 17; i++) { c.beginPath(); for (let a = 0; a <= 6.3; a += .05) { const r = i * 44 * (1 + .13 * Math.sin(3 * a + i * .22) + .07 * Math.sin(5 * a - i * .3)); c[a ? 'lineTo' : 'moveTo'](W * .97 + r * Math.cos(a), H * .9 + r * Math.sin(a)); } c.stroke(); } },
};

// ---------- Komposit imej latar satu halaman ----------
const imejCache = new Map();
export function muatImej(url) {
  if (!imejCache.has(url)) imejCache.set(url, new Promise((ok, no) => { const i = new Image(); i.onload = () => ok(i); i.onerror = () => { imejCache.delete(url); no(new Error('Imej gagal dimuat: ' + url.slice(0, 60))); }; i.src = url; }));
  return imejCache.get(url);
}
// Imej logo/QR/senarai adalah pilihan: jika fail tiada dalam folder img, ia ditinggalkan sahaja
export const TIADA = new Set();
export const semakImej = () => Promise.all(['kkm.png', 'membantu.png', 'rakan.png', 'qr-fb.png', 'qr-tiktok.png', 'notifikasi.jpg'].map(n => muatImej('img/' + n).catch(() => TIADA.add('img/' + n))));
const kanvas = (w, h) => { const c = document.createElement('canvas'); c.width = w; c.height = h; return c; };
const latarCache = new Map();
// mod: null (corak sahaja) | 'muka' (ilustrasi penuh di atas) | 'jalur' (ilustrasi kanan atas) | 'poster'
export function latar(t, mod, seni, skala = 150) {
  const k = [t.id, mod, seni, skala].join('|');
  if (!latarCache.has(k)) { if (latarCache.size > 70) latarCache.delete(latarCache.keys().next().value); latarCache.set(k, bina(t, mod, seni, skala)); }
  return latarCache.get(k);
}
async function bina(t, mod, seni, skala) {
  const W = Math.round(MW * skala), H = Math.round(MH * skala), K = kanvas(W, H), c = K.getContext('2d');
  c.fillStyle = t.bg; c.fillRect(0, 0, W, H);
  c.save(); c.scale(skala / 150, skala / 150); CORAK[t.id](c, MW * 150, MH * 150, t); c.restore();
  if (mod) {
    const im = await muatImej(`seni/${t.art}-${seni}.webp`);
    const g = { muka: [-.13, .098, 1.2], jalur: [seni === 'nyamuk' ? .36 : .22, seni === 'nyamuk' ? .03 : -.03, seni === 'nyamuk' ? .78 : .86], poster: [-.07, .02, 1.14] }[mod];
    const w = W * g[2], h = w * .75, x = W * g[0], y = H * g[1];
    const L = kanvas(W, Math.ceil(y + h)), l = L.getContext('2d'); if (t.kelabu) l.filter = 'grayscale(1) contrast(1.15)';
    l.drawImage(im, x, y, w, h); l.filter = 'none';
    // pudarkan tepi
    l.globalCompositeOperation = 'destination-out';
    const pudar = (x0, y0, x1, y1, henti) => { const q = l.createLinearGradient(x0, y0, x1, y1); henti.forEach(([p, a]) => q.addColorStop(p, `rgba(0,0,0,${a})`)); l.fillStyle = q; l.fillRect(0, 0, W, L.height); };
    pudar(0, y, 0, y + h, [[0, 1], [mod === 'jalur' ? .14 : .2, 0], [mod === 'jalur' ? .5 : t.gelap ? .7 : .56, 0], [mod === 'jalur' ? .8 : t.gelap ? 1 : .8, 1]]);
    if (mod === 'jalur') pudar(W * .3, 0, W * .7, 0, [[0, 1], [.35, .8], [1, 0]]);
    c.globalCompositeOperation = t.gelap ? 'source-over' : 'multiply'; c.drawImage(L, 0, 0); c.globalCompositeOperation = 'source-over';
  }
  return K.toDataURL('image/jpeg', .88);
}
