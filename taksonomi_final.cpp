#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <limits>
#include <algorithm>
#include <cctype>
#include <stdexcept>
using namespace std;

#define MAX_NODE 15

// =====================================================
// 1. ADT NODE: FIRST-CHILD / NEXT-SIBLING
// =====================================================
struct Node {
    string nama;
    string tingkat;
    Node* anak; // anak pertama
    Node* adik; // saudara berikutnya
};

Node* root = NULL;

const string TINGKAT[] = {
    "Kingdom", "Filum", "Kelas", "Ordo",
    "Famili", "Genus", "Spesies"
};
const int JUMLAH_TINGKAT = 7;

// =====================================================
// 2. FUNGSI BANTU
// =====================================================
string trim(const string& s) {
    size_t awal = s.find_first_not_of(" \t\r\n");
    if (awal == string::npos) return "";
    size_t akhir = s.find_last_not_of(" \t\r\n");
    return s.substr(awal, akhir - awal + 1);
}

string hurufKecil(string s) {
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return s;
}

bool samaTanpaKapital(const string& a, const string& b) {
    return hurufKecil(trim(a)) == hurufKecil(trim(b));
}

int indeksTingkat(const string& tingkat) {
    for (int i = 0; i < JUMLAH_TINGKAT; ++i)
        if (samaTanpaKapital(tingkat, TINGKAT[i])) return i;
    return -1;
}

Node* buatNode(const string& nama, const string& tingkat) {
    Node* baru = new Node;
    baru->nama = trim(nama);
    baru->tingkat = TINGKAT[indeksTingkat(tingkat)];
    baru->anak = NULL;
    baru->adik = NULL;
    return baru;
}

void tambahAnak(Node* induk, Node* anak) {
    if (!induk || !anak) return;
    anak->adik = NULL;
    if (!induk->anak) {
        induk->anak = anak;
        return;
    }
    Node* bantu = induk->anak;
    while (bantu->adik) bantu = bantu->adik;
    bantu->adik = anak;
}

int hitungNode(Node* node) {
    if (!node) return 0;
    int jumlah = 1;
    for (Node* c = node->anak; c; c = c->adik)
        jumlah += hitungNode(c);
    return jumlah;
}

Node* cariNode(Node* node, const string& nama) {
    if (!node) return NULL;
    if (samaTanpaKapital(node->nama, nama)) return node;
    Node* hasil = cariNode(node->anak, nama);
    if (hasil) return hasil;
    return cariNode(node->adik, nama);
}

int tinggiTree(Node* node) {
    if (!node) return -1;
    int maks = -1;
    for (Node* c = node->anak; c; c = c->adik)
        maks = max(maks, tinggiTree(c));
    return maks + 1;
}

int hitungDaun(Node* node) {
    if (!node) return 0;
    if (!node->anak) return 1;
    int jumlah = 0;
    for (Node* c = node->anak; c; c = c->adik)
        jumlah += hitungDaun(c);
    return jumlah;
}

void hapusSemua(Node* node) {
    if (!node) return;
    Node* c = node->anak;
    while (c) {
        Node* berikut = c->adik;
        hapusSemua(c);
        c = berikut;
    }
    delete node;
}

// =====================================================
// 3. DATA AWAL (14 NODE)
// =====================================================
void buatDataAwal() {
    root = buatNode("Animalia", "Kingdom");

    Node* chordata = buatNode("Chordata", "Filum");
    Node* arthropoda = buatNode("Arthropoda", "Filum");
    tambahAnak(root, chordata);
    tambahAnak(root, arthropoda);

    Node* mammalia = buatNode("Mammalia", "Kelas");
    Node* aves = buatNode("Aves", "Kelas");
    Node* reptilia = buatNode("Reptilia", "Kelas");
    Node* insecta = buatNode("Insecta", "Kelas");
    tambahAnak(chordata, mammalia);
    tambahAnak(chordata, aves);
    tambahAnak(chordata, reptilia);
    tambahAnak(arthropoda, insecta);

    Node* carnivora = buatNode("Carnivora", "Ordo");
    Node* primata = buatNode("Primata", "Ordo");
    Node* elang = buatNode("Elang", "Spesies");
    Node* komodo = buatNode("Komodo", "Spesies");
    Node* kupu = buatNode("Kupu-kupu", "Spesies");
    tambahAnak(mammalia, carnivora);
    tambahAnak(mammalia, primata);
    tambahAnak(aves, elang);
    tambahAnak(reptilia, komodo);
    tambahAnak(insecta, kupu);

    tambahAnak(carnivora, buatNode("Singa", "Spesies"));
    tambahAnak(primata, buatNode("Manusia", "Spesies"));
}

