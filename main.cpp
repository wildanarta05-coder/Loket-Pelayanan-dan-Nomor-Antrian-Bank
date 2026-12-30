#include <iostream>
#include <string>
#include "BST_Loket.h"
#include "MLL_Antrian.h"

using namespace std;

void muatdatasimulasi(listparent &lp, listbatal &lb, adrnode &root) {
    // 1. data loket (urutan sengaja acak: L03, L01, L05, L02, L04)
    infotypeparent p3 = {"L03", "Teller", "closed"};
    infotypeparent p1 = {"L01", "CS", "open"};
    infotypeparent p5 = {"L05", "CS", "open"};
    infotypeparent p2 = {"L02", "Teller", "open"};
    infotypeparent p4 = {"L04", "Prioritas", "open"};

    // masukkan ke mll (parent)
    insertfirstparent(lp, alokasiparent(p3));
    insertfirstparent(lp, alokasiparent(p1));
    insertfirstparent(lp, alokasiparent(p5));
    insertfirstparent(lp, alokasiparent(p2));
    insertfirstparent(lp, alokasiparent(p4));

    // masukkan ke bst (pakai infotypebst supaya tipe struct pasti cocok)
    infotype b3 = {"L03", "Teller", "closed"};
    infotype b1 = {"L01", "CS", "open"};
    infotype b5 = {"L05", "CS", "open"};
    infotype b2 = {"L02", "Teller", "open"};
    infotype b4 = {"L04", "Prioritas", "open"};

    inserttree(root, b3);
    inserttree(root, b1);
    inserttree(root, b5);
    inserttree(root, b2);
    inserttree(root, b4);

    // 2. data nomor antrian (child)
    insertlastchild(findparent(lp, "L01"), alokasichild({"A002", "CS-002", "08:05", "08:10", "08:17", "selesai"}));
    insertlastchild(findparent(lp, "L01"), alokasichild({"A003", "CS-003", "08:12", "08:18", "08:32", "selesai"}));
    insertlastchild(findparent(lp, "L02"), alokasichild({"B002", "TL-003", "08:15", "08:19", "08:25", "selesai"}));
    insertlastchild(findparent(lp, "L02"), alokasichild({"B003", "TL-004", "08:20", "08:26", "08:34", "selesai"}));
    insertlastchild(findparent(lp, "L04"), alokasichild({"P001", "PR-001", "08:25", "08:27", "-", "dipanggil"}));
    insertlastchild(findparent(lp, "L03"), alokasichild({"T002", "TL-005", "08:30", "-", "-", "menunggu"}));
    insertlastchild(findparent(lp, "L05"), alokasichild({"C001", "CS-004", "08:35", "-", "-", "menunggu"}));

    // 3. skenario pembatalan (otomatis masuk listbatal)
    ubahstatusantrian(lp, lb, "C001", "batal", "08:42", "Nasabah buru-buru");
}

void tampilkanmenu(int &pilihan) {
    cout << "\n============================================================" << endl;
    cout << "   sistem loket pelayanan & nomor antrian bank (mll-00 & bst)" << endl;
    cout << "============================================================" << endl;
    cout << "[manajemen mll-00]" << endl;
    cout << "  1. tambah loket baru (insert first parent + insert tree)" << endl;
    cout << "  2. tambah nomor antrian ke loket (insert last child)" << endl;
    cout << "  3. pindah / tambah relasi antrian ke loket lain" << endl;
    cout << "  4. hapus loket beserta seluruh antriannya (delete parent)" << endl;
    cout << "  5. hapus nomor antrian (delete child)" << endl;
    cout << "  6. hapus relasi tertentu (loket - nomor antrian)" << endl;
    cout << "  7. cari loket, cari antrian, & cek status relasi" << endl;
    cout << "  8. tampilkan seluruh loket beserta antriannya" << endl;
    cout << "  9. tampilkan seluruh antrian beserta loketnya" << endl;
    cout << " 10. hitung jumlah antrian per loket & jumlah loket per antrian" << endl;
    cout << "\n[manajemen bst (key: id loket)]" << endl;
    cout << " 11. cari loket pada bst" << endl;
    cout << " 12. hapus node pada bst (uji daun / 1 anak / 2 anak)" << endl;
    cout << " 13. traversal bst (in-order, pre-order, post-order)" << endl;
    cout << " 14. statistik bst (min, max, tinggi pohon, jumlah node)" << endl;
    cout << "\n[fungsionalitas khusus & saran topik 5]" << endl;
    cout << " 15. tampilkan antrian (dipanggil, selesai, menunggu)" << endl;
    cout << " 16. ubah status nomor antrian (menunggu/dipanggil/selesai/batal)" << endl;
    cout << " 17. tampilkan daftar nomor antrian per loket hari ini" << endl;
    cout << " 18. tampilkan waktu tunggu & durasi layanan per loket" << endl;
    cout << " 19. [saran 1] riwayat nomor antrian batal" << endl;
    cout << " 20. [saran 2] rekap kinerja loket (durasi < 10 menit)" << endl;
    cout << "  0. keluar" << endl;
    cout << "------------------------------------------------------------" << endl;
    cout << "pilih menu: ";
    cin >> pilihan;
}

