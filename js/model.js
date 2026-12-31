// Menyatukan app Denggi (eDengue) + app PBJ (4 fail) + sejarah mingguan menjadi satu model buletin.
import * as den from './denggi.js';
import * as pbj from './pbj.js';
export { den, pbj };
export const f0 = n => Number(n || 0).toLocaleString('en-US');
export const NAMA = { fpe: 'Keracunan makanan (episod)', fp: 'Keracunan makanan (kes)', disentri: 'Disentri', hepa: 'Hepatitis A', kolera: 'Kolera', tifoid: 'Tifoid / Paratifoid', difteria: 'Difteria', afp: 'Survelan acute flaccid paralysis (AFP)', pertusis: 'Pertussis', measles: 'Measles', hepb: 'Hepatitis B', tetanus: 'Tetanus', polio: 'Polio', hiv: 'HIV', aids: 'AIDS', sifilis: 'Syphilis', gono: 'Gonorrhoea', chancroid: 'Chancroid', hepc: 'Hepatitis C', hepl: 'Hepatitis lain', hfmd: 'HFMD', lepto: 'Leptospirosis', melio: 'Melioidosis', brucella: 'Brucellosis', rabies: 'Rabies', plague: 'Plague', denggi: 'Demam denggi', malaria: 'Malaria', filaria: 'Filariasis', chik: 'Chikungunya', ensefalitis: 'Japanese / viral encephalitis', tifus: 'Typhus', demamkuning: 'Demam kuning', tb: 'Tuberkulosis', kusta: 'Kusta', age: 'Acute gastroenteritis (AGE)', ili: 'Influenza-like illness (ILI)', covid: 'COVID-19', h1n1: 'Influenza A (H1N1)', sari: 'SARI / SARS', ebola: 'Ebola', relaps: 'Relapsing fever', mers: 'PUI MERS-CoV' };
export const RINGKAS = { ...NAMA, denggi: 'Denggi', gono: 'Gonorea', sifilis: 'Sifilis', age: 'AGE', ili: 'ILI', fp: 'Keracunan makanan', tb: 'TB', measles: 'Measles', afp: 'AFP', ensefalitis: 'Ensefalitis' };
// [tajuk kumpulan, sentiasa papar, papar hanya jika ada kes]
export const KUMPULAN = [
  ['Penyakit bawaan makanan dan air', ['fpe', 'fp', 'disentri', 'hepa'], ['kolera', 'tifoid']],
  ['Penyakit cegahan vaksin', ['difteria', 'afp', 'pertusis', 'measles', 'hepb'], ['tetanus', 'polio']],
  ['HIV / AIDS / STD / Hepatitis C', ['hiv', 'aids', 'sifilis', 'gono', 'hepc'], ['chancroid', 'hepl']],
  ['Zoonotik', ['hfmd', 'lepto', 'melio', 'brucella'], ['rabies', 'plague']],
  ['Penyakit bawaan vektor', ['denggi', 'malaria', 'filaria', 'chik', 'ensefalitis'], ['tifus', 'demamkuning']],
  ['Lain-lain', ['tb', 'age', 'ili', 'covid'], ['kusta', 'h1n1', 'sari', 'ebola', 'relaps', 'mers']],
];
const kosong = () => ({ mg: 0, kum: 0, mati: 0, mgLalu: 0, kumLalu: 0, matiLalu: 0 });
export const tarikhME = (th, me) => { const a = pbj.mulaME1(th) + (me - 1) * 7 * 864e5; return [a, a + 6 * 864e5]; };
const BLN = ['Januari', 'Februari', 'Mac', 'April', 'Mei', 'Jun', 'Julai', 'Ogos', 'September', 'Oktober', 'November', 'Disember'];
export function julatPenuh(th, me) { const [a, b] = tarikhME(th, me).map(t => new Date(t)), s = a.getUTCMonth() === b.getUTCMonth(); return `${a.getUTCDate()}${s ? '' : ' ' + BLN[a.getUTCMonth()]} – ${b.getUTCDate()} ${BLN[b.getUTCMonth()]} ${b.getUTCFullYear()}`; }
export const mukimCantik = m => den.tajukMukim(m).replace('Sg. ', 'Sg. ');

