import { TEMA, cariTema, semakImej } from './tema.js';
import { ADEGAN, lukisData } from './adegan.js';
import { muatFon, keKanvas, kePDF } from './lukis.js';
import { binaBuletin } from './halaman.js';
import { bina, kemasSejarah, kemasMukim, julatPenuh, RINGKAS, den, pbj } from './model.js';
import { INFO, TOPIK, topikDari } from './poster.js';
import { ambil, simpan, padamSemua, dariApp } from './stor.js';
const $ = s => document.querySelector(s), $$ = s => [...document.querySelectorAll(s)];
const esc = s => String(s ?? '').replace(/[&<>"']/g, c => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&#39;' }[c]));
const TET = { namaPendek: 'Segamat Weekly Epidemiological Review', nama1: 'Segamat District Weekly', nama2: 'Epidemiological Review', pejabat: 'Pejabat Kesihatan Daerah Segamat, Unit Survelan', unit: 'Unit Survelan, Pejabat Kesihatan Daerah Segamat', telefon: '07-931 3355', telCDC: '07-931 3357 (samb. 209)', emel: 'cdc_pkdsgt@moh.gov.my', web: 'jknjohor.moh.gov.my/pkdsegamat/', alamat: 'Unit Survelan, PKD Segamat\nJalan Gudang Ubat, 85000 Segamat, Johor',
  penasihat: 'Dr Mohd Ridzuan Bin Mohd Lutpi | Pegawai Kesihatan Daerah', jk: 'Lt. Kol. Bersekutu (PA) Dr. Mohd Khairul Anwar Bin Kamdi | Pegawai Epidemiologi\nDr Mohd Syaiful Bin Mohd Aris | Pegawai Perubatan Epidemiologi\nDr Nurul Arliya Shahidah Binti Abd Kadir | Pegawai Perubatan\nDr. Muhammad Hasif Bin Badrulhisham | Pegawai Perubatan\nPn. Suraya Binti Sulaiman | Pen. Peg. Kes. Persekitaran Kanan', editor: 'En. Mohd Fadzly Bin Zainuddin (Ketua)\nEn. Ruhaizan Bin Ruwandi\nPn Shahiza Azida Binti Abd Wahab\nEn. Iskandar Zulkarnain Bin Abu Bakar\nEn. Faide Bin Dezon\nEn Mohd Azlan Bin Sam', qr: true, sorok: [] };
const Z = { tema: 'merah', tab: 'buletin', ov: {}, gambar: {}, poster: { bil: 2, auto: true, p: [{ jenis: 'hero', topik: 'denggi' }, { jenis: 'tindakan', topik: 'denggi' }] } };
let asas, geo, G, M, tet, sejarah, mukimSejarah = {}, B, pilih = null, tunggu = {}, versi = 0, muatTurun = null;
const kunciME = () => `${M.tahun}-${M.me}`, toast = t => { const e = $('#toast'); e.textContent = t; e.classList.add('ada'); clearTimeout(toast.t); toast.t = setTimeout(() => e.classList.remove('ada'), 3200); };
const bungkus = o => { try { return structuredClone(o); } catch { return JSON.parse(JSON.stringify(o)); } };
const simpanZ = () => simpan('z', { tema: Z.tema, ov: Z.ov, gambar: Z.gambar, poster: Z.poster });

async function mula() {
  const j = u => fetch(u).then(r => r.json()); let ad; [asas, geo, G, ad] = await Promise.all([j('data/asas-buletin.json'), j('data/mukim.json'), j('data/lokaliti.json'), j('data/asas.json'), muatFon(), semakImej()]); asas.asasDenggi = ad;
  const z = await ambil('z'); if (z) Object.assign(Z, z); tet = { ...TET, paras: asas.paras, wabak: asas.wabak, ...(await ambil('tet') || {}) }; sejarah = await ambil('sejarah') || bungkus(asas.mingguan); mukimSejarah = await ambil('mukimSejarah') || {}; M = await ambil('M') || bungkus(asas.contoh);
  window.claude?.use?.('downloads').then(d => muatTurun = d).catch(() => {});
  ikat(); tab(Z.tab); await bangun(); if ('serviceWorker' in navigator && isSecureContext && !window.claude) navigator.serviceWorker.register('sw.js').catch(() => {});
}
function posterSah() { const t = Z.poster; const top = B?.anc?.map(a => topikDari(a.id)).find(Boolean) || topikDari('denggi'); return t.p.slice(0, t.bil).map(p => ({ ...p, topik: t.auto ? top : p.topik })); }
const bahan = (t, p) => ({ M, t, tet, ov: Z.ov[kunciME()] || {}, asas, sejarah, geo, gambar: Z.gambar, poster: p });
async function bina1(t) { let b = await binaBuletin({ ...bahan(t, []) }); B = { ...B, anc: b.anc }; return binaBuletin(bahan(t, posterSah())); }
async function bangun() {
  const v = ++versi; const b = await bina1(cariTema(Z.tema)); if (v !== versi) return; B = b; M.wk = undefined;
  $('#status').textContent = `${M.contoh ? 'Contoh: ' : ''}ME ${M.me}/${M.tahun} · ${julatPenuh(M.tahun, M.me)}`;
  const m = $('#hal'); m.innerHTML = B.hal.map((h, i) => `<figure class="hal" data-id="${h.id}"${pilih === h.id ? ' data-pilih' : ''}><button type="button" data-buka="${h.id}" aria-label="Sunting ${esc(h.nama)}"><canvas></canvas></button><figcaption><span>${i + 1}. ${esc(h.nama)}</span><button type="button" data-besar="${h.id}">Besarkan</button></figcaption></figure>`).join('');
  mata.disconnect(); $$('.hal').forEach(e => mata.observe(e)); panel();
}
const barisan = []; let kerja = false;
const mata = new IntersectionObserver(E => E.forEach(e => { if (e.isIntersecting) { mata.unobserve(e.target); barisan.push([versi, e.target]); giliran(); } }), { rootMargin: '500px' });
async function giliran() { if (kerja) return; kerja = true; while (barisan.length) { const [v, e] = barisan.shift(); if (v !== versi) continue; const h = B.hal.find(x => x.id === e.dataset.id); if (h) try { await keKanvas(h, e.querySelector('canvas'), Math.min(1100, Math.max(420, e.clientWidth * Math.min(2, devicePixelRatio || 1))), 110); } catch (x) { console.error(x); } await new Promise(r => setTimeout(r)); } kerja = false; }

function tab(t) { Z.tab = t; document.body.dataset.tab = t; $$('nav button').forEach(b => b.dataset.tab === t ? b.setAttribute('aria-current', 'page') : b.removeAttribute('aria-current')); ['latar', 'poster', 'data', 'tetapan', 'sunting'].forEach(x => $('#t-' + x).hidden = x !== t); $('#badan').classList.toggle('penuh', t === 'buletin'); panel(); }
function panel() { ({ latar: pLatar, poster: pPoster, data: pData, tetapan: pTetapan, sunting: pSunting }[Z.tab] || (() => {}))(); }

// ---------- Latar ----------
let kunciTema = '';
async function pLatar() {
  const k = kunciME() + M.dijana + JSON.stringify(Z.ov[kunciME()] || {}), e = $('#senarai-tema');
  if (k === kunciTema && e.children.length) { $$('.tema').forEach(b => b.setAttribute('aria-pressed', b.dataset.tema === Z.tema)); return; } kunciTema = k;
  const kad = t => `<button type="button" class="tema" data-tema="${t.id}" aria-pressed="${t.id === Z.tema}"><canvas></canvas>${esc(t.nama)}</button>`, A = TEMA.filter(t => t.adegan), O = TEMA.filter(t => !t.adegan);
  e.innerHTML = `<h3>Bergambar: setiap halaman ada gambar</h3>${A.map(kad).join('')}<h3>Organisma 3D: tukar warna dan corak</h3>${O.map(kad).join('')}`;
  for (const t of [...A, ...O]) { if (kunciTema !== k) return; const h = (await binaBuletin({ ...bahan(t, []), gambar: {}, tet: { ...tet, sorok: [] } })).hal[0]; await keKanvas(h, $(`[data-tema="${t.id}"] canvas`), 280, 50); await new Promise(r => setTimeout(r)); }
}
// ---------- Poster ----------
function pPoster() {
  const P = Z.poster, S = posterSah(), op = (l, s) => l.map(([a, b]) => `<option value="${a}"${a === s ? ' selected' : ''}>${esc(b)}</option>`).join('');
  $('#t-poster').innerHTML = `<h2>Poster dan hebahan</h2><p class="ket">1 atau 2 halaman mengenai isu semasa. Klik poster untuk menyunting teksnya.</p>
  <label for="p-bil">Bilangan halaman poster</label><select id="p-bil">${op([[0, 'Tiada'], [1, '1 halaman'], [2, '2 halaman']], P.bil)}</select>
  <label class="semak" style="margin-top:12px"><input type="checkbox" id="p-auto"${P.auto ? ' checked' : ''}> Pilih topik automatik daripada data</label>${P.auto ? `<p class="ket">Topik minggu ini: <b>${esc(INFO[S[0]?.topik || 'denggi'].nama)}</b>, isu paling membimbangkan dalam ME ${M.me}.</p>` : ''}
  ${P.p.slice(0, P.bil).map((p, i) => `<h3>Poster ${i + 1}</h3><label for="p-j${i}">Jenis</label><select id="p-j${i}" data-pj="${i}">${op([['hero', 'Amaran: tanda dan bahaya'], ['tindakan', 'Pencegahan: 4 langkah'], ['imej', 'Imej atau poster sendiri']], p.jenis)}</select>${p.jenis === 'imej' ? `<label class="pilih" style="margin-top:12px">${p.imej ? 'Tukar imej' : 'Pilih imej poster'}<small>JPG atau PNG, contohnya infografik KKM</small><input type="file" accept="image/*" data-pi="${i}" hidden></label>` : P.auto ? '' : `<label for="p-t${i}">Topik</label><select id="p-t${i}" data-pt="${i}">${op(TOPIK.map(t => [t, INFO[t].nama]), p.topik)}</select>`}<div class="baris"><button type="button" class="kedua" data-pg="poster${i + 1}">Kongsi poster ini sebagai gambar</button></div>`).join('')}
  <p class="nota">Semak mesej kesihatan dengan garis panduan KKM semasa sebelum diedarkan.</p>`;
}
// ---------- Data ----------
const SLOT = [['edengue', 'eDengue', 'Line listing Kes Daftar'], ['epid', 'Epid 203', 'Notifikasi mingguan dan senarai kes'], ['melio', 'Reten melioidosis', ''], ['age', 'AGE / URTI / ILI', 'Laporan klinik kesihatan'], ['mers', 'PUI MERS-CoV', '']];
function pData(mesej = '') {
  const n = SLOT.filter(s => tunggu[s[0]]).length;
  $('#t-data').innerHTML = `<h2>Kemas kini mingguan</h2><p class="ket">Masukkan 5 fail yang sama seperti app Denggi dan app PBJ. Fail dibaca dalam peranti ini sahaja dan tidak dihantar ke mana-mana.</p>
  <label class="pilih">Pilih semua fail serentak<small>.xlsx (atau .csv untuk eDengue)</small><input type="file" id="f-data" multiple accept=".xlsx,.csv" hidden></label>
  <ul class="slot">${SLOT.map(([k, a, b]) => `<li><span><b>${a}</b><small>${esc(tunggu[k]?.nama || b)}</small></span>${tunggu[k] ? `<span class="ok">ME ${tunggu[k].me ?? '–'}</span>` : '<span class="x">belum ada</span>'}</li>`).join('')}</ul>
  ${mesej ? `<p class="nota">${esc(mesej)}</p>` : ''}
  <button type="button" class="utama" id="b-jana"${n === 5 ? '' : ' disabled'}>${n === 5 ? 'Jana buletin' : `Jana buletin (${n}/5 fail)`}</button>
  ${n > 0 && n < 5 && (tunggu.edengue || (tunggu.epid && tunggu.melio && tunggu.age && tunggu.mers)) ? '<button type="button" class="pautan" id="b-separa">Jana dengan fail yang ada sahaja</button>' : ''}
  <button type="button" class="kedua" id="b-app" style="margin-top:8px">Ambil daripada app Denggi dan app PBJ</button><p class="ket" style="margin-top:6px">Berfungsi jika kedua-dua app sudah dikemas kini dalam pelayar yang sama.</p>
  ${M.semak?.length ? `<h3>Semakan data ME ${M.me}</h3><ul class="isu">${M.semak.map(s => `<li class="${s.tahap}">${esc(s.teks)}</li>`).join('')}</ul>` : ''}
  <h3>Pindah ke telefon atau komputer lain</h3><p class="ket">Fail ini hanya mengandungi kiraan dan tetapan, tiada maklumat pesakit.</p><div class="dua"><button type="button" class="kedua" id="b-simpan">Simpan fail</button><label class="pilih" style="padding:9px;border-width:1.5px">Buka fail<input type="file" id="f-buka" accept=".json,application/json" hidden></label></div>`;
}
async function terima(files) {
  const ralat = [];
  for (const f of files) try {
    if (/\.xls$/i.test(f.name)) throw new Error('format .xls lama. Simpan semula sebagai .xlsx.');
    if (/\.csv$/i.test(f.name)) { const s = den.tukarBaris(den.bacaCSV(await f.arrayBuffer()), f.name); tunggu.edengue = { nama: f.name, d: s, me: s.meta.meTerkini }; continue; }
    const r = await window.readXlsxFile(f), h = r[0]?.data ? r : [{ sheet: 'Sheet1', data: r }], e = h.find(x => x.data.slice(0, 15).some(b => b.some(c => /^\s*kes no\s*$/i.test(String(c ?? '')))));
    if (e) { const s = den.tukarBaris(e.data, f.name); tunggu.edengue = { nama: f.name, d: s, me: s.meta.meTerkini }; continue; }
    const id = pbj.kenalFail(h); if (!id) throw new Error('jenis fail tidak dikenali.'); const d = pbj.bacaHelaian(id, h); tunggu[id] = { nama: f.name, d, me: d.me ?? (id === 'mers' ? tunggu.epid?.me : null) };
  } catch (x) { ralat.push(`${f.name}: ${x.message}`); }
  pData(ralat.join(' '));
}
async function jana(extra = {}) {
  const S = tunggu.edengue?.d || null, ada = ['epid', 'melio', 'age', 'mers'].every(k => tunggu[k]); let D = null;
  if (ada) D = pbj.jana(Object.fromEntries(['epid', 'melio', 'age', 'mers'].map(k => [k, tunggu[k].d])), G, extra.betul || {}, extra.sejarah || []);
  if (!S && !D) return; const A = S ? den.analisis(S, asas.asasDenggi) : null;
  sejarah = kemasSejarah(sejarah, { D, S }); M = bina({ D, S, A, asas, sejarah, mukimSejarah }); if (S) mukimSejarah = kemasMukim(mukimSejarah, S);
  await simpan('M', M); await simpan('sejarah', sejarah); await simpan('mukimSejarah', mukimSejarah); tunggu = {}; pilih = null; await bangun(); toast(`Buletin ME ${M.me}/${M.tahun} dijana`); if (!M.semak.some(s => s.tahap === 'awas')) tab('buletin'); else pData();
}
async function dariDua() {
  const s = await dariApp('denggi-segamat', 'semasa'), f = await dariApp('situasi-pbj-segamat', 'fail'); if (!s && !f) return pData('Tiada data app Denggi atau app PBJ dijumpai dalam pelayar ini. Muat naik fail di atas.');
  if (s) tunggu.edengue = { nama: 'daripada app Denggi', d: s, me: s.meta.meTerkini }; if (f) for (const k of ['epid', 'melio', 'age', 'mers']) if (f[k]) tunggu[k] = { nama: 'daripada app PBJ', d: f[k], me: f[k].me ?? f.epid?.me };
  if (s && f) return jana({ betul: await dariApp('situasi-pbj-segamat', 'betul') || {}, sejarah: await dariApp('situasi-pbj-segamat', 'sejarah') || [] }); pData(s ? 'Data app PBJ tiada. Tambah 4 fail PBJ.' : 'Data app Denggi tiada. Tambah fail eDengue.');
}
// ---------- Tetapan ----------
const MEDAN = [['namaPendek', 'Nama dalam kepala halaman'], ['nama1', 'Nama buletin, baris 1'], ['nama2', 'Nama buletin, baris 2'], ['pejabat', 'Pejabat'], ['unit', 'Unit'], ['telefon', 'Telefon'], ['telCDC', 'Telefon Unit CDC'], ['emel', 'E-mel'], ['web', 'Laman web'], ['alamat', 'Alamat', 2], ['penasihat', 'Penasihat (Nama | Jawatan)', 2], ['jk', 'Jawatankuasa (Nama | Jawatan)', 6], ['editor', 'Sidang editor', 6]];
function pTetapan() {
  const wb = (tet.wabak[M.tahun] || []).map(w => w.join(', ')).join('\n');
  $('#t-tetapan').innerHTML = `<h2>Tetapan</h2><h3>Halaman dalam buletin</h3>${B ? B.semua.filter(h => !/^poster/.test(h[0])).map(([i, n]) => `<label class="semak"><input type="checkbox" data-sorok="${i}"${tet.sorok.includes(i) ? '' : ' checked'}> ${esc(n)}</label>`).join('') : ''}
  <h3>Wabak ${M.tahun}</h3><label for="s-wabak">Satu baris setiap wabak: minggu, penyakit</label><textarea id="s-wabak" rows="5">${esc(wb)}</textarea>
  <h3>Paras mingguan</h3><p class="ket">Purata, amaran, tindakan. Nilai asal dianggar daripada carta buletin ME 50. Gantikan dengan paras rasmi anda.</p>${Object.entries(tet.paras).map(([k, p]) => `<label for="s-p-${k}">${RINGKAS[k]}</label><input id="s-p-${k}" data-paras="${k}" value="${p.mean}, ${p.alert}, ${p.action}">`).join('')}
  <h3>Angka mingguan</h3><p class="ket">AGE dan ILI bertambah satu minggu setiap kemas kini. Betulkan atau isi minggu yang tertinggal di sini.</p><div class="dua"><div><label for="s-sid">Penyakit</label><select id="s-sid">${['age', 'ili', 'hfmd', 'lepto', 'covid', 'measles'].map(k => `<option value="${k}">${RINGKAS[k]}</option>`).join('')}</select></div><div><label for="s-sth">Tahun</label><select id="s-sth"><option>${M.tahun}</option><option>${M.tahun - 1}</option></select></div></div><label for="s-siri">ME 1 dan seterusnya, dipisah koma</label><textarea id="s-siri" rows="5"></textarea>
  <h3>Maklumat buletin</h3>${MEDAN.map(([k, n, r]) => `<label for="s-${k}">${n}</label>${r ? `<textarea id="s-${k}" data-tet="${k}" rows="${r}">${esc(tet[k])}</textarea>` : `<input id="s-${k}" data-tet="${k}" value="${esc(tet[k])}">`}`).join('')}<label class="semak" style="margin-top:10px"><input type="checkbox" id="s-qr"${tet.qr ? ' checked' : ''}> Papar kod QR</label>
  <div class="baris"><button type="button" class="utama" id="b-tet">Simpan tetapan</button><button type="button" class="kedua" id="b-reset">Padam semua data dalam peranti ini</button></div>`; siri();
}
const siri = () => { $('#s-siri').value = (sejarah[$('#s-sth').value]?.[$('#s-sid').value] || []).map(v => v ?? '').join(', '); };
async function simpanTet() {
  $$('[data-tet]').forEach(e => tet[e.dataset.tet] = e.value.trim()); tet.qr = $('#s-qr').checked; tet.sorok = $$('[data-sorok]').filter(e => !e.checked).map(e => e.dataset.sorok);
  const pr = bungkus(tet.paras); for (const e of $$('[data-paras]')) { const v = e.value.split(/[,;]\s*/).map(Number); if (v.length !== 3 || v.some(n => !(n > 0)) || !(v[0] < v[1] && v[1] < v[2])) return toast(`Paras ${RINGKAS[e.dataset.paras]} perlu 3 nombor menaik`); pr[e.dataset.paras] = { mean: v[0], alert: v[1], action: v[2] }; } tet.paras = pr;
  tet.wabak = { ...tet.wabak, [M.tahun]: $('#s-wabak').value.split('\n').map(l => l.match(/^\s*(?:ME\s*)?(\d{1,2})\s*[,:\s]\s*(.+)$/i)).filter(m => m && +m[1] >= 1 && +m[1] <= 53).map(m => [+m[1], m[2].trim()]) };
  const t = $('#s-sth').value, s = $('#s-siri').value.trim(); (sejarah[t] ??= {})[$('#s-sid').value] = s ? s.split(',').slice(0, 53).map(x => x.trim() === '' || isNaN(+x) ? null : +x) : [];
  await simpan('tet', tet); await simpan('sejarah', sejarah); kunciTema = ''; await bangun(); toast('Tetapan disimpan');
}
// ---------- Sunting teks halaman ----------
function pSunting() {
  const h = B?.hal.find(x => x.id === pilih), e = $('#t-sunting'); if (!h) { e.innerHTML = ''; return; } const L = h.L.filter(o => o.id);
  e.innerHTML = `<h2>${esc(h.nama)}</h2>${L.length ? '<p class="ket">Ubah teks di bawah. Letak **dua bintang** untuk tebal berwarna. Saiz huruf mengecil sendiri supaya muat.</p>' : '<p class="ket">Halaman ini dijana terus daripada data dan tiada teks untuk disunting.</p>'}${L.map((o, i) => `<label for="e-${i}">Teks ${i + 1}</label><textarea id="e-${i}" data-ov="${o.id}" rows="${Math.min(6, o.teks.split('\n').length + Math.floor(o.teks.length / 42))}">${esc(o.teks)}</textarea>`).join('')}
  <div class="baris"><button type="button" class="kedua" data-pg="${h.id}">Kongsi halaman ini sebagai gambar</button>${L.some(o => o.teks !== o.asal) ? '<button type="button" class="kedua" id="b-asal">Pulihkan teks asal</button>' : ''}<button type="button" class="kedua" data-tab="buletin">Selesai</button></div>${h.bolehGambar ? pilihGambar(h) : ''}`;
  $$('#t-sunting canvas[data-kg]').forEach(k => { const [n, s] = k.dataset.kg.split('-'), g = lukisData(n, +s, false, cariTema(Z.tema), 320); k.width = 160; k.height = 120; const c = k.getContext('2d'); c.fillStyle = cariTema(Z.tema).bg; c.fillRect(0, 0, 160, 120); c.drawImage(g, 0, 0, 160, 120); });
}
// Galeri gambar latar bagi satu halaman
function pilihGambar(h) {
  const t = cariTema(Z.tema), kini = Z.gambar[h.id], b = (v, isi, n) => `<button type="button" class="gb" data-gb="${v}" aria-pressed="${(kini ?? '') === v}" title="${esc(n)}">${isi}<span>${esc(n)}</span></button>`, S = Object.entries(ADEGAN).filter(([, a]) => !a.data).map(([k]) => k);
  return `<h3>Gambar latar halaman ini</h3><p class="ket">Pilih gambar lain, atau guna gambar anda sendiri. Teks kekal boleh dibaca kerana gambar dipudarkan di belakangnya.</p>
  <label class="pilih">${kini?.startsWith('data:') ? 'Tukar gambar sendiri' : 'Guna gambar sendiri'}<small>JPG atau PNG. Disimpan dalam peranti ini sahaja.</small><input type="file" accept="image/*" id="f-gambar" hidden></label>
  <div class="galeri">${b('', '<i>Asal</i>', 'Asal templat')}${b('tiada', '<i>Tiada</i>', 'Corak sahaja')}${S.flatMap((k, r) => [1, 2, 3].map(s => b(`${k}-${s}`, `<i class="kecil" style="background-position:${(s - 1) * 50}% ${r / 7 * 100}%"></i>`, `${ADEGAN[k].n} ${s}`))).join('')}${['peta', 'kota'].flatMap(k => [1, 2, 3].map(s => b(`${k}-${s}`, `<canvas data-kg="${k}-${s}"></canvas>`, `${ADEGAN[k].n} ${s}`))).join('')}${[['nyamuk', 'Nyamuk'], ['bakteria', 'Bakteria'], ['lepto', 'Leptospira'], ['virus', 'Virus']].map(([k, n]) => b(k, `<img src="seni/${t.art}-${k}.webp" alt="" loading="lazy">`, n)).join('')}</div>`;
}
async function tukarGambar(id, v) { if (v) Z.gambar[id] = v; else delete Z.gambar[id]; await simpanZ(); await bangun(); }
let tundaan; function tulis(id, v) { const k = kunciME(), h = B.hal.find(x => x.id === pilih), o = h?.L.find(z => z.id === id), O = Z.ov[k] ??= {}; if (o && v === o.asal) delete O[id]; else O[id] = v; clearTimeout(tundaan); tundaan = setTimeout(async () => { await simpanZ(); const ids = B.hal.map(x => x.id).join(), b = await bina1(cariTema(Z.tema)); if (b.hal.map(x => x.id).join() !== ids) return bangun(); B = b; const e = $(`.hal[data-id="${pilih}"] canvas`), hh = B.hal.find(x => x.id === pilih); if (e && hh) keKanvas(hh, e, Math.max(420, e.clientWidth * Math.min(2, devicePixelRatio)), 110); }, 350); }

// ---------- Eksport ----------
const skrip = (u, g) => window[g] ? Promise.resolve() : new Promise((ok, no) => { const s = document.createElement('script'); s.src = u; s.onload = ok; s.onerror = () => no(new Error('Modul eksport gagal dimuat.')); document.head.append(s); });
const nama = x => `Buletin_Epid_ME${String(M.me).padStart(2, '0')}_${M.tahun}${x}`;
async function eksport(j, id) {
  const d = $('#dlg'); d.className = ''; d.innerHTML = `<h2>Menyediakan fail…</h2><p id="d-t" class="ket">Halaman 1</p><progress id="d-p" max="1" value="0"></progress>`; d.showModal();
  const maju = (a, b) => { const t = $('#d-t'), p = $('#d-p'); if (t) { t.textContent = `Halaman ${a} daripada ${b}`; p.max = b; p.value = a; } };
  try {
    let blob, n; const t = cariTema(Z.tema), H = B.hal;
    if (j === 'pdf') { await skrip('lib/jspdf.umd.min.js', 'jspdf'); blob = await kePDF(H, nama(''), maju); n = nama('.pdf'); }
    else if (j === 'ppt') { await skrip('lib/pptxgen.bundle.js', 'PptxGenJS'); const { kePPTX } = await import('./pptx.js'); blob = await kePPTX(H, t, nama(''), maju); n = nama('.pptx'); }
    else { const h = H.find(x => x.id === id) || H[0], K = document.createElement('canvas'); await keKanvas(h, K, 1654, 200); blob = await new Promise(r => K.toBlob(r, 'image/jpeg', .92)); n = nama(`_${h.id}.jpg`); }
    sedia(blob, n);
  } catch (e) { console.error(e); d.innerHTML = `<h2>Fail tidak dapat dijana</h2><p>${esc(e.message)}</p><button type="button" class="kedua" data-tutup>Tutup</button>`; }
}
function sedia(blob, n) { // butang baharu supaya telefon membenarkan kongsi
  const d = $('#dlg'), f = new File([blob], n, { type: blob.type || 'application/octet-stream' }); let bk = false; try { bk = !muatTurun && navigator.canShare?.({ files: [f] }); } catch {}
  d.innerHTML = `<h2>Fail sedia</h2><p class="ket">${esc(n)} · ${blob.size > 1e6 ? (blob.size / 1e6).toFixed(1) + ' MB' : Math.max(1, Math.round(blob.size / 1e3)) + ' KB'}</p>${bk ? '<button type="button" class="utama" id="d-k">Kongsi (WhatsApp, e-mel, Fail)</button>' : ''}<button type="button" class="${bk ? 'kedua' : 'utama'}" id="d-m">Muat turun</button><button type="button" class="kedua" data-tutup>Tutup</button>`; if (!d.open) d.showModal();
  $('#d-k')?.addEventListener('click', () => navigator.share({ files: [f], title: n }).catch(e => e.name !== 'AbortError' && toast('Perkongsian tidak berjaya. Cuba muat turun.')));
  $('#d-m').addEventListener('click', async () => { try { if (muatTurun) await muatTurun.save({ filename: n, data: blob }); else { const u = URL.createObjectURL(blob), a = document.createElement('a'); a.href = u; a.download = n; document.body.append(a); a.click(); a.remove(); setTimeout(() => URL.revokeObjectURL(u), 60000); } } catch { toast('Muat turun dibatalkan'); } });
}
async function besar(id) { const d = $('#dlg'), h = B.hal.find(x => x.id === id), K = document.createElement('canvas'); await keKanvas(h, K, 1400, 170); d.className = 'lebar'; d.innerHTML = '<div class="dua" style="margin-bottom:12px"><button type="button" class="kedua" data-tutup>Tutup</button><button type="button" class="utama" data-pg="' + id + '" style="margin-top:8px">Kongsi gambar</button></div>'; K.className = 'besar'; K.style.width = '100%'; d.append(K); d.showModal(); }

function ikat() {
  document.addEventListener('click', async e => { const b = e.target.closest('button'); if (!b) return; const d = b.dataset;
    if (d.tab) { if (d.tab === 'buletin') { pilih = null; $$('.hal').forEach(x => x.removeAttribute('data-pilih')); } tab(d.tab); }
    else if ('gb' in d) tukarGambar(pilih, d.gb);
    else if (d.tema) { Z.tema = d.tema; for (const k of Object.keys(Z.gambar)) if (!Z.gambar[k].startsWith('data:')) delete Z.gambar[k]; // gambar sendiri dikekalkan
      await simpanZ(); pLatar(); await bangun(); }
    else if (d.buka) { pilih = d.buka; $$('.hal').forEach(x => x.toggleAttribute('data-pilih', x.dataset.id === pilih)); tab('sunting'); if (innerWidth < 900) scrollTo({ top: 0, behavior: 'smooth' }); }
    else if (d.besar) besar(d.besar); else if ('tutup' in d) $('#dlg').close(); else if (d.pg) { $('#dlg').open && $('#dlg').close(); eksport('jpg', d.pg); }
    else ({ 'b-ppt': () => eksport('ppt'), 'b-pdf': () => eksport('pdf'), 'b-jpg': () => eksport('jpg', pilih), 'b-jana': () => jana(), 'b-separa': () => jana(), 'b-app': dariDua, 'b-tet': simpanTet, 'b-asal': async () => { const o = Z.ov[kunciME()] || {}; B.hal.find(x => x.id === pilih).L.forEach(q => q.id && delete o[q.id]); await simpanZ(); bangun(); },
      'b-simpan': () => sedia(new Blob([JSON.stringify({ jenis: 'buletin-epid', v: 1, M: { ...M, wk: undefined }, sejarah, mukimSejarah, tet, z: { tema: Z.tema, ov: Z.ov, gambar: Z.gambar, poster: Z.poster } })], { type: 'application/json' }), nama('_data.json')),
      'b-reset': async () => { if (b.dataset.pasti) { await padamSemua(); location.reload(); } else { b.dataset.pasti = 1; b.textContent = 'Tekan sekali lagi untuk padam'; } } }[b.id] || (() => {}))(); });
  document.addEventListener('change', async e => { const t = e.target, d = t.dataset; try {
    if (t.id === 'f-data') { const f = [...t.files]; toast('Membaca fail…'); await terima(f); }
    else if (t.id === 'f-buka') { const j = JSON.parse(await t.files[0].text()); if (j.jenis !== 'buletin-epid' || !j.M?.p) throw new Error('Ini bukan fail data buletin.'); M = j.M; sejarah = j.sejarah; mukimSejarah = j.mukimSejarah || {}; tet = { ...tet, ...j.tet }; Object.assign(Z, j.z); for (const [k, v] of Object.entries({ M, sejarah, mukimSejarah, tet })) await simpan(k, v); await simpanZ(); await bangun(); toast('Data dibuka'); }
    else if (t.id === 'p-bil') { Z.poster.bil = +t.value; await simpanZ(); bangun(); } else if (t.id === 'p-auto') { if (!t.checked) posterSah().forEach((p, i) => Z.poster.p[i].topik = p.topik); Z.poster.auto = t.checked; await buangOvPoster(); bangun(); }
    else if (d.pj) { Z.poster.p[d.pj].jenis = t.value; await buangOvPoster(); bangun(); } else if (d.pt) { Z.poster.p[d.pt].topik = t.value; await buangOvPoster(); bangun(); }
    else if (t.id === 'f-gambar') { const im = await createImageBitmap(t.files[0]), s = Math.min(1, 1600 / Math.max(im.width, im.height)), K = document.createElement('canvas'); K.width = Math.round(im.width * s); K.height = Math.round(im.height * s); const c = K.getContext('2d'); c.fillStyle = '#fff'; c.fillRect(0, 0, K.width, K.height); c.drawImage(im, 0, 0, K.width, K.height); await tukarGambar(pilih, K.toDataURL('image/jpeg', .86)); toast('Gambar anda digunakan pada halaman ini'); }
    else if (d.pi) { const im = await createImageBitmap(t.files[0]), s = Math.min(1, 2000 / Math.max(im.width, im.height)), K = document.createElement('canvas'); K.width = im.width * s; K.height = im.height * s; const c = K.getContext('2d'); c.fillStyle = '#fff'; c.fillRect(0, 0, K.width, K.height); c.drawImage(im, 0, 0, K.width, K.height); Object.assign(Z.poster.p[d.pi], { imej: K.toDataURL('image/jpeg', .9), w: K.width, h: K.height }); await simpanZ(); bangun(); }
    else if (t.id === 's-sid' || t.id === 's-sth') siri(); } catch (x) { toast(x.message); } });
  document.addEventListener('input', e => e.target.dataset.ov && tulis(e.target.dataset.ov, e.target.value));
  addEventListener('dragover', e => e.preventDefault()); addEventListener('drop', e => { e.preventDefault(); if (e.dataTransfer.files.length) { tab('data'); terima([...e.dataTransfer.files]); } });
}
async function buangOvPoster() { const o = Z.ov[kunciME()]; if (o) for (const k of Object.keys(o)) if (/^poster/.test(k)) delete o[k]; await simpanZ(); }
window.__app = { get B() { return B; }, get M() { return M; }, eksport, Z };
mula().catch(e => { console.error(e); $('#status').textContent = 'Gagal dimuatkan: ' + e.message; });
