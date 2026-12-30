// Denggi Segamat — membaca line listing eDengue dan mengira analisis.
// Semua pemprosesan berlaku dalam peranti. Medan peribadi (nama, IC, telefon,
// alamat rumah, alamat kerja) tidak dibaca langsung.

const HARI = 86400000;

// ---------- Tarikh & minggu epidemiologi ----------
export function utc(y, m, d) { return Date.UTC(y, m - 1, d); }

// MMWR: ME1 bermula pada hari Ahad bagi minggu yang mengandungi 4 Januari.
export function mulaME1(tahun) {
  const j4 = new Date(utc(tahun, 1, 4));
  return j4.getTime() - j4.getUTCDay() * HARI;
}
export function mingguEpid(t) {
  const d = new Date(t); let y = d.getUTCFullYear();
  let m1 = mulaME1(y + 1);
  if (t >= m1) return { tahun: y + 1, me: 1 };
  m1 = mulaME1(y);
  if (t < m1) { y -= 1; m1 = mulaME1(y); }
  return { tahun: y, me: Math.floor((t - m1) / (7 * HARI)) + 1 };
}
export function julatME(tahun, me) {
  const a = mulaME1(tahun) + (me - 1) * 7 * HARI;
  return [a, a + 6 * HARI];
}
export function bilMinggu(tahun) { return mingguEpid(mulaME1(tahun + 1) - HARI).me; }

const BULAN = ['Jan', 'Feb', 'Mac', 'Apr', 'Mei', 'Jun', 'Jul', 'Ogo', 'Sep', 'Okt', 'Nov', 'Dis'];
export function fmtTarikh(t, tahun = true) {
  if (t == null) return '–';
  const d = new Date(t);
  return `${d.getUTCDate()} ${BULAN[d.getUTCMonth()]}${tahun ? ' ' + d.getUTCFullYear() : ''}`;
}
export function fmtJulat(tahun, me) {
  const [a, b] = julatME(tahun, me);
  const da = new Date(a), db = new Date(b);
  if (da.getUTCMonth() === db.getUTCMonth()) return `${da.getUTCDate()}–${db.getUTCDate()} ${BULAN[db.getUTCMonth()]} ${db.getUTCFullYear()}`;
  return `${fmtTarikh(a, da.getUTCFullYear() !== db.getUTCFullYear())} – ${fmtTarikh(b)}`;
}

// ---------- Membaca fail ----------
const PERLU = ['Kes No', 'Tarikh Onset', 'Tkh Input Notifikasi', 'Mukim/Zon (Alamat Semasa)'];

export async function bacaFail(file) {
  const nama = file.name || 'fail';
  let baris;
  if (/\.xlsx$/i.test(nama)) {
    const r = await window.readXlsxFile(file);
    baris = Array.isArray(r) && r.length && r[0] && Array.isArray(r[0].data) ? r[0].data : r;
  } else if (/\.(csv|txt|tsv)$/i.test(nama)) {
    baris = bacaCSV(await file.arrayBuffer());
  } else {
    throw new Error('Format fail tidak disokong. Gunakan .xlsx atau .csv daripada eDengue.');
  }
  return tukarBaris(baris, nama);
}

function nyahkod(buf) {
  try { return new TextDecoder('utf-8', { fatal: true }).decode(buf); }
  catch { return new TextDecoder('windows-1252').decode(buf); }
}

export function bacaCSV(buf) {
  const teks = nyahkod(buf).replace(/^\uFEFF/, '');
  const hujung = teks.search(/\r?\n/);
  const baris1 = hujung < 0 ? teks : teks.slice(0, hujung);
  const pem = [['\t', (baris1.match(/\t/g) || []).length], [';', (baris1.match(/;/g) || []).length], [',', (baris1.match(/,/g) || []).length]]
    .sort((a, b) => b[1] - a[1])[0][0];
  const out = []; let row = [], sel = '', petik = false;
  for (let i = 0; i < teks.length; i++) {
    const c = teks[i];
    if (petik) {
      if (c === '"') { if (teks[i + 1] === '"') { sel += '"'; i++; } else petik = false; }
      else sel += c;
    } else if (c === '"') petik = true;
    else if (c === pem) { row.push(sel); sel = ''; }
    else if (c === '\n' || c === '\r') {
      if (c === '\r' && teks[i + 1] === '\n') i++;
      row.push(sel); sel = ''; if (row.some(x => x !== '')) out.push(row); row = [];
    } else sel += c;
  }
  row.push(sel); if (row.some(x => x !== '')) out.push(row);
  return out;
}

