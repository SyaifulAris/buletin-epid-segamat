// Poster lokaliti kes denggi: 20 latar bergambar, senarai daripada line listing eDengue atau ditaip sendiri.
import { MW as W, MH as H, muatImej, TIADA, adaFoto } from './tema.js';
import { urlFoto } from './adegan.js';
import { urai, lebar } from './lukis.js';
import { tarikhME, mukimCantik } from './model.js';
const G = (bg, bg2, amb, red, tx = '#FFFFFF', tx2 = '#E3D9D4') => ({ gelap: 1, bg, bg2, amb, red, tx, tx2, on: '#17100F' });
const C = (bg, bg2, amb, red, tx = '#16202B', tx2 = '#44525F') => ({ bg, bg2, amb, red, tx, tx2, on: '#FFFFFF' });
// y0: imej bermula pada inci ke berapa dari atas (supaya objek utama tidak terlindung oleh tajuk)
export const LATAR = [
  { id: 'merah', nama: 'Nyamuk merah', g: 'merah-nyamuk', y0: 0.8, ...G('#0E0709', '#36100F', '#FFC24D', '#C4161C') },
  { id: 'gigit', nama: 'Gigitan nyamuk', g: 'poster-gigit', y0: 1.5, ...G('#071417', '#12343A', '#FFD36B', '#C81E22') },
  { id: 'kuning', nama: 'Nyamuk kuning', g: 'poster-kuning', y0: 1.0, ...G('#120D02', '#40300A', '#FFD21F', '#B71512') },
  { id: 'serbu', nama: 'Serbuan nyamuk', g: 'poster-serbu', y0: 0.5, ...G('#150A1C', '#3B1B3D', '#FFBE5C', '#D03A1E') },
  { id: 'foging1', nama: 'Fogging malam', g: 'poster-foging1', ...G('#0F0A0C', '#3A2116', '#FFB347', '#C9331A') },
  { id: 'foging2', nama: 'Fogging pagi', g: 'poster-foging2', ...C('#E9F5E4', '#FFFFFF', '#176B2C', '#C51E1E', '#10301B', '#33503B') },
  { id: 'gotong1', nama: 'Gotong-royong', g: 'poster-gotong1', ...C('#E4F2FB', '#FFFFFF', '#0B5C94', '#CF1F22', '#0C2A40', '#35536A') },
  { id: 'gotong2', nama: 'Kutip bekas buangan', g: 'poster-gotong2', ...C('#FFF0CF', '#FFFFFF', '#8E3E00', '#BF1E16', '#33200A', '#62492B') },
  { id: 'drip1', nama: 'Pesakit masuk drip', g: 'poster-drip1', y0: 1.0, ...G('#05191B', '#0E3B3F', '#8FF0E2', '#C9252B') },
  { id: 'drip2', nama: 'Drip di wad', g: 'poster-drip2', y0: 1.0, ...C('#E2F1EF', '#FFFFFF', '#0B625E', '#C71F25', '#0B2C2D', '#355655') },
  { id: 'wabak1', nama: 'Wabak merebak', g: 'poster-wabak1', ...G('#160406', '#4A0E12', '#FFD479', '#E0221F') },
  { id: 'wabak2', nama: 'Dijangkiti', g: 'poster-wabak2', ...G('#0C0509', '#31090F', '#FF9C8A', '#D51E22') },
  { id: 'bekas', nama: 'Bekas air bertakung', g: 'poster-bekas', ...G('#161005', '#3D2C0F', '#FFCB5E', '#B9321A') },
  { id: 'periksa', nama: 'Periksa bekas air', g: 'poster-periksa', ...G('#06111B', '#13304A', '#FFD98A', '#C4262A') },
  { id: 'ambulans', nama: 'Ambulans', g: 'poster-ambulans', y0: 0.9, ...G('#0A0820', '#231E54', '#9FD0FF', '#D8232C') },
  { id: 'jentik', nama: 'Jentik-jentik', g: 'jentik-1', ...G('#080F07', '#22331A', '#E6EE6E', '#C43A1E') },
  { id: 'taman', nama: 'Taman perumahan', g: 'taman-1', ...C('#EEF1F5', '#FFFFFF', '#9A1B20', '#D01F26', '#161C26', '#454F5E') },
  { id: 'darah', nama: 'Virus dalam darah', g: 'darah-2', ...G('#1C0406', '#4B1011', '#F7E08C', '#D92B20') },
  { id: 'biru', nama: 'Nyamuk biru', g: 'biru-nyamuk', y0: 0.8, ...G('#050B1E', '#122B5C', '#6FE3FF', '#D8322B') },
  { id: 'putih', nama: 'Nyamuk putih', g: 'putih-nyamuk', y0: 0.8, darab: 1, ...C('#FFFFFF', '#F7E9E9', '#A8141A', '#C4161C', '#1C1013', '#5A474A') },
  // Foto. pt: bahagian foto (0-1) yang berada di tepi atas poster
  { id: 'f-fogging', nama: 'Foto fogging', foto: 'fotofogging', pt: 0.17, ...G('#07120F','#14363A','#8FE8F5','#D0281F') },
  { id: 'f-gotong', nama: 'Foto gotong-royong', foto: 'fotogotong', pt: 0.2, ...G('#0A0F1C','#1C2A4C','#FFD15C','#D22530') },
  { id: 'f-nyamuk', nama: 'Foto nyamuk Aedes', foto: 'fotonyamuk', pt: 0.1, ...G('#0A1205','#26390F','#DCF25E','#C8261A') },
  { id: 'f-larva', nama: 'Foto jentik-jentik', foto: 'fotolarva', pt: 0.22, ...G('#13110A','#3A331A','#F5D765','#C43A1A') },
  { id: 'f-periksa', nama: 'Foto periksa pembiakan', foto: 'fotoperiksa', pt: 0, y0: 0.6, ...G('#060F1C','#15335A','#86D2FF','#CF2A2A') },
  { id: 'f-jiran', nama: 'Foto bersih kejiranan', foto: 'fotojiran', pt: 0.17, ...C('#F3FAF3', '#FFFFFF', '#0E6B38', '#CC1F25', '#10281A', '#46604F') },
];
const FOTO = { id: 'foto', nama: 'Gambar sendiri', ...G('#100C0D', '#3A1816', '#FFC24D', '#C4161C') };
export const latarAda = () => LATAR.filter(l => adaFoto(l.foto));
export const cariLatar = id => id === 'foto' ? FOTO : latarAda().find(l => l.id === id) || LATAR[0];
export const TEKS = { t1: 'KAWASAN KES', t2: 'DEMAM DENGGI SEGAMAT', mesej: 'Luangkan 10 Minit Cari & Musnahkan\nTempat-Tempat Pembiakan Nyamuk Aedes', slogan: 'Tiada Aedes, Tiada Denggi  •  Tidak Peduli, Maut Menanti', pejabat: 'PEJABAT KESIHATAN SEGAMAT' };
export const lokAsal = () => ({ latar: 'merah', kes: false, mukim: true, dalam: false, teks: {}, me: {}, foto: null });
const dd = t => { const d = new Date(t), p = n => String(n).padStart(2, '0'); return `${p(d.getUTCDate())}/${p(d.getUTCMonth() + 1)}/${d.getUTCFullYear()}`; };
export const tarikhAsal = M => tarikhME(M.tahun, M.me).map(dd).join(' – ');
// Senarai automatik: satu baris setiap lokaliti, "Nama lokaliti, Mukim | bilangan kes"
export function senaraiAsal(M, tambahMukim = true) {
  const l = M.denggi?.lokK || (M.denggi?.lok || []).map(n => [n, null, null]);
  return l.map(([n, m, k]) => { const mk = m && mukimCantik(m); return n + (tambahMukim && mk && !n.toLowerCase().includes(mk.toLowerCase()) ? ', ' + mk : '') + (k ? ' | ' + k : ''); }).join('\n');
}
const baca = s => s.split('\n').map(b => b.replace(/^\s*(?:\d{1,2}[.)]\s+|[•*-]\s+)/, '').trim()).filter(Boolean).map(b => { const m = b.match(/^(.*?)\s*\|\s*(\d+)?\s*(?:kes)?\s*$/i); return m ? { n: m[1], k: m[2] ? +m[2] : null } : { n: b, k: null }; });

