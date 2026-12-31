# Buletin Epid Segamat

App web (PWA) untuk menjana buletin epidemiologi mingguan PKD Segamat daripada line listing. Boleh dipasang di Android, Windows dan iPhone.

**Buka app:** https://syaifularis.github.io/buletin-epid-segamat/

## Pasang di Windows

Buka app dalam Edge atau Chrome, tekan **Pasang app** di bahagian atas dan ikut arahan.

## Setiap minggu

1. Buka **Kemas kini** dan pilih 5 fail serentak: eDengue (Kes Daftar), Epid 203, reten melioidosis, AGE-M.E dan PUI MERS-CoV.
2. Tekan **Jana buletin** dan semak senarai **Semakan data**.
3. Pilih salah satu daripada 26 templat (6 foto, 10 bergambar adegan, 10 organisma 3D), sunting teks jika perlu, kemudian tekan **PowerPoint**, **PDF** atau **Gambar**.
   Klik mana-mana halaman untuk menukar gambarnya, termasuk dengan gambar anda sendiri (disimpan dalam peranti sahaja).

## Poster lokaliti denggi

Tab **Lokaliti denggi** menjana poster kawasan kes dengan 26 latar bergambar. Senarai lokaliti dan tarikh diisi daripada line listing eDengue minggu semasa dan boleh diubah. Muat turun sebagai gambar, PDF atau PowerPoint.

Logo dan kod QR boleh dipilih terus dalam app (tab Lokaliti denggi atau Tetapan) dan disimpan dalam peranti.

## Data daripada app lain

Jika app Denggi Segamat dan Situasi PBJ Segamat sudah dikemas kini dalam pelayar yang sama, tekan **Ambil daripada app Denggi dan app PBJ**.

## Privasi

Fail dibaca dalam peranti sahaja. App hanya menyimpan kiraan agregat, nama lokaliti kes minggu semasa dan tetapan. Nama, No. K/P, telefon dan alamat pesakit tidak disimpan. **Jangan muat naik line listing ke repo ini.**

## Fail

- `js/denggi.js`, `js/pbj.js`: pembaca fail, sama seperti app Denggi dan app PBJ
- `js/model.js`: penyatuan data dan pemilihan isu utama
- `js/halaman.js`: susun atur halaman; `js/tema.js`: 26 templat dan komposit latar; `js/adegan.js`: senarai gambar adegan, Peta 3D dan Kota Statistik yang dilukis daripada data; `js/poster.js`: kandungan poster; `js/lokaliti.js`: poster lokaliti denggi dan 20 latarnya
- `js/lukis.js`: pratonton dan PDF; `js/pptx.js`: PowerPoint
- `data/asas-buletin.json`: contoh ME 50/2026, siri mingguan dan paras. Siri 2025 dan paras dianggar daripada imej carta buletin.
- `img/`: logo, kod QR dan senarai penyakit wajib notifikasi (`kkm.png`, `membantu.png`, `rakan.png`, `qr-fb.png`, `qr-tiktok.png`, `notifikasi.jpg`). App tetap berfungsi tanpa fail ini.
- `alat/`: sumber ilustrasi 3D
- Naikkan `CACHE` dalam `sw.js` setiap kali kod berubah.

Uji setempat: `python3 -m http.server`

PptxGenJS 4.0.1 (MIT) dan jsPDF 4.2.1 (MIT), masing-masing dengan satu tampalan kecil; read-excel-file (MIT); Phosphor Icons (MIT); fon Anton dan Carlito (OFL).
- `img/foto-*.jpg`: enam foto templat. Jika fail tiada, templat foto disembunyikan dan butang "Tambah foto templat" muncul.