// =====================================================
// 4. TAMPILAN TREE DAN DFS PREORDER (Nadya)
// =====================================================
void tampilTree(Node* node, int level = 0) {
    if (!node) return;
    for (int i = 0; i < level; ++i) cout << "   ";
    cout << "|-- " << node->nama << " (" << node->tingkat << ")\n";
    for (Node* c = node->anak; c; c = c->adik)
        tampilTree(c, level + 1);
}

void DFS(Node* node) {
    if (!node) return;
    cout << node->nama << " (" << node->tingkat << ")\n";
    DFS(node->anak);
    DFS(node->adik);
}

// =====================================================
// 5. QUEUE LINKED LIST DAN BFS LEVEL ORDER
// =====================================================
struct ElemQueue {
    Node* data;
    int level;
    ElemQueue* next;
};

struct Queue {
    ElemQueue* front;
    ElemQueue* rear;
    int jumlah;
};

void initQueue(Queue& q) {
    q.front = NULL;
    q.rear = NULL;
    q.jumlah = 0;
}

bool isEmpty(const Queue& q) {
    return q.front == NULL;
}

void enqueue(Queue& q, Node* data, int level) {
    ElemQueue* baru = new ElemQueue;
    baru->data = data;
    baru->level = level;
    baru->next = NULL;
    if (isEmpty(q)) q.front = baru;
    else q.rear->next = baru;
    q.rear = baru;
    ++q.jumlah;
}

bool dequeue(Queue& q, Node*& data, int& level) {
    if (isEmpty(q)) return false;
    ElemQueue* hapus = q.front;
    data = hapus->data;
    level = hapus->level;
    q.front = q.front->next;
    if (!q.front) q.rear = NULL;
    delete hapus;
    --q.jumlah;
    return true;
}

void bersihkanQueue(Queue& q) {
    Node* data;
    int level;
    while (dequeue(q, data, level)) {}
}

void BFS(Node* awal) {
    if (!awal) {
        cout << "Tree kosong.\n";
        return;
    }
    Queue q;
    initQueue(q);
    enqueue(q, awal, 0);

    while (!isEmpty(q)) {
        int banyakLevel = q.jumlah;
        Node* node;
        int level;
        bool pertama = true;
        cout << "Level " << q.front->level << ": ";
        for (int i = 0; i < banyakLevel; ++i) {
            dequeue(q, node, level);
            if (!pertama) cout << ", ";
            cout << node->nama << " (" << node->tingkat << ")";
            pertama = false;
            for (Node* c = node->anak; c; c = c->adik)
                enqueue(q, c, level + 1);
        }
        cout << '\n';
    }
    bersihkanQueue(q);
}

// =====================================================
// 6. PENCARIAN NAMA DAN JALUR KLASIFIKASI
// =====================================================
bool cariJalur(Node* node, const string& target, string jalur[], int& panjang) {
    if (!node) return false;
    jalur[panjang++] = node->nama;
    if (samaTanpaKapital(node->nama, target)) return true;
    for (Node* c = node->anak; c; c = c->adik) {
        if (cariJalur(c, target, jalur, panjang)) return true;
    }
    --panjang;
    return false;
}

