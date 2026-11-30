# 🪖 PUBG BATTLEGROUNDS: LOOTING & INVENTORY MANAGEMENT SYSTEM
> **Tugas Besar Struktur Data** &bull; Implementasi Struktur Data Linier (*Doubly Linked List*) & Nonlinier (*Multi Linked List*) Menggunakan Bahasa C/C++ Murni dengan Antarmuka Konsol dan Web GUI (HTML/CSS/JS).

---

## 📌 DAFTAR ISI
1. [Tentang Proyek](#-tentang-proyek)
2. [Bahasa & Teknologi yang Digunakan](#-bahasa--teknologi-yang-digunakan)
3. [Penjelasan Struktur Data Utama](#-penjelasan-struktur-data-utama)
   - [Doubly Linked List: Letak & Fungsinya](#1-doubly-linked-list-dll---struktur-data-linier)
   - [Multi Linked List: Letak & Fungsinya](#2-multi-linked-list-mll---struktur-data-nonlinier)
4. [Penjelasan Seluruh Folder & Setiap Berkas](#-penjelasan-seluruh-folder--setiap-berkas)
5. [Fitur Inovasi: Live Memory & Pointer Tracer](#-fitur-inovasi-live-memory--pointer-tracer)
6. [Panduan Kompilasi & Menjalankan Program](#-panduan-kompilasi--menjalankan-program)

---

## 📖 TENTANG PROYEK
Proyek ini mereplikasi mekanisme inti *Looting & Inventory Management* dari game battle royale **PUBG: Battlegrounds**. Sistem difokuskan sepenuhnya pada pengelolaan inventori dan struktur data: bagaimana seorang *survivor* mengumpulkan perbekalan dari lantai tanah (*ground looting*), mengelola kapasitas ransel berdasarkan beban bobot (*weight capacity constraint*), membuang item ke lantai (*drop*), serta memasang/mencopot aksesoris pada senjata (*weapon attachments*).

Sesuai arahan revisi agar ruang lingkup tetap berfokus pada struktur data, fitur kalkulasi statistik tempur (*recoil*/*damage*) dan fitur konsumsi item medis (*heal HP*) tidak disertakan; item medis dan amunisi dikelola murni sebagai entitas *inventory* (bisa di-*loot* dan di-*drop* dengan validasi bobot tas).

Proyek ini dibangun **100% menggunakan pointer manual dan alokasi memori dinamis (`malloc`/`free`)**, tanpa menggunakan pustaka kontainer instan bawaan bahasa C++ (*no STL containers: vector, list, queue, map*) sesuai dengan standar kurikulum mata kuliah Struktur Data.

---

## 🛠️ BAHASA & TEKNOLOGI YANG DIGUNAKAN
- **Bahasa C (Standar C99)**: Digunakan untuk modul modular klasik (Bab VI Dokumen Perancangan) yang terdiri dari berkas `.h` dan `.c` terpisah untuk kompilasi terminal konsol.
- **Bahasa C++ (Standar C++17)**: Digunakan untuk implementasi inti ADT dan server HTTP mikro berkinerja tinggi.
- **POSIX Sockets API (`<sys/socket.h>`, `<netinet/in.h>`)**: Membangun server web lokal mandiri (*embedded zero-dependency HTTP server*) tanpa dependensi *library* eksternal seperti Node.js, Python, Apache, atau Nginx.
- **HTML5 & CSS3**: Membangun antarmuka pengguna visual (GUI) modern responsif bertema taktis militer PUBG (HUD *dark-mode* dengan aksen emas `#ffb81c` dan *custom scrollbar*).
- **JavaScript (Vanilla ES6+)**: Menghubungkan antarmuka GUI ke server C++ melalui *REST JSON API* secara *real-time* serta merender diagram graf pointer memori asli.

---

## 🧠 PENJELASAN STRUKTUR DATA UTAMA

### 1. Doubly Linked List (DLL) - Struktur Data Linier

#### 📍 Di Mana Letaknya?
Doubly Linked List digunakan pada 2 entitas data:
1. **`ListGround G` (Ground Loot)**: Mengelola seluruh barang yang berserakan di atas tanah di sekitar pemain.
2. **`P.bagItems` (Isi Tas Ransel / Backpack)**: Mengelola inventori barang umum yang sedang dibawa pemain di dalam tas.

#### 🎯 Mengapa Menggunakan Doubly Linked List & Apa Gunanya?
1. **Fleksibilitas Data Dinamis**:
   Jumlah barang di tanah maupun di tas selalu berubah-ubah secara acak saat pemain mengambil barang (*loot*) atau membuang barang (*drop*). Linked List mencegah batas kapasitas kaku (*array overflow*) dan mencegah pemborosan alokasi array statis yang besar di awal.
2. **Penelusuran Dua Arah (*Bidirectional Traversal*)**:
   Setiap node menyimpan pointer `next` dan `prev`. Hal ini memungkinkan pemain menjelajahi daftar barang secara maju maupun mundur saat melihat daftar inventori di antarmuka konsol maupun web.
3. **Penghapusan Node Instan $O(1)$ di Sembarang Posisi (*Arbitrary Deletion*)**:
   Di PUBG, pemain bebas mengambil barang urutan ke berapa pun di lantai (misal mengambil item ke-5 terlebih dahulu).
   - Pada **Array Statis**: Menghapus item di tengah memerlukan pergeseran elemen (*shifting*) sebesar $O(N)$.
   - Pada **Singly Linked List**: Menghapus item memerlukan penelusuran ulang dari awal list (*head*) untuk mencari node sebelumnya (*predecessor*) sebesar $O(N)$.
   - Pada **Doubly Linked List**: Karena setiap node sudah memegang alamat `P->prev` dan `P->next`, node di posisi manapun dapat dilepas secara instan dalam kompleksitas **$O(1)$**:
     ```c
     P->prev->next = P->next;
     P->next->prev = P->prev;
     ```

---

### 2. Multi Linked List (MLL) - Struktur Data Nonlinier

#### 📍 Di Mana Letaknya?
Multi Linked List digunakan pada entitas:
- **`P.equippedWeapons` (`ListWeapon`)**: Mengelola senjata primer yang sedang dipasang pemain beserta aksesoris/modifikasi (*attachments*) yang melekat pada masing-masing senjata.

#### 🎯 Mengapa Menggunakan Multi Linked List & Apa Gunanya?
1. **Representasi Hierarkis 1-ke-Banyak (*Parent-Child 1-to-N Hierarchy*)**:
   - **Parent Node (`NodeWeapon`)**: Merepresentasikan senjata induk primer (misal: M416 atau Kar98k). Senjata dihubungkan secara horizontal melalui pointer `next` (maksimal 2 senjata primer).
   - **Child Node (`NodeAttachment`)**: Setiap node senjata induk memiliki pointer khusus bernama `childMods` yang menunjuk ke *head* dari sub-list anak (rantai aksesoris terpasang: Muzzle, Scope, Magazine, Grip).
2. **Efisiensi Alokasi Memori Dinamis per Slot**:
   Senjata di PUBG memiliki jumlah slot modifikasi yang berbeda (Pistol/Shotgun 2 slot, Sniper 3 slot, Assault Rifle M416 memiliki 5 slot). Jika menggunakan array tetap (*fixed array*) di dalam struct senjata, banyak slot array kosong yang terbuang sia-sia di memori. Dengan Multi Linked List, node aksesoris anak **hanya dialokasikan ke heap memori ketika pemain benar-benar memasang aksesoris tersebut**.
3. **Operasi Kaskade Otomatis (*Cascade Unequip / Drop Operation*)**:
   Ketika senjata primer dilepas atau dibuang ke tanah, sistem melakukan penelusuran (*traversal*) sepanjang rantai node anak `childMods` untuk mencopot semua attachment ke dalam tas (atau ke tanah jika tas penuh) secara otomatis dan aman sebelum memori senjata induk dibebaskan (`free`).
4. **Validasi Duplikasi Slot Attachment**:
   Sebelum menyisipkan node anak baru ke senjata, sistem menelusuri rantai `childMods` untuk memastikan satu slot (misal `Scope` atau `Muzzle`) hanya diisi oleh satu aksesoris secara unik tanpa konflik.

---

## 📁 PENJELASAN SELURUH FOLDER & SETIAP BERKAS

Berikut rincian seluruh struktur direktori proyek beserta peran teknis dari setiap berkas:

```
Tubes_Strukdat_PUBG/
├── Makefile                     # Skrip build otomasi Make
├── pubg_gui                     # Binary executable Web GUI server (C++)
├── pubg_cli                     # Binary executable Console TUI (C)
├── README.md                    # Dokumentasi lengkap proyek ini
│
├── src/                         # KODE SUMBER BACKEND (C & C++)
│   ├── pubg_core.h              # Header ADT lengkap (Item, DLL, MLL, Player, Prototipe)
│   ├── pubg_core.cpp            # Implementasi primitif ADT & logika game PUBG
│   ├── pubg_server.cpp          # Server HTTP POSIX C++ & API Controller JSON
│   │
│   └── classic_c/               # MODUL C MURNI (SESUAI BAB VI DRAF PDF)
│       ├── boolean.h            # Definisi tipe bentukan boolean (true/false)
│       ├── item.h               # Struct item dasar (ID, Nama, Kategori, Berat, Nilai)
│       ├── ground_list.h        # Header ADT Doubly Linked List untuk ground loot
│       ├── ground_list.c        # Realisasi primitif Doubly Linked List
│       ├── weapon_mll.h         # Header ADT Multi Linked List (Senjata & Aksesoris)
│       ├── weapon_mll.c         # Realisasi primitif Multi Linked List
│       ├── inventory.h          # Header subprogram logika game PUBG
│       ├── inventory.c          # Realisasi fungsi Loot, Attach, Unequip, Drop, Heal, Cascade
│       ├── ui.h                 # Header antarmuka konsol & Live Memory Tracer
│       ├── ui.c                 # Realisasi tampilan teks berwarna ANSI & bar visual
│       └── main.c               # Program utama / loop menu interaktif konsol
│
└── web/                         # KODE SUMBER ANTARMUKA WEB GUI (HTML/CSS/JS)
    ├── index.html               # Struktur visual HUD militer PUBG responsif
    ├── style.css                # Styling CSS3 bertema gelap militer & aksen PUBG Gold
    └── app.js                   # Frontend Controller, AJAX polling, & Live Tracer Renderer
```

### Rincian Peran Masing-Masing Berkas:

| Berkas | Bahasa | Deskripsi & Kegunaan |
|:---|:---|:---|
| **`Makefile`** | GNU Make | Mengotomasi proses *compilation*, *linking*, *clean*, dan eksekusi program untuk kedua target (`pubg_gui` dan `pubg_cli`). |
| **`src/pubg_core.h`** | C/C++ Header | Berisi definisi struktur data inti: `Item`, `NodeGround` & `ListGround` (DLL), `NodeAttachment`, `NodeWeapon` & `ListWeapon` (MLL), serta `Player`. Mendukung tautan *extern "C"*. |
| **`src/pubg_core.cpp`** | C++ | Mengimplementasikan seluruh fungsi operasi primitif linked list, alokasi memori manual (`malloc`/`free`), dan algoritma permainan (pengecekan kapasitas tas, transfer node antar-list, operasi kaskade, dan simulasi pertempuran). |
| **`src/pubg_server.cpp`** | C++ | Membuka soket jaringan TCP port 8080/8085 menggunakan POSIX API. Berfungsi melayani aset web statis (HTML/CSS/JS) dan merespons endpoint JSON (`GET /api/state` dan `POST /api/action`). |
| **`src/classic_c/boolean.h`** | C Header | Menyediakan definisi tipe data boolean standar (`boolean`, `true = 1`, `false = 0`) untuk keselarasan dengan silabus praktikum. |
| **`src/classic_c/item.h`** | C Header | Mendefinisikan tipe bentukan dasar `Item` dengan atribut: `idItem`, `namaItem`, `kategori`, `weight`, dan `subType`. |
| **`src/classic_c/ground_list.h/.c`** | C | Berisi ADT Doubly Linked List murni: pembuatan list, alokasi node, pelepasan node $O(1)$, pencarian item, dan pencetakan list ke layar konsol. |
| **`src/classic_c/weapon_mll.h/.c`** | C | Berisi ADT Multi Linked List murni: penambahan senjata primer, penyisipan mod anak ke slot spesifik, validasi duplikasi slot, dan pencopotan mod anak. |
| **`src/classic_c/inventory.h/.c`** | C | Berisi logika mekanik game: `LootItem()`, `EquipAttachment()`, `UnequipAttachment()`, `DropItemToGround()`, dan `UnequipWeaponCascade()`. |
| **`src/classic_c/ui.h/.c`** | C | Mengelola tata letak tampilan teks terminal, perenderan *weight bar* dengan kode warna ANSI, serta pencetakan alamat pointer heksadesimal ke konsol. |
| **`src/classic_c/main.c`** | C | Titik masuk (*entry point*) untuk aplikasi konsol terminal dengan menu interaktif bernomor 1–6 dan 0 untuk keluar. |
| **`web/index.html`** | HTML5 | Kerangka antarmuka Web GUI bergaya PUBG: profil survivor, status bar kapasitas tas (Weight), 3 kolom utama, panel *Live Memory Tracer*, dan terminal log. |
| **`web/style.css`** | CSS3 | Desain tema gelap militer (`#0a0d14`), aksen emas PUBG (`#ffb81c`), tipografi Google Fonts *Chakra Petch* & *JetBrains Mono*, serta efek glowing pada bar indikator. |
| **`web/app.js`** | JavaScript | Mengelola komunikasi asinkronus ke server C++, memperbarui tampilan data secara reaktif, memicu aksi pemain (loot, attach, detach, drop, air drop), dan menggambar graf hubungan pointer memori. |

---

## 🔬 FITUR INOVASI: LIVE MEMORY & POINTER TRACER
Salah satu nilai tambah utama pada tugas besar ini adalah kemampuan **menginspeksi alamat memori fisik asli (*heap memory address*) secara langsung**. Dosen dan asisten praktikum dapat memvalidasi bahwa pointer saling terhubung dengan benar dan data tidak dimanipulasi dengan array statis.

### 1. Representasi Memori Doubly Linked List (Ground Loot & Bag)
```
NULL <== [0x7ffe01: Medkit] <===> [0x7ffe20: Ammo 5.56] <===> [0x7ffe40: 8x Scope] ==> NULL
```
- Setiap kotak menampilkan alamat heksadesimal asli dari pointer `NodeGround`.
- Tanda panah dua arah `<===>` membuktikan bahwa pointer `next` dan `prev` saling menunjuk timbal-balik.

### 2. Representasi Memori Multi Linked List (Equipped Weapons Hierarchy)
```
[Parent: 0x6001 (M416)] ──► [Child: 0x6080 (Compensator)] ──► [Child: 0x6090 (4x Scope)] ──► NULL
       │ (next weapon)
       ▼
[Parent: 0x6002 (Kar98k)] ──► NULL
       │
       ▼
      NULL
```
- Menunjukkan pointer `childMods` pada parent `0x6001` menunjuk ke rantai node aksesoris terpasang.
- Menunjukkan relasi vertikal antar senjata primer melalui pointer `next`.

---

## 🚀 PANDUAN KOMPILASI & MENJALANKAN PROGRAM

### Kebutuhan Sistem:
- Kompiler C/C++: `clang` / `clang++` atau `gcc` / `g++` (Mendukung C++17 dan C99).
- Sistem Operasi: macOS atau Linux (Mendukung POSIX Sockets).

---

### Cara 1: Menjalankan Modern Web GUI (HTML/CSS/JS)
```bash
# 1. Kompilasi program
make

# 2. Jalankan server Web GUI (port default: 8085)
./pubg_gui 8085
# Atau cukup ketik:
# make run
```
Setelah server berjalan, buka peramban web (*browser*) Anda pada URL:
👉 **`http://localhost:8085`**

#### Aksi Interaktif yang Dapat Dilakukan di Web GUI:
- **Looting**: Klik tombol **"⚡ Loot & Equip"** atau **"📥 Ambil (Loot)"** pada kolom *Ground Loot*.
- **Modifikasi Senjata**: Klik tombol **"🔧 Pasang ke M416"** pada item aksesoris di dalam tas ransel.
- **Copot Aksesoris**: Klik tombol **"Lepas"** pada slot attachment senjata.
- **Buang Barang**: Klik tombol **"🗑️ Buang (Drop)"** pada item di tas untuk mengembalikannya ke *Ground Loot*.
- **Air Drop**: Klik tombol **"📦 AIR DROP LOOT"** untuk memanggil peti bantuan dengan item baru ke lantai.
- **Inspeksi Heap Tracer**: Amati panel bawah *Live Memory Tracer* yang langsung memperbarui graf pointer setiap kali terjadi transaksi alokasi/dealokasi memori.

---

### Cara 2: Menjalankan Classic Terminal TUI (C Murni)
Jika Anda ingin mendemokan versi konsol teks murni sesuai Bab VI Dokumen Perancangan:
```bash
# 1. Jalankan binary CLI
./pubg_cli
# Atau cukup ketik:
# make run-cli
```
Antarmuka konsol terminal interaktif akan muncul dengan menu pilihan aksi 1–6 dan visualisasi *ANSI Weight Bar* serta *Live Memory Tracer*.

---

### Membersihkan Binary Hasil Kompilasi
```bash
make clean
```