// D: hasil pbj.jana(); S: set eDengue; A: analisis eDengue; H: sejarah {tahun:{id:[...]}}
export function bina({ D, S, A, asas, sejarah, mukimSejarah = {} }) {
  const tahun = D ? D.tahun : S.meta.tahun, me = D ? D.me : S.meta.meTerkini, semak = D ? D.semak.map(x => ({ ...x })) : [];
  const p = {};
  if (D) { for (const [id, v] of Object.entries(D.p)) if (id !== 'urti') p[id] = { ...kosong(), ...Object.fromEntries(Object.entries(v).filter(([k, x]) => k in kosong() && x != null)) }; if (D.episod) p.fpe = { ...kosong(), mg: D.episod.mg, kum: D.episod.kum, tiadaLalu: true };
    // ILI/AGE daripada laporan klinik tiada angka tahun lepas: kira daripada sejarah
    for (const id of ['age', 'ili']) if (p[id] && D.p[id].kumLalu == null) { const l = sejarah[tahun - 1]?.[id], b = asas.contoh.p[id]; if (l) { p[id].kumLalu = l.slice(0, me).reduce((a, b) => a + (b || 0), 0); p[id].mgLalu = l[me - 1] || 0; } else if (tahun === 2026) { p[id].kumLalu = b.kumLalu; p[id].anggar = true; semak.push({ tahap: 'info', teks: `${id.toUpperCase()}: tiada angka mingguan ${tahun - 1}. Kumulatif ${tahun - 1} menggunakan nilai buletin ME 50 (${f0(b.kumLalu)}).` }); } else p[id].tiadaLalu = true; } }
  let denggi = null;
  if (S && A) {
    if (S.meta.tahun !== tahun || S.meta.meTerkini !== me) semak.unshift({ tahap: 'awas', teks: `Line listing eDengue sehingga ME${S.meta.meTerkini}/${S.meta.tahun}, tetapi buletin ialah ME${me}/${tahun}.` });
    const k = S.kes.filter(x => x.me <= me), lp = mukimSejarah[tahun - 1], mk = {};
    A.mukim.forEach(m => { mk[m.mukim] = { kini: k.filter(x => x.mukim === m.mukim).length, lalu: lp ? (lp[m.mukim] || []).slice(0, me).reduce((a, b) => a + (b || 0), 0) : (asas.asasDenggi.mukim_tahunan[m.mukim]?.[tahun - 1] ?? 0) }; });
    const mati = k.filter(x => x.mati).length, k4 = {}; k.filter(x => x.me > me - 4).forEach(x => k4[x.mukim] = (k4[x.mukim] || 0) + 1);
    denggi = { jumlah: k.length, mati, inputMaks: S.meta.inputMaks, nota: `Data input hingga ${den.fmtTarikh(S.meta.inputMaks)}`, mukim: mk, laluPenuh: !lp, lok: [...new Set(k.filter(x => x.me === me).map(x => x.lokaliti).filter(Boolean))].map(pbj.tajuk), lokK: kiraLok(k.filter(x => x.me === me)), k4: Object.entries(k4).sort((a, b) => b[1] - a[1]), kluster: A.kluster.filter(c => c.aktif).map(c => ({ n: c.n, mukim: c.mukim })) };
    const q = p.denggi ??= { ...kosong(), mg: k.filter(x => x.me === me).length, kum: k.length, kumLalu: A.jumlahLepas || 0, mgLalu: asas.asasDenggi.mingguan[tahun - 1]?.[me - 1] || 0 };
    if (D && q.kum !== k.length) semak.push({ tahap: 'info', teks: `Denggi: Epid 203 kumulatif ${q.kum}, eDengue ${k.length}. Jadual guna Epid 203; peta dan graf guna eDengue.` });
    if (mati > q.mati) { semak.push({ tahap: 'info', teks: `Kematian denggi: Epid 203 ${q.mati}, eDengue ${mati}. Buletin guna ${mati}.` }); q.mati = mati; }
  } else semak.unshift({ tahap: 'awas', teks: 'Line listing eDengue tiada: halaman denggi dan mukim tidak dijana.' });
  if (!D) semak.unshift({ tahap: 'awas', teks: 'Fail Epid 203, AGE dan lain-lain tiada: hanya data denggi dijana.' });
  return { tahun, me, p, denggi, semak, dijana: Date.now() };
}

// Lokaliti minggu semasa: [nama, mukim, bilangan kes], paling banyak kes dahulu (tiada maklumat pesakit)
function kiraLok(k) { const o = new Map(); k.forEach(x => { if (!x.lokaliti) return; const n = pbj.tajuk(x.lokaliti), r = o.get(n) || [n, x.mukim, 0]; r[2]++; o.set(n, r); }); return [...o.values()].sort((a, b) => b[2] - a[2] || a[0].localeCompare(b[0])); }

// Kemas kini sejarah mingguan daripada fail semasa (kiraan agregat sahaja)
export function kemasSejarah(sj, { D, S }) {
  const o = structuredClone(sj); const T = th => o[th] ??= {};
  if (D) { const ids = new Set(D.kes.map(k => k.id)); ids.forEach(id => { T(D.tahun)[id] = pbj.mingguan(D, id); });
    for (const id of ['covid', 'measles', 'lepto', 'hfmd', 'tb', 'melio']) if (!ids.has(id)) T(D.tahun)[id] = Array(D.me).fill(0);
    for (const r of D.sejarah || []) for (const id of ['age', 'ili']) if (r[id]) { const a = T(r.tahun)[id] ??= []; while (a.length < r.me) a.push(null); a[r.me - 1] = r[id].mg; } }
  if (S) { const a = Array(S.meta.meTerkini).fill(0); S.kes.forEach(k => { if (k.me <= a.length) a[k.me - 1]++; }); T(S.meta.tahun).denggi = a; }
  return o;
}
export function kemasMukim(ms, S) { const o = structuredClone(ms), r = o[S.meta.tahun] = {}; S.kes.forEach(k => { const a = r[k.mukim] ??= Array(53).fill(0); a[k.me - 1]++; }); return o; }