const MUAT = 16; // maksimum lokaliti satu halaman
export function binaLokaliti({ M, lok, idLatar }) {
  const t = cariLatar(idLatar || lok.latar), T0 = { ...TEKS, ...lok.teks }, me = lok.me[`${M.tahun}-${M.me}`] || {}, senarai = baca(me.senarai ?? senaraiAsal(M, lok.mukim)), tarikh = me.tarikh ?? tarikhAsal(M);
  const bil = Math.max(1, Math.ceil(senarai.length / MUAT)), per = Math.ceil(senarai.length / bil) || 1, hal = [];
  for (let p = 0; p < bil; p++) {
    const S = senarai.slice(p * per, (p + 1) * per), L = [], cx = (w, y, isi, o) => L.push({ k: 'txt', x: (W - w) / 2, y, w, s: 12, c: t.tx, al: 'c', ...o, p: urai(isi, { c: o.c || t.tx, hc: t.amb }) });
    cx(7.3, .5, T0.t1, { s: 42, m: true, c: t.amb, h: .78, va: 'm', nama: 'Tajuk kecil' }); cx(8.0, 1.2, T0.t2, { s: 74, m: true, h: 1.15, va: 'm', nama: 'Tajuk besar' });
    const dua = S.length > 5, r = Math.max(1, Math.ceil(S.length / (dua ? 2 : 1))), rh = S.length <= 3 ? .47 : r <= 5 ? .43 : .38, jr = .075, bawah = 9.12, y0 = bawah - r * (rh + jr), yp = y0 - .72;
    L.push({ k: 'rect', x: (W - 4.9) / 2, y: yp, w: 4.9, h: .55, r: .27, f: t.red, nama: 'Tarikh' }); cx(4.7, yp, tarikh, { s: 23, b: true, c: '#FFFFFF', h: .55, va: 'm' });
    const lw = dua ? 3.62 : 5.9, x0 = dua ? (W - 2 * lw - .12) / 2 : (W - lw) / 2;
    if (!S.length) { L.push({ k: 'rect', x: x0, y: y0, w: lw, h: rh, r: .07, f: t.bg2, a: .94 }); cx(lw - .3, y0, 'Tiada kes baharu dilaporkan', { s: 17, h: rh, va: 'm' }); }
    S.forEach((o, i) => { const x = x0 + (dua ? Math.floor(i / r) * (lw + .12) : 0), y = y0 + (i % r) * (rh + jr), d = rh - .1, kes = lok.kes && o.k ? `${o.k} kes` : '', kw = kes ? .72 : 0;
      L.push({ k: 'rect', x, y, w: lw, h: rh, r: .07, f: t.bg2, a: .94, nama: `Lokaliti ${p * per + i + 1}` }, { k: 'ell', x: x + .07, y: y + .05, w: d, f: t.amb });
      const no = String(p * per + i + 1); L.push({ k: 'txt', x: x + .07, y: y + .05, w: d, h: d, va: 'm', al: 'c', s: rh > .4 ? 15 : 13, b: true, c: t.on, p: [[{ t: no }]] });
      L.push({ k: 'txt', x: x + rh + .12, y, w: lw - rh - .2 - kw, h: rh, va: 'm', s: dua ? 15 : 20, c: t.tx, p: [[{ t: o.n }]] }); if (kes) L.push({ k: 'txt', x: x + lw - kw - .1, y, w: kw, h: rh, va: 'm', al: 'r', s: dua ? 13 : 16, b: true, c: t.amb, p: [[{ t: kes }]] }); });
    cx(7.2, 9.24, T0.mesej, { s: 21, b: true, c: t.amb, h: .74, va: 'm' }); cx(7.2, 10.0, T0.slogan, { s: 14, h: .28, va: 'm' });
    const kk = !TIADA.has('img/kkm.png'), mb = !TIADA.has('img/membantu.png'); L.push({ k: 'rect', x: .1, y: 10.42, w: W - .2, h: 1.14, f: '#FFFFFF', nama: 'Jalur pejabat', ...(t.gelap ? {} : { gc: t.amb }) });
    if (kk) L.push({ k: 'img', u: 'img/kkm.png', x: .26, y: 10.5, w: 1.31, h: .98, alt: 'Kementerian Kesihatan Malaysia' }); if (mb) L.push({ k: 'img', u: 'img/membantu.png', x: W - 1.3, y: 10.5, w: 1.02, h: .98, alt: 'Kami Sedia Membantu' });
    const tw = kk || mb ? W - 3.25 : W - 1, sp = Math.min(36, 36 * tw / (lebar(T0.pejabat, 36, 'm') * 1.13)); L.push({ k: 'txt', x: (W - tw) / 2 + (kk && mb ? .13 : 0), y: 10.42, w: tw, h: 1.14, va: 'm', al: 'c', s: sp, m: true, c: '#121212', p: [[{ t: T0.pejabat }]] });
    const g = t.id === 'foto' ? lok.foto : t.foto ? urlFoto(t.foto) : t.g && `seni/${t.g}.webp`, hi = yp + (t.foto ? 1.15 : .75);
    hal.push({ id: 'hebahan' + (p ? p + 1 : ''), kelas: 'lok', nama: 'Poster lokaliti denggi' + (bil > 1 ? ` ${p + 1}/${bil}` : ''), L, induk: false, seni: true, latar: s => latarLok(t, g, hi, s), kunciLatar: ['lok', t.id, hi.toFixed(2), g?.length > 60 ? g.length + g.slice(-40) : ''].join('-'), nota: '' });
  }
  return hal;
}
const simpanan = new Map(), rgba = (h, a) => `rgba(${[1, 3, 5].map(i => parseInt(h.slice(i, i + 2), 16)).join()},${a})`;
function latarLok(t, g, hi, skala = 150) { const k = [t.id, g?.length > 60 ? g.length + g.slice(-60) : g, hi.toFixed(2), skala].join('|'); if (!simpanan.has(k)) { if (simpanan.size > 60) simpanan.delete(simpanan.keys().next().value); simpanan.set(k, lukisLatar(t, g, hi, skala)); } return simpanan.get(k); }
async function lukisLatar(t, g, hi, skala) {
  const w = Math.round(W * skala), h = Math.round(H * skala), K = document.createElement('canvas'); K.width = w; K.height = h; const c = K.getContext('2d'); c.fillStyle = t.bg; c.fillRect(0, 0, w, h);
  let q = c.createRadialGradient(w / 2, hi * skala, 0, w / 2, hi * skala, w * .75); q.addColorStop(0, rgba(t.red, t.gelap ? .22 : .06)); q.addColorStop(1, rgba(t.red, 0)); c.fillStyle = q; c.fillRect(0, 0, w, h);
  const im = g && await muatImej(g).catch(() => null); if (im) { const L = document.createElement('canvas'), bh = Math.round(hi * skala), ya = (t.y0 || 0) * skala; L.width = w; L.height = bh; const l = L.getContext('2d'), s = Math.max(w / im.width, (bh - ya) / im.height), dw = im.width * s, dh = im.height * s; l.drawImage(im, (w - dw) / 2, t.pt == null ? ya + (bh - ya - dh) * .5 : Math.max(bh - dh, ya - t.pt * dh), dw, dh); if (ya) l.clearRect(0, 0, w, ya);
    l.globalCompositeOperation = 'destination-out'; const p = (a, b, z) => { const q = l.createLinearGradient(0, a * skala, 0, b * skala); z.forEach(([o, v]) => q.addColorStop(o, `rgba(0,0,0,${v})`)); l.fillStyle = q; l.fillRect(0, 0, w, bh); };
    if (t.y0) p(t.y0, t.y0 + 1, [[0, 1], [.35, .55], [1, 0]]); p(0, 3.1, t.gelap ? [[0, .78], [.62, .6], [1, 0]] : [[0, .88], [.66, .74], [1, 0]]); p(hi - (t.foto ? 2.3 : 1.9), hi, [[0, 0], [.55, .62], [1, 1]]);
    c.globalCompositeOperation = t.darab ? 'multiply' : 'source-over'; c.drawImage(L, 0, 0); c.globalCompositeOperation = 'source-over'; }
  return K.toDataURL('image/jpeg', .9);
}
