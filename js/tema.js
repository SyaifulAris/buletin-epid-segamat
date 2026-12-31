import { pecah, lukisData, versiData, urlFoto, FOTO } from './adegan.js';
// 20 templat latar: 10 bergambar adegan (adegan + susun muka depan) dan 10 organisma. Setiap satu: palet + corak halaman + pencahayaan ilustrasi 3D.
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
  // ---- Templat bergambar adegan. susun: reka letak muka depan (bawah | atas | bulat | condong)
  { id: 'banjir', nama: 'Banjir Malam', gelap: 1, adegan: 'banjir', susun: 'bawah', art: 'biru', bg: '#07101A', bg2: '#14222F', tx: '#F1F6FA', tx2: '#A9BCCB', red: '#F0503C', amb: '#FFC765', mut: '#48637A', grn: '#6BD6A6', drd: '#7A2A20', org: '#FF9A62', on: '#FFF7EC', hi: '#FFC765' },
  { id: 'darah', nama: 'Dalam Salur Darah', gelap: 1, adegan: 'darah', susun: 'bulat', art: 'merah', bg: '#1C0406', bg2: '#380C0E', tx: '#FFF1EA', tx2: '#DDB2A8', red: '#FF4A30', amb: '#F4DE8E', mut: '#87413C', grn: '#8FDDA8', drd: '#8E1512', org: '#FF9468', on: '#FFF1EA', hi: '#F4DE8E' },
  { id: 'makmal', nama: 'Makmal Kesihatan', adegan: 'makmal', susun: 'atas', art: 'putih', bg: '#FFFFFF', bg2: '#E9F1F6', tx: '#10202B', tx2: '#4B6170', red: '#D3202A', amb: '#A44300', mut: '#B4C8D4', grn: '#0D7444', drd: '#14506E', org: '#C2340F', on: '#FFFFFF', hi: '#10202B' },
  { id: 'jentik', nama: 'Jentik-jentik', gelap: 1, adegan: 'jentik', susun: 'bawah', art: 'hijau', bg: '#080F07', bg2: '#1B2912', tx: '#F6FAE8', tx2: '#BAC9A0', red: '#FF5638', amb: '#E6EE6E', mut: '#5D7540', grn: '#7FE08E', drd: '#3C5714', org: '#FF9850', on: '#F6FAE8', hi: '#E6EE6E' },
  { id: 'taman', nama: 'Taman Perumahan', adegan: 'taman', susun: 'condong', art: 'putih', bg: '#F1F3F6', bg2: '#DFE4EA', tx: '#161C26', tx2: '#4E596A', red: '#D01F26', amb: '#A83C00', mut: '#B3BDCA', grn: '#13713F', drd: '#2A3648', org: '#BE300E', on: '#FFFFFF', hi: '#161C26' },
  { id: 'paru', nama: 'X-ray Paru-paru', gelap: 1, adegan: 'paru', susun: 'atas', art: 'biru', bg: '#060C19', bg2: '#12233A', tx: '#EAF6FF', tx2: '#A2BBD0', red: '#FF5A44', amb: '#8FDCF5', mut: '#3E6684', grn: '#74E0B0', drd: '#17466B', org: '#FF9470', on: '#EAF6FF', hi: '#8FDCF5' },
  { id: 'ppe', nama: 'Petugas PPE', gelap: 1, adegan: 'ppe', susun: 'bawah', art: 'songket', bg: '#150B04', bg2: '#2E1C0C', tx: '#FFF4E2', tx2: '#D2B690', red: '#F2482C', amb: '#FFB637', mut: '#80602F', grn: '#86D59A', drd: '#74290C', org: '#FF8B45', on: '#FFF4E2', hi: '#FFB637' },
  { id: 'tikus', nama: 'Tikus Longkang', gelap: 1, adegan: 'tikus', susun: 'condong', art: 'hijau', bg: '#070B06', bg2: '#18220F', tx: '#F3F8EA', tx2: '#B0BF9C', red: '#F2402A', amb: '#BDE24C', mut: '#53693A', grn: '#74DC93', drd: '#6A1A10', org: '#FF8D4C', on: '#F9F5EA', hi: '#BDE24C' },
  { id: 'peta', nama: 'Peta 3D Segamat', adegan: 'peta', susun: 'atas', art: 'putih', bg: '#F4F7FA', bg2: '#DDE7EE', tx: '#0F1D2B', tx2: '#4A5D70', red: '#D5202B', amb: '#A73F00', mut: '#A9BECD', grn: '#0F7345', drd: '#8E1220', org: '#C1330F', on: '#FFFFFF', hi: '#0F1D2B' },
  { id: 'kota', nama: 'Kota Statistik', gelap: 1, adegan: 'kota', susun: 'bawah', art: 'ungu', bg: '#0B0818', bg2: '#1E1836', tx: '#F6F1FF', tx2: '#B5ABD0', red: '#FF4A54', amb: '#FFCB5E', mut: '#5D4F87', grn: '#70E0B2', drd: '#6B1E48', org: '#FF9166', on: '#FFF3EC', hi: '#FFCB5E' },
  // ---- Templat foto: gambar penuh pada muka depan, potongan foto pada halaman lain
  { id: 'fotofogging', nama: 'Fogging', gelap: 1, adegan: 'fotofogging', susun: 'penuh', corak: 'hijau', art: 'hijau', bg: '#07120F', bg2: '#14302A', tx: '#F2FBF7', tx2: '#A9C6BC', red: '#FF5440', amb: '#7FE3F5', mut: '#456C60', grn: '#6FE0A4', drd: '#0F4A55', org: '#FF9558', on: '#F2FBF7', hi: '#7FE3F5' },
  { id: 'fotogotong', nama: 'Gotong-royong', gelap: 1, adegan: 'fotogotong', susun: 'penuh', corak: 'biru', art: 'biru', bg: '#0A0F1C', bg2: '#1A2540', tx: '#F5F7FF', tx2: '#AEB9D2', red: '#F2404A', amb: '#FFD15C', mut: '#4C5E88', grn: '#74DDA4', drd: '#8C1524', org: '#FF945C', on: '#FFF6EC', hi: '#FFD15C' },
  { id: 'fotonyamuk', nama: 'Nyamuk Aedes', gelap: 1, adegan: 'fotonyamuk', susun: 'penuh', corak: 'jentik', art: 'hijau', bg: '#0A1205', bg2: '#1F3010', tx: '#F8FBEC', tx2: '#BECBA2', red: '#FF4B34', amb: '#D8F05A', mut: '#5C7638', grn: '#86E292', drd: '#7A1912', org: '#FF9A55', on: '#FFF7EA', hi: '#D8F05A' },
  { id: 'fotolarva', nama: 'Jentik-jentik Dalam Bekas', gelap: 1, adegan: 'fotolarva', susun: 'penuh', corak: 'jentik', art: 'songket', bg: '#13110A', bg2: '#302B18', tx: '#FBF8EC', tx2: '#CDC5A6', red: '#FF5538', amb: '#F2D35E', mut: '#766C40', grn: '#92DB90', drd: '#6E3A10', org: '#FF9C52', on: '#FFF8E8', hi: '#F2D35E' },
  { id: 'fotoperiksa', nama: 'Periksa Tempat Pembiakan', gelap: 1, adegan: 'fotoperiksa', susun: 'penuh', corak: 'biru', art: 'biru', bg: '#060F1C', bg2: '#132A48', tx: '#F0F7FF', tx2: '#A5BCD6', red: '#FF5147', amb: '#77CCFF', mut: '#3F638C', grn: '#6BE0B0', drd: '#12406F', org: '#FF9264', on: '#F0F7FF', hi: '#77CCFF' },
  { id: 'fotojiran', nama: 'Bersih Kejiranan', adegan: 'fotojiran', susun: 'penuh', corak: 'pudina', art: 'putih', bg: '#F3FAF3', bg2: '#DDEEDF', tx: '#10281A', tx2: '#46604F', red: '#CC1F25', amb: '#8F3E00', mut: '#ACC8B3', grn: '#0E6B38', drd: '#14532D', org: '#B9310E', on: '#FFFFFF', hi: '#10281A' },
];
// Gambar lalai setiap halaman bagi templat adegan
const SUDUT = { muka: '1', ancaman: '2', denggi: '3', lokaliti: '1m', zoonotik: '2m', ageili: '3m', wabak: '1', jadual: '2', notifikasi: '3m', belakang: '2m' };
export const gambarLalai = (t, id, seni) => t.adegan && SUDUT[id] ? `${t.adegan}-${SUDUT[id]}` : seni || null;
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