function bersih(s) {
  if (s == null) return null;
  s = String(s).replace(/_x000D_/g, ' ').replace(/\s+/g, ' ').trim().replace(/^[ ,]+|[ ,]+$/g, '');
  return s === '' ? null : s;
}
function nombor(x) {
  if (x == null || x === '') return null;
  if (typeof x === 'number') return isFinite(x) ? x : null;
  const s = String(x).replace(/\s/g, '').split(',')[0];
  const v = parseFloat(s); return isFinite(v) ? v : null;
}
const ya = x => x != null && /^(YES|YA|Y)$/i.test(String(x).trim());
// Nama lajur dibandingkan tanpa beza huruf besar/kecil dan ruang berlebihan
// (contoh: eDengue ME49 menukar "Tarikh Daftar" kepada "Tarikh daftar ").
const normTajuk = s => String(s ?? '').replace(/\uFFFD/g, '’').replace(/\s+/g, ' ').trim().toLowerCase();

// Tarikh daripada sel: Date, nombor siri Excel atau teks.
function tarikhMentah(x, susunan) {
  if (x == null || x === '') return null;
  if (x instanceof Date) { const t = x.getTime(); if (!isFinite(t)) return null; return utc(x.getUTCFullYear(), x.getUTCMonth() + 1, x.getUTCDate()); }
  if (typeof x === 'number') { if (x < 20000 || x > 80000) return null; return Math.round((x - 25569) * HARI); }
  const s = String(x).trim();
  let m = s.match(/^(\d{4})-(\d{1,2})-(\d{1,2})/);
  if (m) return utc(+m[1], +m[2], +m[3]);
  m = s.match(/^(\d{1,2})[\/.-](\d{1,2})[\/.-](\d{2,4})/);
  if (m) {
    let a = +m[1], b = +m[2], y = +m[3]; if (y < 100) y += 2000;
    let d, mo;
    if (a > 12) { d = a; mo = b; } else if (b > 12) { d = b; mo = a; }
    else if (susunan === 'md') { d = b; mo = a; } else { d = a; mo = b; }
    if (mo < 1 || mo > 12 || d < 1 || d > 31) return null;
    return utc(y, mo, d);
  }
  return null;
}

