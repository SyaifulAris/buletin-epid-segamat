// Gambar adegan: 8 adegan render 3D (seni/<nama>-<sudut>.webp) dan 2 adegan yang dilukis terus daripada data.
// Rujukan gambar: "banjir-2" = sudut 2, "banjir-2m" = sudut 2 dicermin.
export const ADEGAN = {
  banjir: { n: 'Banjir malam', gelap: 1 }, darah: { n: 'Salur darah', gelap: 1 }, makmal: { n: 'Makmal' }, jentik: { n: 'Jentik-jentik', gelap: 1 },
  taman: { n: 'Taman perumahan' }, paru: { n: 'X-ray paru-paru', gelap: 1 }, ppe: { n: 'Petugas PPE', gelap: 1 }, tikus: { n: 'Tikus longkang', gelap: 1 },
  peta: { n: 'Peta 3D Segamat', data: 1 }, kota: { n: 'Kota statistik', data: 1 },
  // Foto: satu fail img/foto-<nama>.jpg. f: titik fokus [x, y, besarkan] bagi sudut 1, 2 dan 3. cari: kenal fail melalui namanya.
  fotofogging: { n: 'Foto fogging', foto: 1, naik: .2, f: [[.35, .47], [.5, .67], [.3, .42, 1.3]], cari: /fogging/i },
  fotogotong: { n: 'Foto gotong-royong', foto: 1, naik: .16, f: [[.6, .33], [.7, .47], [.25, .46]], cari: /gotong|drain|longkang/i },
  fotonyamuk: { n: 'Foto nyamuk Aedes', foto: 1, f: [[.45, .42], [.5, .42, 1.25], [.3, .5, 1.3]], cari: /nyamuk|macro|aedes/i },
  fotolarva: { n: 'Foto jentik-jentik', foto: 1, naik: .27, f: [[.6, .58], [.55, .62, 1.3], [.4, .4]], cari: /larva|jentik/i },
  fotoperiksa: { n: 'Foto periksa pembiakan', foto: 1, f: [[.55, .3], [.6, .7], [.55, .52]], cari: /periksa|inspection/i },
  fotojiran: { n: 'Foto bersih kejiranan', foto: 1, naik: .14, f: [[.5, .42], [.75, .53], [.2, .42, 1.15]], cari: /jiran|neighbou?rhood/i },
};
export const urlFoto = k => `img/foto-${k.slice(4)}.jpg`, FOTO = Object.entries(ADEGAN).filter(([, a]) => a.foto).map(([k, a]) => ({ k, u: urlFoto(k), ...a }));
export const pecah = s => { const m = /^([a-z]+)-(\d)(m?)$/.exec(s || ''); return m && ADEGAN[m[1]] ? { nama: m[1], sudut: +m[2], cermin: !!m[3], ...ADEGAN[m[1]] } : null; };

// ---------- Data semasa untuk peta dan kota ----------
let D = { geo: null, mukim: null, siri: null, me: 1 }; export let versiData = '';
export function setData(d) { const v = JSON.stringify([d.me, d.mukim, d.siri]); if (v !== versiData) { versiData = v; } D = d; }

// ---------- Kamera perspektif ringkas ----------
const kam = (W, H, mata, sasar, f) => { const n = v => { const l = Math.hypot(...v); return v.map(x => x / l); }, x = (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]], d = (a, b) => a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
  const F = n(sasar.map((v, i) => v - mata[i])), R = n(x(F, [0, 1, 0])), U = x(R, F); return p => { const q = p.map((v, i) => v - mata[i]), z = Math.max(.05, d(q, F)); return [W / 2 + d(q, R) / z * f * W / 2, H / 2 - d(q, U) / z * f * W / 2, z]; }; };
const campur = (a, b, k) => { const h = s => [1, 3, 5].map(i => parseInt(s.slice(i, i + 2), 16)), p = h(a), q = h(b); return '#' + p.map((v, i) => Math.round(v + (q[i] - v) * k).toString(16).padStart(2, '0')).join(''); };
const isi = (c, P, f, s, w = 1) => { c.beginPath(); P.forEach((p, i) => c[i ? 'lineTo' : 'moveTo'](p[0], p[1])); c.closePath(); if (f) { c.fillStyle = f; c.fill(); } if (s) { c.strokeStyle = s; c.lineWidth = w; c.lineJoin = 'round'; c.stroke(); } };