Object.assign(CORAK, {
  banjir(c, W, H) { const r = rawak(3); c.strokeStyle = 'rgba(150,190,220,.09)'; for (let i = 0; i < 260; i++) { const x = r() * W * 1.1, y = r() * H, l = 26 + r() * 60; c.lineWidth = 1 + r(); c.beginPath(); c.moveTo(x, y); c.lineTo(x - l * .22, y + l); c.stroke(); } for (let i = 0; i < 6; i++) { c.fillStyle = `rgba(70,120,160,${.05})`; c.beginPath(); c.moveTo(0, H); for (let x = 0; x <= W; x += 10) c.lineTo(x, H - 230 + i * 40 + Math.sin(x / 90 + i * 1.7) * 13); c.lineTo(W, H); c.fill(); } },
  darah(c, W, H) { const r = rawak(19); for (let i = 0; i < 40; i++) { const s = 24 + r() * 80; c.save(); c.translate(r() * W, r() * H); c.rotate(r() * 3); c.scale(1, .45 + r() * .5); c.strokeStyle = `rgba(230,60,45,${.06 + r() * .06})`; c.lineWidth = s * .3; c.beginPath(); c.arc(0, 0, s * .8, 0, 7); c.stroke(); c.fillStyle = 'rgba(150,20,20,.12)'; c.beginPath(); c.arc(0, 0, s * .7, 0, 7); c.fill(); c.restore(); } },
  makmal(c, W, H) { for (let i = 0; i * 25 < H; i++) { c.fillStyle = `rgba(20,80,110,${i % 5 ? .035 : .075})`; c.fillRect(0, i * 25, W, 1.4); if (i * 25 < W) c.fillRect(i * 25, 0, 1.4, H); } },
  jentik(c, W, H) { const r = rawak(23); for (let i = 0; i < 80; i++) { const x = r() * W, y = H - r() * r() * H, s = 4 + r() * r() * 46; c.strokeStyle = `rgba(214,232,120,${.05 + r() * .09})`; c.lineWidth = 2; c.beginPath(); c.arc(x, y, s, 0, 7); c.stroke(); c.beginPath(); c.arc(x, y, s * .7, 3.5, 4.4); c.stroke(); } },
  taman(c, W, H) { c.save(); c.translate(W / 2, H / 2); c.rotate(-.32); c.fillStyle = 'rgba(60,75,100,.05)'; for (let y = -1300; y < 1300; y += 150) for (let x = -1300; x < 1300; x += 92) { c.fillRect(x, y, 74, 52); c.fillRect(x, y + 60, 74, 52); } c.restore(); },
  paru(c, W, H) { c.fillStyle = 'rgba(143,220,245,.03)'; for (let y = 0; y < H; y += 7) c.fillRect(0, y, W, 2.2); c.strokeStyle = 'rgba(143,220,245,.16)'; c.lineWidth = 2.4; c.beginPath(); const y0 = H * .955; c.moveTo(0, y0); for (let x = 0; x < W; x += 206) for (const [a, b] of [[60, 0], [72, -12], [84, 0], [92, 12], [102, -78], [114, 34], [124, 0], [146, -18], [166, 0], [206, 0]]) c.lineTo(x + a, y0 + b); c.stroke(); },
  ppe(c, W, H) { const g = c.createRadialGradient(W * .5, H, 0, W * .5, H, 900); g.addColorStop(0, 'rgba(255,150,30,.17)'); g.addColorStop(1, 'rgba(255,150,30,0)'); c.fillStyle = g; c.fillRect(0, 0, W, H); c.save(); c.translate(W * .5, H * .62); c.fillStyle = 'rgba(255,182,55,.035)'; for (let k = 0; k < 3; k++) { c.rotate(Math.PI * 2 / 3); c.beginPath(); c.arc(0, -250, 210, 0, 7); c.arc(0, -300, 175, 0, 7, true); c.fill('evenodd'); } c.restore(); },
  tikus(c, W, H) { c.strokeStyle = 'rgba(160,190,110,.075)'; c.lineWidth = 3; for (let j = 0; j * 58 < H; j++) { c.beginPath(); c.moveTo(0, j * 58); c.lineTo(W, j * 58); c.stroke(); for (let x = j & 1 ? 0 : 66; x < W; x += 132) { c.beginPath(); c.moveTo(x, j * 58); c.lineTo(x, j * 58 + 58); c.stroke(); } } },
  peta(c, W, H) { c.strokeStyle = 'rgba(40,80,115,.085)'; c.lineWidth = 2; for (const [X, Y, f] of [[.1, .92, 1], [.95, .35, 2]]) for (let i = 1; i < 13; i++) { c.beginPath(); for (let a = 0; a <= 6.3; a += .05) { const r = i * 40 * (1 + .16 * Math.sin(2 * a + f + i * .2) + .08 * Math.sin(5 * a + f)); c[a ? 'lineTo' : 'moveTo'](W * X + r * Math.cos(a), H * Y + r * Math.sin(a)); } c.stroke(); } },
  kota(c, W, H) { const r = rawak(31); for (let i = 0; i < 150; i++) { c.fillStyle = `rgba(255,255,255,${r() * .2})`; c.fillRect(r() * W, r() * H * .7, 2.5, 2.5); } for (let l = 0; l < 2; l++) for (let x = 0; x < W; x += 44) { const h = 40 + r() * (170 - l * 60); c.fillStyle = l ? 'rgba(120,90,190,.13)' : 'rgba(120,90,190,.09)'; c.fillRect(x, H - h, 42, h); } },
});