void menuCari() {
    string target, jalur[ MAX_NODE + 1 ];
    int panjang = 0;
    cout << "Masukkan nama takson/hewan: ";
    getline(cin, target);
    if (trim(target).empty()) {
        cout << "Nama tidak boleh kosong.\n";
        return;
    }
    if (cariJalur(root, target, jalur, panjang)) {
        cout << "Data ditemukan.\nJalur klasifikasi: ";
        for (int i = 0; i < panjang; ++i) {
            if (i) cout << " -> ";
            cout << jalur[i];
        }
        cout << '\n';
    } else cout << "Data tidak ditemukan.\n";
}

// =====================================================
// 7. MENAMPILKAN SPESIES DI BAWAH KLASIFIKASI (BFS)
// =====================================================
void tampilSpesies(Node* awal) {
    if (!awal) return;
    Queue q;
    initQueue(q);
    enqueue(q, awal, 0);
    bool ditemukan = false;
    while (!isEmpty(q)) {
        Node* node;
        int level;
        dequeue(q, node, level);
        if (node->tingkat == "Spesies") {
            cout << "- " << node->nama << '\n';
            ditemukan = true;
        }
        for (Node* c = node->anak; c; c = c->adik)
            enqueue(q, c, level + 1);
    }
    if (!ditemukan) cout << "Tidak ada spesies di bawah klasifikasi tersebut.\n";
    bersihkanQueue(q);
}

void menuSpesies() {
    string nama;
    cout << "Masukkan nama klasifikasi: ";
    getline(cin, nama);
    Node* node = cariNode(root, nama);
    if (!node) {
        cout << "Klasifikasi tidak ditemukan.\n";
        return;
    }
    cout << "Daftar spesies di bawah " << node->nama << ":\n";
    tampilSpesies(node);
}

// =====================================================
// 8. TAMBAH TAKSON DENGAN VALIDASI TINGKAT
// =====================================================
void menuTambah() {
    if (hitungNode(root) >= MAX_NODE) {
        cout << "Tree sudah mencapai batas maksimal 15 node.\n";
        return;
    }

    string nama, tingkat, induk;
    cout << "Nama takson baru: ";
    getline(cin, nama);
    nama = trim(nama);
    if (nama.empty()) {
        cout << "Nama tidak boleh kosong.\n";
        return;
    }
    if (cariNode(root, nama)) {
        cout << "Nama takson sudah digunakan.\n";
        return;
    }

    cout << "Tingkat (Kingdom/Filum/Kelas/Ordo/Famili/Genus/Spesies): ";
    getline(cin, tingkat);
    int idx = indeksTingkat(tingkat);
    if (idx <= 0) {
        cout << "Tingkat tidak valid. Kingdom hanya boleh menjadi root.\n";
        return;
    }

    cout << "Nama induk: ";
    getline(cin, induk);
    Node* parent = cariNode(root, induk);
    if (!parent) {
        cout << "Node induk tidak ditemukan.\n";
        return;
    }
    int idxInduk = indeksTingkat(parent->tingkat);
    if (idxInduk != idx - 1) {
        cout << "Tingkat induk tidak sesuai. Induk harus berada satu tingkat di atas "
             << TINGKAT[idx] << ".\n";
        return;
    }

    tambahAnak(parent, buatNode(nama, TINGKAT[idx]));
    cout << "Takson berhasil ditambahkan.\n";
}

// =====================================================
// 9. HAPUS TAKSON BESERTA SELURUH SUBTREE (nadya)
// =====================================================
void hapusSubtree(Node* node) {
    if (!node) return;
    Node* c = node->anak;
    while (c) {
        Node* berikut = c->adik;
        hapusSubtree(c);
        c = berikut;
    }
    delete node;
}