export function tukarBaris(baris, namaFail) {
  if (!baris || baris.length < 2) throw new Error('Fail kosong atau tiada baris data.');
  const hi = baris.findIndex(r => r && r.some(c => normTajuk(c) === 'kes no'));
  if (hi < 0) throw new Error('Lajur "Kes No" tidak dijumpai. Pastikan ini fail line listing (Kes Daftar) daripada eDengue.');
  const peta = new Map();
  baris[hi].forEach((c, i) => { const k = normTajuk(c); if (k && !peta.has(k)) peta.set(k, i); });
  const ix = n => peta.has(normTajuk(n)) ? peta.get(normTajuk(n)) : -1;
  for (const p of PERLU) if (ix(p) < 0) throw new Error(`Lajur "${p}" tidak dijumpai dalam fail.`);
  const data = baris.slice(hi + 1).filter(r => r && r[ix('Kes No')] != null && String(r[ix('Kes No')]).trim() !== '');

  const g = (r, n) => { const i = ix(n); return i < 0 ? null : r[i]; };

  // Tentukan susunan tarikh teks (h/b atau b/h) dengan padanan minggu epid input.
  let susunan = 'dm';
  if (data.some(r => typeof g(r, 'Tkh Input Notifikasi') === 'string') && ix('Epid Minggu (Tkh Input Notif)') >= 0) {
    let dm = 0, md = 0;
    for (const r of data.slice(0, 300)) {
      const w = nombor(g(r, 'Epid Minggu (Tkh Input Notif)')); if (!w) continue;
      const a = tarikhMentah(g(r, 'Tkh Input Notifikasi'), 'dm'), b = tarikhMentah(g(r, 'Tkh Input Notifikasi'), 'md');
      if (a != null && mingguEpid(a).me === w) dm++;
      if (b != null && mingguEpid(b).me === w) md++;
    }
    if (md > dm) susunan = 'md';
  }
  const T = (r, n) => tarikhMentah(g(r, n), susunan);

  const kes = [];
  for (const r of data) {
    const input = T(r, 'Tkh Input Notifikasi');
    const onset = T(r, 'Tarikh Onset');
    if (input == null) continue;
    const ep = mingguEpid(input);
    const meFail = nombor(g(r, 'Epid Minggu (Tkh Input Notif)'));
    let lat = nombor(g(r, 'Latitud (ISO)')), lon = nombor(g(r, 'Lngitud (ISO)') ?? g(r, 'Longitud (ISO)'));
    let koord = 'Sah';
    if (lat == null || lon == null) { koord = 'Tiada'; lat = lon = null; }
    else if (lon < 100 || lon > 106 || lat < 0.5 || lat > 4 || Math.abs(lat - lon) < 1e-9) { koord = 'Tidak sah'; lat = lon = null; }
    let plt = nombor(g(r, 'Platelet Count Test')); if (plt != null && plt > 1000) plt = plt / 1000;
    let masuk = T(r, 'Tarikh Masuk Hospital/Rawatan'); if (masuk != null && new Date(masuk).getUTCFullYear() < 2000) masuk = null;
    const statusAkhir = bersih(g(r, 'Status Akhir Kes')) || 'Belum dikemas kini';
    kes.push({
      no: bersih(g(r, 'Kes No')),
      onset, notif: T(r, 'Tkh Notifikasi'), input, daftar: T(r, 'Tarikh Daftar'),
      me: ep.me, meFail, tahun: ep.tahun,
      umur: nombor(g(r, 'Umur (Tahun)')), jantina: bersih(g(r, 'Jantina')),
      mukim: (bersih(g(r, 'Mukim/Zon (Alamat Semasa)')) || 'TIDAK DIKETAHUI').toUpperCase(),
      lokaliti: bersih(g(r, 'Lokaliti (Alamat Semasa)')),
      lat, lon, koord,
      jenis: bersih(g(r, 'Jenis Kes')), noWabak: bersih(g(r, 'Wabak No')),
      pemberitahu: bersih(g(r, 'Kemudahan Kesihatan(Maklumat Pemberitahu)')),
      jenisPemberitahu: bersih(g(r, 'Jenis Kemudahan Kesihatan(Maklumat Pemberitahu)')),
      tempatPemberitahu: bersih(g(r, 'Tempat Rawatan(Maklumat Pemberitahu)')),
      tempatRawatan: bersih(g(r, 'Tempat Rawatan1')),
      masuk, statusAkhir, mati: /mati/i.test(statusAkhir), tarikhMati: T(r, 'Tarikh Kematian'),
      plt, hct: nombor(g(r, 'Pack Cell Volumn Test (%)')), hb: nombor(g(r, 'Ujian HB')),
      rapid: bersih(g(r, 'Ujian Rapid')),
      sakitPerut: ya(g(r, 'Sakit Perut/ Gejala abdominal')), muntah: ya(g(r, 'Loya/Muntah')), pendarahan: ya(g(r, 'Gejala Pendarahan')),
      ptp: T(r, 'Tkh PTP Aktiviti Pertama'), srt: T(r, 'Tkh SRT Aktiviti Pertama'), ulv: T(r, 'Tkh ULV Aktiviti Pertama'),
    });
  }
  if (!kes.length) throw new Error('Tiada kes dengan tarikh input notifikasi yang sah.');
  // Tahun data = tahun epid paling kerap
  const kira = {}; kes.forEach(k => kira[k.tahun] = (kira[k.tahun] || 0) + 1);
  const tahun = +Object.entries(kira).sort((a, b) => b[1] - a[1])[0][0];
  const kesTahun = kes.filter(k => k.tahun === tahun);
  const inputMaks = Math.max(...kesTahun.map(k => k.input));
  return {
    meta: { namaFail, dimuat: Date.now(), tahun, bilKes: kesTahun.length, inputMaks, meTerkini: mingguEpid(inputMaks).me, diabaikan: kes.length - kesTahun.length },
    kes: kesTahun,
  };
}