export function lukisData(nama, sudut, cermin, t, W = 1300, label = false) {
  const K = document.createElement('canvas'), H = Math.round(W * .75); K.width = W; K.height = H; const c = K.getContext('2d'); if (nama === 'peta') peta(c, W, H, sudut - 1, cermin, t, label); else kota(c, W, H, sudut - 1, cermin, t); return K;
}
function peta(c, W, H, s, m, t, label) {
  if (!D.geo) return; const gi = g => g.type === 'Polygon' ? [g.coordinates[0]] : g.coordinates.map(z => z[0]); let a = 1e9, b = 1e9, e = -1e9, d = -1e9; D.geo.features.forEach(f => gi(f.geometry).forEach(r => r.forEach(([p, q]) => { a = Math.min(a, p); e = Math.max(e, p); b = Math.min(b, q); d = Math.max(d, q); })));
  const k = 2 / Math.max(e - a, d - b), th = [[.35, .95, 2.2], [-.75, .62, 2.1], [.95, 1.5, 1.9]][s], yaw = th[0] * (m ? -1 : 1), P = kam(W, H, [Math.sin(yaw) * th[2], th[1] * 1.25, Math.cos(yaw) * th[2]], [0, .02, 0], [1.7, 1.75, 1.95][s]);
  const nilai = n => D.mukim?.[n]?.kini || 0, mx = Math.max(1, ...D.geo.features.map(f => nilai(f.properties.mukim))), tl = f => .05 + .72 * Math.sqrt(nilai(f) / mx);
  const g = c.createRadialGradient(W / 2, H * .55, 0, W / 2, H * .55, W * .5); g.addColorStop(0, t.red + (t.gelap ? '40' : '22')); g.addColorStop(1, t.red + '00'); c.fillStyle = g; c.fillRect(0, 0, W, H);
  c.strokeStyle = t.mut; c.lineWidth = W / 900; c.globalAlpha = .45; for (let i = -14; i <= 14; i++) { [[[i * .2, -.03, -2.8], [i * .2, -.03, 1.1]], [[-2.8, -.03, i * .2], [2.8, -.03, Math.min(i * .2, 1.1)]]].forEach(([p, q]) => { const A = P(p), B = P(q); if (A[2] > .1 && B[2] > .1) { c.beginPath(); c.moveTo(A[0], A[1]); c.lineTo(B[0], B[1]); c.stroke(); } }); } c.globalAlpha = 1;
  const wn = [t.gelap ? campur(t.bg2, t.mut, .35) : campur(t.bg2, t.mut, .5), t.mut, t.drd, t.red], kls = v => v >= 100 ? 3 : v >= 20 ? 2 : v > 0 ? 1 : 0;
  const S = D.geo.features.flatMap(f => gi(f.geometry).map(r => { const q = r.slice(0, -1).map(([p, u]) => [(p - (a + e) / 2) * k * .98, -(u - (b + d) / 2) * k]), y = tl(f.properties.mukim), n = nilai(f.properties.mukim), [ls, ax, az] = q.reduce((o, p, i) => { const r = q[(i + 1) % q.length], k = p[0] * r[1] - r[0] * p[1]; return [o[0] + k, o[1] + (p[0] + r[0]) * k, o[2] + (p[1] + r[1]) * k]; }, [0, 0, 0]), ps = [ax / ls / 3, az / ls / 3]; return { q, y, n, ps, z: P([ps[0], 0, ps[1]])[2] }; })).sort((x, y) => y.z - x.z);
  c.save(); c.filter = `blur(${W / 90}px)`; S.forEach(o => isi(c, o.q.map(p => P([p[0] + .06, -.03, p[1] + .09])), 'rgba(0,0,0,.28)')); c.restore();
  for (const o of S) { const w = wn[kls(o.n)], L = o.q.length, sisi = []; for (let i = 0; i < L; i++) { const p = o.q[i], q = o.q[(i + 1) % L], A = P([p[0], -.03, p[1]]), B = P([q[0], -.03, q[1]]), Cc = P([q[0], o.y, q[1]]), Dd = P([p[0], o.y, p[1]]), an = Math.atan2(q[1] - p[1], q[0] - p[0]); sisi.push([A[2] + B[2], [A, B, Cc, Dd], .38 + .22 * Math.sin(an * 1 + .6)]); }
    sisi.sort((x, y) => y[0] - x[0]).forEach(([, Q, g]) => { const f = campur(w, '#000000', g); isi(c, Q, f, f, 1); }); isi(c, o.q.map(p => P([p[0], o.y, p[1]])), w, t.gelap ? campur(w, '#FFFFFF', .35) : '#FFFFFF', W / 650); }
  c.textAlign = 'center'; c.textBaseline = 'alphabetic'; const ada = []; if (label) for (const o of [...S].sort((x, y) => y.n - x.n)) if (o.n >= 20 || (o.n && o.n === mx)) { const [x, y] = P([o.ps[0], o.y, o.ps[1]]), z = Math.round(W * (.035 + .045 * Math.sqrt(o.n / mx))); if (ada.some(([p, q, r]) => Math.abs(p - x) < (r + z) * .8 && Math.abs(q - y) < (r + z) * .6)) continue; ada.push([x, y, z]); c.font = `${z}px "Anton"`; c.fillStyle = 'rgba(0,0,0,.35)'; c.fillText(o.n, x + z * .05, y + z * .45); c.fillStyle = '#FFFFFF'; c.fillText(o.n, x, y + z * .4); }
}
function kota(c, W, H, s, m, t) {
  const R = Object.entries(D.siri || {}).filter(([, v]) => v?.some(x => x)).slice(0, 5), arah = m ? -1 : 1, th = [[2.7, .5, 3.1, -.3, 1.02, -1.2, 1.45], [-1.5, .3, 2.7, .5, .95, -1.4, 1.35], [4.4, 2.1, 3.0, .3, .45, -.6, 1.8]][s], P = kam(W, H, [th[0] * arah, th[1], th[2]], [th[3] * arah, th[4], th[5]], th[6]);
  const hz = Math.min(H * .95, P([0, 0, -60])[1]); let g = c.createLinearGradient(0, 0, 0, hz); g.addColorStop(0, t.bg); g.addColorStop(.6, campur(t.bg, t.drd, .55)); g.addColorStop(1, campur(t.red, t.amb, .25)); c.fillStyle = g; c.fillRect(0, 0, W, hz); c.fillStyle = campur(t.bg, '#000000', .3); c.fillRect(0, hz - 1, W, H);
  g = c.createLinearGradient(0, hz, 0, H); g.addColorStop(0, t.red + '66'); g.addColorStop(.45, t.red + '11'); g.addColorStop(1, t.red + '00'); c.fillStyle = g; c.fillRect(0, hz, W, H);
  let r = 7; const rw = () => (r = r * 16807 % 2147483647) / 2147483647; // siluet jauh
  for (let l = 0; l < 2; l++) { c.fillStyle = campur(t.bg, t.drd, .5 - l * .25); for (let x = -20; x < W; x += W * .022) c.fillRect(x, hz - H * (.03 + rw() * (.13 - l * .04)), W * .023, H * .3); } c.fillStyle = campur(t.bg, '#000000', .3); c.fillRect(0, hz, W, H); c.fillStyle = g; c.fillRect(0, hz, W, H);
  const G = []; R.forEach(([, v], j) => { const mx = Math.max(1, ...v.filter(x => x != null)); v.forEach((n, i) => { if (n == null) return; G.push({ x: ((i + .5) / v.length - .5) * 7.4 * arah, z: .9 - j * .72, h: .05 + 1.75 * n / mx * (1 - j * .06), kini: i === D.me - 1, w: 7.4 / v.length * .4, i, j }); }); });
  G.forEach(o => o.d = P([o.x, 0, o.z])[2]); G.sort((a, b) => b.d - a.d); const [ex, , ez] = [th[0] * arah, 0, th[2]];
  for (const o of G) { if (o.d < .5) continue; const w = o.w, dz = .17, q = (x, y, z) => P([o.x + x * w, y, o.z + z * dz]), kb = Math.min(.55, Math.max(0, (o.d - 3) * .11)), dsr = o.kini ? t.red : campur(t.bg2, t.drd, .25 + .1 * o.j), wr = campur(dsr, campur(t.bg, t.red, .45), kb), sx = ex > o.x ? 1 : -1, sz = ez > o.z ? 1 : -1;
    const muka = (A, B, gl, sed) => { const Q = [q(...A, 0), q(...B, 0)]; const a0 = q(A[0], 0, A[1]), b0 = q(B[0], 0, B[1]), a1 = q(A[0], o.h, A[1]), b1 = q(B[0], o.h, B[1]), f = campur(wr, '#000000', gl); isi(c, [a0, b0, b1, a1], f, f, .7);
      const br = Math.floor(o.h / .085), kl = 3; let rr = (o.i * 131 + o.j * 977 + sed) % 2147483646 + 1; const ra = () => (rr = rr * 16807 % 2147483647) / 2147483647; ra(); const li = (p, q, k) => [p[0] + (q[0] - p[0]) * k, p[1] + (q[1] - p[1]) * k];
      for (let y = 0; y < br; y++) for (let x = 0; x < kl; x++) { if (ra() > .55) continue; const u0 = (x + .22) / kl, u1 = (x + .78) / kl, v0 = (y + .3) / br, v1 = (y + .75) / br, T = (u, v) => li(li(a0, b0, u), li(a1, b1, u), v); isi(c, [T(u0, v0), T(u1, v0), T(u1, v1), T(u0, v1)], campur(o.kini ? '#FFFFFF' : t.amb, wr, .1 + kb * .9 + ra() * .3)); } };
    muka([sx, -1], [sx, 1], .5, 3); muka([-1, sz], [1, sz], .25, 9); const at = [[-1, -1], [1, -1], [1, 1], [-1, 1]].map(([x, z]) => q(x, o.h, z)); isi(c, at, campur(wr, '#FFFFFF', .22));
    const pt = q(sx, 0, sz), gg = [q(-1, 0, sz), q(1, 0, sz), q(1, -o.h * .5, sz), q(-1, -o.h * .5, sz)]; if (pt[2] > .5) { const l = c.createLinearGradient(0, gg[0][1], 0, gg[2][1]); l.addColorStop(0, wr + '66'); l.addColorStop(1, wr + '00'); isi(c, gg, l); }
    if (o.kini) { const p = q(0, o.h, 0), rd = W * .09 / o.d * 2, l = c.createRadialGradient(p[0], p[1], 0, p[0], p[1], rd); l.addColorStop(0, t.red + 'AA'); l.addColorStop(1, t.red + '00'); c.fillStyle = l; c.fillRect(p[0] - rd, p[1] - rd, rd * 2, rd * 2); } }
}