// ---------- Komposit imej latar satu halaman ----------
const imejCache = new Map();
export const GANTI = {}; // logo dan kod QR yang dipilih pengguna (disimpan dalam peranti)
export const pasangImej = o => { for (const [k, v] of Object.entries(o || {})) { GANTI[k] = v; imejCache.delete(k); TIADA.delete(k); } };
export function muatImej(url) {
  if (!imejCache.has(url)) imejCache.set(url, new Promise((ok, no) => { const i = new Image(); i.onload = () => ok(i); i.onerror = () => { imejCache.delete(url); no(new Error('Imej gagal dimuat: ' + url.slice(0, 60))); }; i.src = GANTI[url] || url; }));
  return imejCache.get(url);
}
// Imej logo/QR/senarai adalah pilihan: jika fail tiada dalam folder img, ia ditinggalkan sahaja
export const TIADA = new Set();
export const semakImej = () => Promise.all(['kkm.png', 'membantu.png', 'rakan.png', 'qr-fb.png', 'qr-tiktok.png', 'notifikasi.jpg'].map(n => muatImej('img/' + n).catch(() => TIADA.add('img/' + n))));
export const semakFoto = () => Promise.all(FOTO.map(f => muatImej(f.u).then(() => TIADA.delete(f.u)).catch(() => TIADA.add(f.u))));
export const adaFoto = k => !k?.startsWith('foto') || !TIADA.has(urlFoto(k));
const kanvas = (w, h) => { const c = document.createElement('canvas'); c.width = w; c.height = h; return c; };
const latarCache = new Map();
export const kunciSeni = s => !s ? '-' : s.length > 40 ? s.length + s.slice(-60) : pecah(s)?.data ? s + versiData : s;
// mod: null (corak sahaja) | 'muka' (ilustrasi penuh di atas) | 'jalur' (ilustrasi kanan atas) | 'poster'
export function latar(t, mod, seni, skala = 150) {
  const k = [t.id, mod, kunciSeni(seni), skala].join('|');
  if (!latarCache.has(k)) { if (latarCache.size > 70) latarCache.delete(latarCache.keys().next().value); latarCache.set(k, bina(t, mod, seni, skala)); }
  return latarCache.get(k);
}
async function bina(t, mod, seni, skala) {
  const W = Math.round(MW * skala), H = Math.round(MH * skala), K = kanvas(W, H), c = K.getContext('2d');
  c.fillStyle = t.bg; c.fillRect(0, 0, W, H);
  c.save(); c.scale(skala / 150, skala / 150); CORAK[t.corak || t.id](c, MW * 150, MH * 150, t); c.restore();
  const org = /^[a-z]+$/.test(seni || '');
  if (mod && seni && org && !t.adegan && !mod.startsWith('kepala')) {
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
  else if (mod && seni) await gambar(c, W, H, t, mod, seni, org);
  return K.toDataURL('image/jpeg', .88);
}

// Terang purata gambar sendiri (untuk pilih cara adun)
const terang = im => { const k = kanvas(24, 24), c = k.getContext('2d', { willReadFrequently: true }); c.drawImage(im, 0, 0, 24, 24); const d = c.getImageData(0, 0, 24, 24).data; let s = 0; for (let i = 0; i < d.length; i += 4) s += d[i] * .3 + d[i + 1] * .59 + d[i + 2] * .11; return s / 576; };
// mod: 'muka' (ikut t.susun) | 'poster' | 'kepala:<tinggi inci>' | 'jalur' (= kepala)
async function gambar(c, W, H, t, mod, seni, org) {
  const P = pecah(seni), u = W / MW; let im, gelap; if (P?.foto && !(await muatImej(urlFoto(P.nama)).catch(() => null))) return;
  if (P?.data) { im = lukisData(P.nama, P.sudut, P.cermin, t, 1300, mod === 'muka'); gelap = P.nama === 'kota' ? 1 : t.gelap; } else { im = await muatImej(P?.foto ? urlFoto(P.nama) : P ? `seni/${P.nama}-${P.sudut}.webp` : org ? `seni/${t.art}-${seni}.webp` : seni); gelap = P?.foto ? t.gelap : P ? P.gelap : org ? t.gelap : terang(im) < 118; }
  const L = kanvas(W, H), l = L.getContext('2d'), iw = im.width, ih = im.height, muka = mod === 'muka', sus = muka ? t.susun || 'bawah' : null;
  const [x, y, w, h] = (muka ? { penuh: [0, 0, MW, MH], bawah: [0, 0, MW, 7.1], atas: [0, 4.55, MW, 5.5], bulat: [2.3, 1.62, 5.5, 5.5], condong: [0, 1.5, MW, 5.8] }[sus] : mod === 'poster' ? [0, 0, MW, 5.9] : [1.75, 0, MW - 1.75, +(mod.split(':')[1] || 3.6)]).map(v => v * u);
  l.save(); if (sus === 'bulat') { l.beginPath(); l.arc(x + w / 2, y + h / 2, w / 2, 0, 7); l.clip(); } else if (sus === 'condong') { l.beginPath(); l.moveTo(0, y + .95 * u); l.lineTo(W, y); l.lineTo(W, y + h - 1.35 * u); l.lineTo(0, y + h - .55 * u); l.clip(); } else { l.beginPath(); l.rect(x, y, w, h); l.clip(); }
  const s = Math.max(w / iw, h / ih), dw = iw * s, dh = ih * s; if (t.kelabu) l.filter = 'grayscale(1) contrast(1.1)'; const fk = P?.foto ? P.f[P.sudut - 1] : null; if (P?.cermin && !P.data && !fk) { l.translate(2 * x + w, 0); l.scale(-1, 1); } if (fk) { const z = sus === 'penuh' ? 1 : fk[2] || 1, a = dw * z, b = dh * z, j = (p, q, r, f) => Math.min(p, Math.max(p + q - r, p + q / 2 - f * r)); l.drawImage(im, j(x, w, a, fk[0]), sus === 'penuh' ? y - (P.naik || 0) * h : j(y, h, b, fk[1]), a, b); } else l.drawImage(im, x + (w - dw) / 2, y + (h - dh) * (P ? .55 : .5), dw, dh); l.restore();
  if (!!gelap !== !!t.gelap && !(P?.data && P.nama === 'peta')) { l.globalCompositeOperation = 'source-atop'; l.fillStyle = rgba(t.bg, t.gelap ? .42 : .22); l.fillRect(0, 0, W, H); }
  l.globalCompositeOperation = 'destination-out'; const pudar = (x0, y0, x1, y1, z) => { const q = l.createLinearGradient(x0, y0, x1, y1); z.forEach(([p, a]) => q.addColorStop(p, `rgba(0,0,0,${a})`)); l.fillStyle = q; l.fillRect(0, 0, W, H); };
  if (sus === 'penuh') { const g = t.gelap; pudar(0, 0, 0, 1.9 * u, [[0, g ? .8 : .9], [.6, g ? .62 : .78], [1, 0]]); pudar(0, 4.7 * u, 0, 8.4 * u, [[0, 0], [.48, g ? .68 : .8], [1, P?.naik ? 1 : g ? .94 : .96]]); } else if (sus === 'bawah') { pudar(0, 0, 0, 1.75 * u, [[0, .72], [.55, .5], [1, 0]]); pudar(0, y, 0, y + h, [[.6, 0], [.86, .78], [1, 1]]); } else if (sus === 'atas') pudar(0, y, 0, y + h, [[0, 1], [.2, 0], [.88, 0], [1, .8]]);
  else if (sus) pudar(0, 5.3 * u, 0, 6.9 * u, [[0, 0], [.7, .72], [1, .9]]);
  else if (mod === 'poster') { pudar(0, 0, 0, 1.2 * u, [[0, .5], [1, 0]]); pudar(0, y, 0, y + h, [[.58, 0], [.88, .82], [1, 1]]); }
  else { const g = t.gelap; pudar(0, 0, 0, .95 * u, [[0, g ? .62 : .8], [.55, g ? .5 : .68], [1, 0]]); pudar(x, 0, x + w, 0, g ? [[0, 1], [.2, .72], [.5, .12], [1, 0]] : [[0, 1], [.35, .84], [.62, .12], [1, 0]]); pudar(0, 0, 0, h, [[.55, 0], [1, 1]]); }
  c.globalCompositeOperation = t.gelap || gelap || P?.data || P?.foto ? 'source-over' : 'multiply'; c.drawImage(L, 0, 0); c.globalCompositeOperation = 'source-over';
  if (sus === 'bulat') { c.strokeStyle = t.amb; c.lineWidth = .045 * u; c.beginPath(); c.arc(x + w / 2, y + h / 2, w / 2 + .1 * u, 2.6, 6.9); c.stroke(); c.lineWidth = .012 * u; c.beginPath(); c.arc(x + w / 2, y + h / 2, w / 2 + .22 * u, 3.1, 5.9); c.stroke(); }
  if (sus === 'condong') { c.fillStyle = t.red; c.beginPath(); c.moveTo(0, y + .8 * u); c.lineTo(W, y - .15 * u); c.lineTo(W, y - .03 * u); c.lineTo(0, y + .95 * u); c.fill(); }
}