// ---------- Statistik ----------
function kuantil(arr, q) {
  const a = arr.filter(v => v != null).slice().sort((x, y) => x - y); if (!a.length) return null;
  const p = (a.length - 1) * q, lo = Math.floor(p), hi = Math.ceil(p);
  return a[lo] + (a[hi] - a[lo]) * (p - lo);
}
const median = a => kuantil(a, 0.5);

export function jarakM(a, b) {
  const R = 6371000, r = Math.PI / 180;
  const p1 = a.lat * r, p2 = b.lat * r, dl = (b.lon - a.lon) * r;
  const h = Math.sin((p2 - p1) / 2) ** 2 + Math.cos(p1) * Math.cos(p2) * Math.sin(dl / 2) ** 2;
  return 2 * R * Math.asin(Math.sqrt(h));
}

export function analisis(set, asas) {
  const { kes, meta } = set;
  const tahun = meta.tahun, N = meta.meTerkini, nMg = bilMinggu(tahun);
  const mg = Array(nMg).fill(0); kes.forEach(k => { if (k.me >= 1 && k.me <= nMg) mg[k.me - 1]++; });

  // Garis dasar: hingga 5 tahun lengkap terkini sebelum tahun data
  const thnAsas = Object.keys(asas.mingguan).map(Number).filter(y => y < tahun).sort((a, b) => b - a).slice(0, 5).sort();
  const med = [], p75 = [];
  for (let w = 1; w <= nMg; w++) {
    const v = thnAsas.map(y => asas.mingguan[y][w - 1] ?? asas.mingguan[y][asas.mingguan[y].length - 1]);
    med.push(median(v)); p75.push(kuantil(v, 0.75));
  }
  const lepas = asas.mingguan[tahun - 1];
  const jumlahLepas = lepas ? lepas.slice(0, N).reduce((a, b) => a + b, 0) : null;
  const jumlah = kes.length;
  const mati = kes.filter(k => k.mati);
  // minggu berturut-turut melebihi p75, berakhir pada minggu terkini atau minggu sebelumnya
  let berturut = 0, akhirBerturut = null;
  { let w = N; if (!(mg[w - 1] > p75[w - 1])) w = N - 1;
    if (w >= 1 && mg[w - 1] > p75[w - 1]) { akhirBerturut = w; while (w >= 1 && mg[w - 1] > p75[w - 1]) { berturut++; w--; } } }
  const lebihP75 = mg.slice(0, N).filter((v, i) => v > p75[i]).length;

  // Mukim
  const mukimNama = new Set([...Object.keys(asas.mukim_tahunan || {}), ...kes.map(k => k.mukim)]);
  const mukim = [...mukimNama].map(m => {
    const km = kes.filter(k => k.mukim === m);
    const sej = asas.mukim_tahunan?.[m] || {};
    const yy = thnAsas.map(y => sej[y]).filter(v => v != null);
    return {
      mukim: m, kes: km.length, k4: km.filter(k => k.me > N - 4 && k.me <= N).length, k2: km.filter(k => k.me > N - 2 && k.me <= N).length,
      mati: km.filter(k => k.mati).length, purata: yy.length ? yy.reduce((a, b) => a + b, 0) / yy.length : null, luas: asas.mukim_luas_km2?.[m] ?? null,
    };
  }).sort((a, b) => b.kes - a.kes || a.mukim.localeCompare(b.mukim));

  // Kluster: kes ≤200 m dan onset ≤14 hari (rantaian)
  const tk = kes.filter(k => k.koord === 'Sah' && k.onset != null);
  const ind = tk.map((_, i) => i);
  const cari = i => { while (ind[i] !== i) { ind[i] = ind[ind[i]]; i = ind[i]; } return i; };
  for (let i = 0; i < tk.length; i++) for (let j = i + 1; j < tk.length; j++) {
    if (Math.abs(tk[i].onset - tk[j].onset) <= 14 * HARI && Math.abs(tk[i].lat - tk[j].lat) < 0.003 && jarakM(tk[i], tk[j]) <= 200) ind[cari(i)] = cari(j);
  }
  const kump = {}; tk.forEach((k, i) => (kump[cari(i)] ??= []).push(k));
  const rujukan = meta.inputMaks;
  const kluster = Object.values(kump).filter(a => a.length >= 2).map(a => {
    const onsets = a.map(k => k.onset), akhir = Math.max(...onsets);
    const mk = {}; a.forEach(k => mk[k.mukim] = (mk[k.mukim] || 0) + 1);
    const lok = [...new Set(a.map(k => k.lokaliti).filter(Boolean))];
    return {
      n: a.length, kes: a, mukim: Object.entries(mk).sort((x, y) => y[1] - x[1])[0][0], lokaliti: lok,
      mula: Math.min(...onsets), akhir, aktif: rujukan - akhir <= 14 * HARI, wabak: a.some(k => k.noWabak),
      lat: a.reduce((s, k) => s + k.lat, 0) / a.length, lon: a.reduce((s, k) => s + k.lon, 0) / a.length,
    };
  }).sort((x, y) => (y.aktif - x.aktif) || (y.akhir - x.akhir));

  // Kes berisiko
  const risiko = kes.filter(k => k.mati || k.tarikhMati != null || (k.plt != null && k.plt < 20) || (k.hct != null && k.hct >= 50))
    .map(k => ({ k, sebab: [k.mati ? 'Mati' : null, !k.mati && k.tarikhMati != null ? 'Ada tarikh kematian' : null, k.plt != null && k.plt < 20 ? `Platelet ${k.plt}` : null, k.hct != null && k.hct >= 50 ? `Hct ${k.hct}%` : null].filter(Boolean) }))
    .sort((a, b) => b.k.input - a.k.input);

  // Kualiti data
  const isu = [];
  const tambah = (k, t, tahap = 'semak') => isu.push({ k, t, tahap });
  kes.forEach(k => {
    if (k.tarikhMati != null && !k.mati) tambah(k, `Ada tarikh kematian (${fmtTarikh(k.tarikhMati)}) tetapi status akhir "${k.statusAkhir}"`, 'kritikal');
    if (k.mati && k.tarikhMati == null) tambah(k, 'Status Mati tetapi tiada tarikh kematian', 'kritikal');
    if (k.koord !== 'Sah') tambah(k, k.koord === 'Tiada' ? 'Tiada koordinat' : 'Koordinat tidak sah (contoh: longitud sama dengan latitud)');
    if (k.onset != null && k.input < k.onset) tambah(k, 'Tarikh input sebelum tarikh onset');
    if (k.onset != null && (k.input - k.onset) / HARI > 7) tambah(k, `Notifikasi lewat: ${Math.round((k.input - k.onset) / HARI)} hari selepas onset`);
    if (k.hct != null && (k.hct < 15 || k.hct > 70)) tambah(k, `Nilai Hct luar julat (${k.hct})`);
  });

  // Prestasi
  const selang = (a, b) => (a == null || b == null) ? null : Math.round((b - a) / HARI);
  const sOnset = kes.map(k => selang(k.onset, k.input)).filter(v => v != null && v >= 0);
  const prestasi = (dari, ke, akhirN) => {
    const pilih = akhirN ? kes.filter(k => k.me > N - akhirN) : kes;
    const v = pilih.map(k => selang(k[dari], k[ke]));
    const ada = v.filter(x => x != null);
    return { n: pilih.length, ada: ada.length, tiada: v.length - ada.length, sama: ada.filter(x => x <= 0).length, h1: ada.filter(x => x <= 1).length, h3: ada.filter(x => x <= 3).length, median: median(ada) };
  };
  const pres = {
    onsetMed: median(sOnset), onsetLewat: sOnset.filter(v => v > 7).length, onsetN: sOnset.length,
    srt: prestasi('notif', 'srt'), ptp: prestasi('notif', 'ptp'), srt8: prestasi('notif', 'srt', 8), ptp8: prestasi('notif', 'ptp', 8),
    sektor: Object.entries(kes.reduce((o, k) => { const s = k.jenisPemberitahu || 'Tidak diketahui'; o[s] = (o[s] || 0) + 1; return o; }, {})).sort((a, b) => b[1] - a[1]),
    dimasukkan: kes.filter(k => k.masuk != null).length,
  };

  return { tahun, N, nMg, mg, med, p75, thnAsas, jumlah, jumlahLepas, mati, berturut, akhirBerturut, lebihP75, mukim, kluster, risiko, isu, pres, rujukan };
}