bool hapusNode(Node* induk, const string& target) {
    if (!induk) return false;
    Node* sebelumnya = NULL;
    Node* sekarang = induk->anak;
    while (sekarang) {
        if (samaTanpaKapital(sekarang->nama, target)) {
            if (sebelumnya) sebelumnya->adik = sekarang->adik;
            else induk->anak = sekarang->adik;
            sekarang->adik = NULL;
            hapusSubtree(sekarang);
            return true;
        }
        if (hapusNode(sekarang, target)) return true;
        sebelumnya = sekarang;
        sekarang = sekarang->adik;
    }
    return false;
}

void menuHapus() {
    string nama;
    cout << "Masukkan nama takson yang akan dihapus (beserta turunannya): ";
    getline(cin, nama);
    if (samaTanpaKapital(root->nama, nama)) {
        cout << "Root (Animalia) tidak dapat dihapus.\n";
        return;
    }
    if (!cariNode(root, nama)) {
        cout << "Takson tidak ditemukan.\n";
        return;
    }
    if (hapusNode(root, nama))
        cout << "Takson dan seluruh subtree berhasil dihapus.\n";
    else
        cout << "Penghapusan gagal.\n";
}

// =====================================================
// 10. STATISTIK TREE
// =====================================================
void menuStatistik() {
    cout << "\n===== STATISTIK TREE =====\n";
    cout << "Jumlah node : " << hitungNode(root) << '\n';
    cout << "Tinggi tree : " << tinggiTree(root) << " (sisi/edge)\n";
    cout << "Jumlah daun : " << hitungDaun(root) << '\n';
}

// =====================================================
// 11. SIMPAN DAN MUAT FILE TXT
// Format tiap baris: kedalaman|tingkat|nama
// =====================================================
void simpanTree(Node* node, ofstream& file, int level = 0) {
    if (!node) return;
    file << level << '|' << node->tingkat << '|' << node->nama << '\n';
    for (Node* c = node->anak; c; c = c->adik)
        simpanTree(c, file, level + 1);
}

void menuSimpan() {
    ofstream file("data_taksonomi.txt");
    if (!file.is_open()) {
        cout << "Gagal membuka file untuk penyimpanan.\n";
        return;
    }
    simpanTree(root, file);
    file.close();
    if (file.fail()) cout << "Terjadi kesalahan saat menyimpan data.\n";
    else cout << "Data berhasil disimpan ke data_taksonomi.txt.\n";
}

bool muatTreeDariFile(const string& namaFile, Node*& hasilRoot, string& pesan) {
    ifstream file(namaFile.c_str());
    if (!file.is_open()) {
        pesan = "File tidak ditemukan atau tidak dapat dibuka.";
        return false;
    }

    Node* calonRoot = NULL;
    Node* jalur[MAX_NODE + 1] = {NULL};
    string baris;
    int jumlah = 0, nomorBaris = 0;
    bool valid = true;

    while (getline(file, baris)) {
        ++nomorBaris;
        if (trim(baris).empty()) continue;
        size_t p1 = baris.find('|');
        size_t p2 = (p1 == string::npos) ? string::npos : baris.find('|', p1 + 1);
        if (p1 == string::npos || p2 == string::npos) {
            pesan = "Format file salah pada baris " + to_string(nomorBaris) + ".";
            valid = false; break;
        }

        int depth;
        try {
            string teksDepth = trim(baris.substr(0, p1));
            size_t pos = 0;
            depth = stoi(teksDepth, &pos);
            if (pos != teksDepth.size()) {
            	 throw invalid_argument("depth");
            }
        } catch (...) {
            pesan = "Kedalaman tidak valid pada baris " + to_string(nomorBaris) + ".";
            valid = false; break;
        }

        string tingkat = trim(baris.substr(p1 + 1, p2 - p1 - 1));
        string nama = trim(baris.substr(p2 + 1));
        int idx = indeksTingkat(tingkat);

        if (depth < 0 || depth > 6 || nama.empty() || idx < 0) {
            pesan = "Data tingkat/nama tidak valid pada baris " + to_string(nomorBaris) + ".";
            valid = false; break;
        }
        if (++jumlah > MAX_NODE) {
            pesan = "Jumlah node dalam file melebihi batas maksimal 15.";
            valid = false; break;
        }
        if (cariNode(calonRoot, nama)) {
            pesan = "Nama node ganda dalam file: " + nama;
            valid = false; break;
        }

        Node* baru = buatNode(nama, tingkat);
        if (depth == 0) {
            if (calonRoot || idx != 0) {
                delete baru;
                pesan = "File harus memiliki tepat satu root Kingdom.";
                valid = false; break;
            }
            calonRoot = baru;
            jalur[0] = baru;
        } else {
            if (!calonRoot || depth > jumlah - 1 || !jalur[depth - 1]) {
                delete baru;
                pesan = "Urutan hierarki file tidak valid pada baris " + to_string(nomorBaris) + ".";
                valid = false; break;
            }
            Node* parent = jalur[depth - 1];
            if (indeksTingkat(parent->tingkat) != idx - 1) {
                delete baru;
                pesan = "Tingkat induk-anak tidak sesuai pada baris " + to_string(nomorBaris) + ".";
                valid = false; break;
            }
            tambahAnak(parent, baru);
            jalur[depth] = baru;
            for (int k = depth + 1; k <= MAX_NODE; ++k) jalur[k] = NULL;
        }
    }
    file.close();

    if (!valid || !calonRoot) {
        hapusSemua(calonRoot);
        if (valid) pesan = "File kosong.";
        return false;
    }
    hasilRoot = calonRoot;
    pesan = "Data berhasil dimuat.";
    return true;
}