export const aras = (v, t) => !t ? null : v >= t.action ? 3 : v >= t.alert ? 2 : v >= t.mean ? 1 : 0;
const pct = (a, b) => b ? Math.round((a - b) / b * 100) : null;
// ---------- Enjin ancaman: susun isu paling membimbangkan ----------
export function ancaman(M, paras, INFO) {
  const C = [];
  for (const [id, x] of Object.entries(M.p)) {
    if (id === 'fpe' || id === 'mers' || !RINGKAS[id]) continue; const n = RINGKAS[id], wk = M.wk?.[id] || [], a = aras(x.mg, paras[id]), t = INFO[id]?.tindak || 'Dapatkan rawatan awal jika bergejala.';
    const u = pct(x.kum, x.kumLalu), maks = wk.length > 8 && x.mg >= Math.max(...wk.slice(0, M.me)) && x.mg > 2;
    if (a >= 2) C.push({ id, jenis: 'paras', skor: (a === 3 ? 100 : 82) + (maks ? 4 : 0), num: `${x.mg} kes`, w: 'amb', h: `${n} melepasi paras ${a === 3 ? 'tindakan' : 'amaran'}`, t: `${maks ? `ME ${M.me} ialah minggu paling tinggi pada ${M.tahun}.` : `${x.mg} kes dilaporkan dalam ME ${M.me}.`} Paras ${a === 3 ? 'tindakan' : 'amaran'} ialah ${a === 3 ? paras[id].action : paras[id].alert} kes seminggu.`, act: t, muka: [n, `lepasi paras ${a === 3 ? 'tindakan' : 'amaran'}`] });
    const cfr = x.kum ? x.mati / x.kum : 0;
    if (!x.tiadaLalu && !x.anggar && x.kumLalu >= 5 && x.kum >= 10 && u >= 40) { const top = id === 'denggi' && M.denggi ? Object.entries(M.denggi.mukim).sort((p, q) => q[1].kini - p[1].kini)[0] : null, dua = u === 100;
      C.push({ id, jenis: 'naik', skor: 45 + Math.min(40, u / 4) + (x.mati ? 6 : 0) + (id === 'denggi' ? 6 : 0), num: dua ? '2 kali' : `+${u}%`, w: 'red', h: dua ? `${n} berganda` : top && top[1].kini / M.denggi.jumlah > .33 ? `${n} mengganas di ${mukimCantik(top[0])}` : `${n} terus meningkat`, t: `${f0(x.kum)} kes${x.mati ? ` dan ${x.mati} kematian` : ''} pada ${M.tahun}, berbanding ${f0(x.kumLalu)} pada tempoh sama ${M.tahun - 1}.${top && top[1].kini / M.denggi.jumlah > .33 ? ` ${mukimCantik(top[0])} mencatat ${top[1].kini} kes.` : ''}`, act: t, muka: [n, dua ? 'naik 2 kali ganda' : `melonjak ${u}%`] }); }
    if (x.kum >= 5 && x.mati >= 3 && cfr >= .15 && !['aids', 'hiv'].includes(id)) C.push({ id, jenis: 'maut', skor: 72 + cfr * 30, num: `${x.mati}/${x.kum}`, w: 'org', h: `${n}: ${Math.round(cfr * 100)}% pesakit meninggal`, t: `${x.mati} daripada ${x.kum} pesakit meninggal pada ${M.tahun}.`, act: t, muka: [n, `meragut ${x.mati} nyawa`] });
  }
  C.sort((a, b) => b.skor - a.skor); const siap = [], ada = new Set(); for (const c of C) if (!ada.has(c.id)) { ada.add(c.id); siap.push(c); }
  if (siap.length < 3) for (const [id, x] of Object.entries(M.p).sort((a, b) => b[1].mg - a[1].mg)) { if (siap.length >= 3) break; if (ada.has(id) || !x.kum || id === 'fpe' || !RINGKAS[id]) continue; siap.push({ id, jenis: 'biasa', skor: 1, num: `${f0(x.mg)} kes`, w: 'amb', h: `${RINGKAS[id]}: kekal berwaspada`, t: `${f0(x.kum)} kes kumulatif pada ${M.tahun}.`, act: INFO[id]?.tindak || 'Dapatkan rawatan awal jika bergejala.', muka: [RINGKAS[id], 'kekal berwaspada'] }); }
  return siap;
}