export function kesBaharu(semasa, sebelum) {
  if (!sebelum) return null;
  const ada = new Set(sebelum.kes.map(k => k.no));
  return semasa.kes.filter(k => !ada.has(k.no)).sort((a, b) => b.input - a.input);
}

export function teksRingkasan(A, set, baharu) {
  const { tahun, N, mg, p75 } = A; const v = mg[N - 1];
  const ub = A.jumlahLepas ? ((A.jumlah - A.jumlahLepas) / A.jumlahLepas * 100) : null;
  const ak = A.kluster.filter(c => c.aktif);
  const m4 = A.mukim.filter(m => m.k4 > 0).sort((a, b) => b.k4 - a.k4).slice(0, 4).map(m => `${tajukMukim(m.mukim)} ${m.k4}`).join(', ');
  const L = [];
  L.push(`*SITUASI DENGGI DAERAH SEGAMAT ME${N}/${tahun}*`);
  L.push(`(${fmtJulat(tahun, N)}; data input hingga ${fmtTarikh(set.meta.inputMaks)})`);
  L.push('');
  L.push(`• Kes ME${N}: ${v}${v > p75[N - 1] ? ' (melebihi persentil ke-75)' : ''}`);
  L.push(`• Kumulatif ME1–${N}: ${A.jumlah} kes${ub != null ? ` (${ub >= 0 ? '+' : ''}${ub.toFixed(1)}% berbanding ${A.jumlahLepas} pada ${tahun - 1})` : ''}`);
  L.push(`• Kematian: ${A.mati.length}${A.jumlah ? ` (CFR ${(A.mati.length / A.jumlah * 100).toFixed(2)}%)` : ''}`);
  if (A.berturut >= 2) L.push(`• ${A.berturut} minggu berturut-turut melebihi persentil ke-75`);
  if (m4) L.push(`• Kes 4 minggu terakhir mengikut mukim: ${m4}`);
  L.push(`• Kluster calon aktif (≤200 m, ≤14 hari): ${ak.length}${ak.length ? ' — ' + ak.slice(0, 3).map(c => `${tajukMukim(c.mukim)} (${c.n} kes)`).join(', ') : ''}`);
  if (baharu) L.push(`• Kes baharu sejak kemas kini lepas: ${baharu.length}`);
  L.push('');
  L.push('_Dijana oleh aplikasi Denggi Segamat. Data diproses dalam peranti._');
  return L.join('\n');
}

export function tajukMukim(m) {
  return String(m || '').toLowerCase().replace(/(^|[\s.(])([a-z])/g, (x, a, b) => a + b.toUpperCase());
}