int main() {
    listparent lp;
    listbatal lb;
    adrnode roottree;

    createlistparent(lp);
    createlistbatal(lb);
    createtree(roottree);

    muatdatasimulasi(lp, lb, roottree);

    int pilihan = -1;
    while (pilihan != 0) {
        tampilkanmenu(pilihan);

        if (pilihan == 1) {
            infotypeparent loketbaru;
            cout << "id loket (contoh l04)          : ";
            cin >> loketbaru.idloket;
            cout << "jenis loket (cs/teller)        : ";
            cin >> loketbaru.jenisloket;
            cout << "status loket (open/closed)     : ";
            cin >> loketbaru.statusloket;

            if (findparent(lp, loketbaru.idloket) != nullptr) {
                cout << "  [!] id loket sudah terdaftar." << endl;
            } else {
                insertfirstparent(lp, alokasiparent(loketbaru));
                inserttree(roottree, {loketbaru.idloket, loketbaru.jenisloket, loketbaru.statusloket});
                cout << "  [ok] loket " << loketbaru.idloket << " berhasil ditambahkan." << endl;
            }
        } else if (pilihan == 2) {
            string idloket;
            cout << "masukkan id loket tujuan       : ";
            cin >> idloket;
            adrparent p = findparent(lp, idloket);
            if (p == nullptr) {
                cout << "  [!] loket tidak ditemukan." << endl;
            } else if (p->info.statusloket == "closed") {
                cout << "  [!] loket sedang closed, tidak dapat menerima antrian baru." << endl;
            } else {
                infotypechild antribaru;
                cout << "id antrian (contoh a07)        : ";
                cin >> antribaru.id;
                if (findchild(lp, antribaru.id) != nullptr) {
                    cout << "  [!] id antrian sudah ada." << endl;
                } else {
                    cout << "kode antrian (contoh cs-004)   : ";
                    cin >> antribaru.kodeantrian;
                    cout << "waktu cetak tiket (hh:mm)      : ";
                    cin >> antribaru.waktucetak;
                    antribaru.waktupanggil = "-";
                    antribaru.waktuselesai = "-";
                    antribaru.status = "menunggu";

                    insertlastchild(p, alokasichild(antribaru));
                    cout << "  [ok] antrian " << antribaru.kodeantrian << " ditambahkan ke loket " << idloket << "." << endl;
                }
            }
        } else if (pilihan == 3) {
            string idantrian, idlokettujuan;
            cout << "id antrian yang direlasikan    : ";
            cin >> idantrian;
            cout << "id loket tujuan                : ";
            cin >> idlokettujuan;
            if (tambahataupindahrelasi(lp, idlokettujuan, idantrian)) {
                cout << "  [ok] relasi antrian " << idantrian << " berhasil dihubungkan ke loket " << idlokettujuan << "." << endl;
            } else {
                cout << "  [!] gagal memindahkan relasi (pastikan id valid dan loket tujuan berbeda)." << endl;
            }
        } else if (pilihan == 4) {
            string idloket;
            cout << "id loket yang dihapus          : ";
            cin >> idloket;
            if (deleteparent(lp, idloket)) {
                deletetree(roottree, idloket);
                cout << "  [ok] loket " << idloket << " beserta seluruh antriannya berhasil dihapus." << endl;
            } else {
                cout << "  [!] loket tidak ditemukan." << endl;
            }
        } else if (pilihan == 5) {
            string idantrian;
            cout << "id antrian yang dihapus        : ";
            cin >> idantrian;
            if (deletechild(lp, idantrian)) {
                cout << "  [ok] antrian " << idantrian << " beserta relasinya berhasil dihapus." << endl;
            } else {
                cout << "  [!] antrian tidak ditemukan." << endl;
            }
        } else if (pilihan == 6) {
            string idloket, idantrian;
            cout << "id loket                       : ";
            cin >> idloket;
            cout << "id antrian                     : ";
            cin >> idantrian;
            if (deleterelasi(lp, idloket, idantrian)) {
                cout << "  [ok] relasi antara " << idloket << " dan " << idantrian << " berhasil dihapus." << endl;
            } else {
                cout << "  [!] relasi tidak ditemukan." << endl;
            }
        } else if (pilihan == 7) {
            string idloket, idantrian;
            cout << "id loket yang dicari           : ";
            cin >> idloket;
            cout << "id antrian yang dicari         : ";
            cin >> idantrian;

            adrparent p = findparent(lp, idloket);
            adrchild c = findchild(lp, idantrian);

            if (p != nullptr) {
                cout << "  -> parent ditemukan: " << p->info.idloket << " (" << p->info.jenisloket << ", " << p->info.statusloket << ")" << endl;
            } else {
                cout << "  -> parent " << idloket << " tidak ditemukan." << endl;
            }

            if (c != nullptr) {
                cout << "  -> child ditemukan : " << c->info.id << " [" << c->info.kodeantrian << "] - status: " << c->info.status << endl;
            } else {
                cout << "  -> child " << idantrian << " tidak ditemukan." << endl;
            }

            if (isrelated(lp, idloket, idantrian)) {
                cout << "  -> status relasi   : saling berelasi." << endl;
            } else {
                cout << "  -> status relasi   : tidak berelasi." << endl;
            }
        } else if (pilihan == 8) {
            showallparentwithchild(lp);
        } else if (pilihan == 9) {
            showallchildwithparent(lp);
        } else if (pilihan == 10) {
            string idloket, idantrian;
            cout << "masukkan id loket              : ";
            cin >> idloket;
            int jmlchild = countchildofparent(lp, idloket);
            if (jmlchild == -1) {
                cout << "  -> loket " << idloket << " tidak ditemukan." << endl;
            } else {
                cout << "  -> jumlah antrian pada loket " << idloket << " : " << jmlchild << endl;
            }

            cout << "masukkan id antrian            : ";
            cin >> idantrian;
            int jmlparent = countparentofchild(lp, idantrian);
            cout << "  -> jumlah loket yang melayani " << idantrian << " : " << jmlparent << endl;
        } else if (pilihan == 11) {
            string idloket;
            cout << "cari id loket di bst           : ";
            cin >> idloket;
            adrnode hasil = searchtree(roottree, idloket);
            if (hasil != nullptr) {
                cout << "  [ok] ditemukan di bst -> id: " << hasil->info.idloket
                     << " | jenis: " << hasil->info.jenisloket
                     << " | status: " << hasil->info.statusloket << endl;
            } else {
                cout << "  [!] node " << idloket << " tidak ditemukan pada bst." << endl;
            }
        } else if (pilihan == 12) {
            string idloket;
            cout << "id loket yang dihapus dari bst : ";
            cin >> idloket;
            if (searchtree(roottree, idloket) != nullptr) {
                deletetree(roottree, idloket);
                cout << "  [ok] node " << idloket << " berhasil dihapus dari bst." << endl;
            } else {
                cout << "  [!] node tidak ditemukan pada bst." << endl;
            }
        } else if (pilihan == 13) {
            cout << "\n--- in-order traversal ---" << endl;
            inordertree(roottree);
            cout << "\n--- pre-order traversal ---" << endl;
            preordertree(roottree);
            cout << "\n--- post-order traversal ---" << endl;
            postordertree(roottree);
        } else if (pilihan == 14) {
            if (roottree == nullptr) {
                cout << "  [!] pohon bst masih kosong." << endl;
            } else {
                adrnode minnode = findmintree(roottree);
                adrnode maxnode = findmaxtree(roottree);
                cout << "  -> key minimum (id loket) : " << minnode->info.idloket << endl;
                cout << "  -> key maksimum (id loket): " << maxnode->info.idloket << endl;
                cout << "  -> tinggi pohon bst       : " << heighttree(roottree) << endl;
                cout << "  -> jumlah total node bst  : " << countnodestree(roottree) << endl;
            }
        } else if (pilihan == 15) {
            tampilkanantrianbystatus(lp);
        } else if (pilihan == 16) {
            string idantrian, statusbaru, waktuinput, alasan;
            cout << "id antrian                     : ";
            cin >> idantrian;
            cout << "status baru (menunggu/dipanggil/selesai/batal): ";
            cin >> statusbaru;
            cout << "waktu pencatatan (hh:mm)       : ";
            cin >> waktuinput;
            alasan = "-";
            if (statusbaru == "batal") {
                cout << "alasan pembatalan              : ";
                cin.ignore();
                getline(cin, alasan);
            }
            if (ubahstatusantrian(lp, lb, idantrian, statusbaru, waktuinput, alasan)) {
                cout << "  [ok] status antrian " << idantrian << " diubah menjadi '" << statusbaru << "'." << endl;
            } else {
                cout << "  [!] gagal memperbarui status (cek id antrian atau format status)." << endl;
            }
        } else if (pilihan == 17) {
            string idloket;
            cout << "masukkan id loket              : ";
            cin >> idloket;
            tampilkanantrianperloket(lp, idloket);
        } else if (pilihan == 18) {
            tampilkanwaktutunggudandurasi(lp);
        } else if (pilihan == 19) {
            tampilkanriwayatbatal(lb);
        } else if (pilihan == 20) {
            tampilkanrekapkinerjaloket(lp);
        } else if (pilihan == 0) {
            cout << "program selesai." << endl;
        } else {
            cout << "  [!] pilihan menu tidak valid." << endl;
        }
    }

    return 0;
}