void menuMuat() {
    string namaFile;
    cout << "Nama file (default data_taksonomi.txt): ";
    getline(cin, namaFile);
    namaFile = trim(namaFile);
    if (namaFile.empty()) namaFile = "data_taksonomi.txt";

    Node* dataBaru = NULL;
    string pesan;
    if (!muatTreeDariFile(namaFile, dataBaru, pesan)) {
        cout << "Gagal memuat: " << pesan << '\n';
        return;
    }
    hapusSemua(root);
    root = dataBaru;
    cout << pesan << '\n';
}

// =====================================================
// 12. MENU UTAMA
// =====================================================
int main() {
    buatDataAwal();
    int pilihan;

    do {
        cout << "\n============================================\n";
        cout << "     SISTEM KLASIFIKASI TAKSONOMI HEWAN\n";
        cout << "============================================\n";
        cout << "1. Tampilkan pohon klasifikasi\n";
        cout << "2. Penelusuran DFS (preorder)\n";
        cout << "3. Penelusuran BFS (level order)\n";
        cout << "4. Cari takson dan jalur klasifikasi\n";
        cout << "5. Tambah takson\n";
        cout << "6. Hapus takson beserta subtree\n";
        cout << "7. Tampilkan spesies di bawah klasifikasi\n";
        cout << "8. Statistik tree\n";
        cout << "9. Simpan data ke TXT\n";
        cout << "10. Muat data dari TXT\n";
        cout << "11. Keluar\n";
        cout << "============================================\n";
        cout << "Pilih menu: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input harus berupa angka.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (pilihan) {
            case 1:
                cout << "\n===== POHON KLASIFIKASI =====\n";
                tampilTree(root);
                break;
            case 2:
                cout << "\n===== HASIL DFS PREORDER =====\n";
                DFS(root);
                break;
            case 3:
                cout << "\n===== HASIL BFS LEVEL ORDER =====\n";
                BFS(root);
                break;
            case 4: menuCari(); break;
            case 5: menuTambah(); break;
            case 6: menuHapus(); break;
            case 7: menuSpesies(); break;
            case 8: menuStatistik(); break;
            case 9: menuSimpan(); break;
            case 10: menuMuat(); break;
            case 11: cout << "Terima kasih! Program selesai.\n"; break;
            default: cout << "Pilihan tidak tersedia.\n";
        }
    } while (pilihan != 11);

    hapusSemua(root);
    root = NULL;
    return 0;
}
