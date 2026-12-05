#include "loketantrian.h"

void createlistparent(listparent &lp) {
    lp.first = nullptr;
}

void createlistbatal(listbatal &lb) {
    lb.first = nullptr;
}

adrparent alokasiparent(infotypeparent x) {
    adrparent p = new elmparent;
    p->info = x;
    p->next = nullptr;
    p->firstchild = nullptr;
    return p;
}

adrchild alokasichild(infotypechild x) {
    adrchild c = new elmchild;
    c->info = x;
    c->next = nullptr;
    return c;
}

void insertfirstparent(listparent &lp, adrparent p) {
    if (p != nullptr) {
        p->next = lp.first;
        lp.first = p;
    }
}

void insertlastchild(adrparent p, adrchild c) {
    if (p != nullptr && c != nullptr) {
        c->next = nullptr;
        if (p->firstchild == nullptr) {
            p->firstchild = c;
        } else {
            adrchild q = p->firstchild;
            while (q->next != nullptr) {
                q = q->next;
            }
            q->next = c;
        }
    }
}

adrparent findparent(listparent lp, string idloket) {
    adrparent p = lp.first;
    adrparent ketemu = nullptr;
    while (p != nullptr && ketemu == nullptr) {
        if (p->info.idloket == idloket) {
            ketemu = p;
        } else {
            p = p->next;
        }
    }
    return ketemu;
}

adrchild findchild(listparent lp, string idantrian) {
    adrparent p = lp.first;
    adrchild ketemu = nullptr;
    while (p != nullptr && ketemu == nullptr) {
        adrchild c = p->firstchild;
        while (c != nullptr && ketemu == nullptr) {
            if (c->info.id == idantrian) {
                ketemu = c;
            } else {
                c = c->next;
            }
        }
        if (ketemu == nullptr) {
            p = p->next;
        }
    }
    return ketemu;
}

bool isrelated(listparent lp, string idloket, string idantrian) {
    bool berelasi = false;
    adrparent p = findparent(lp, idloket);
    if (p != nullptr) {
        adrchild c = p->firstchild;
        while (c != nullptr && !berelasi) {
            if (c->info.id == idantrian) {
                berelasi = true;
            } else {
                c = c->next;
            }
        }
    }
    return berelasi;
}

bool tambahataupindahrelasi(listparent &lp, string idlokettujuan, string idantrian) {
    bool berhasil = false;
    adrparent targetparent = findparent(lp, idlokettujuan);
    if (targetparent != nullptr) {
        adrparent p = lp.first;
        adrparent asalparent = nullptr;
        adrchild prevchild = nullptr;
        adrchild targetchild = nullptr;

        while (p != nullptr && targetchild == nullptr) {
            adrchild c = p->firstchild;
            adrchild prev = nullptr;
            while (c != nullptr && targetchild == nullptr) {
                if (c->info.id == idantrian) {
                    asalparent = p;
                    prevchild = prev;
                    targetchild = c;
                } else {
                    prev = c;
                    c = c->next;
                }
            }
            if (targetchild == nullptr) {
                p = p->next;
            }
        }

        if (targetchild != nullptr && asalparent != targetparent) {
            // lepas dari parent asal
            if (prevchild == nullptr) {
                asalparent->firstchild = targetchild->next;
            } else {
                prevchild->next = targetchild->next;
            }
            targetchild->next = nullptr;
            // hubungkan ke parent tujuan dengan insertlastchild
            insertlastchild(targetparent, targetchild);
            berhasil = true;
        }
    }
    return berhasil;
}

bool deleteparent(listparent &lp, string idloket) {
    bool berhasil = false;
    adrparent p = lp.first;
    adrparent prev = nullptr;
    bool ketemu = false;

    while (p != nullptr && !ketemu) {
        if (p->info.idloket == idloket) {
            ketemu = true;
        } else {
            prev = p;
            p = p->next;
        }
    }

    if (ketemu && p != nullptr) {
        // hapus seluruh elemen child yang berelasi dengan parent p
        while (p->firstchild != nullptr) {
            adrchild hapusc = p->firstchild;
            p->firstchild = hapusc->next;
            delete hapusc;
        }
        // lepas parent p dari listparent
        if (prev == nullptr) {
            lp.first = p->next;
        } else {
            prev->next = p->next;
        }
        delete p;
        berhasil = true;
    }
    return berhasil;
}

bool deletechild(listparent &lp, string idantrian) {
    bool berhasil = false;
    adrparent p = lp.first;

    while (p != nullptr && !berhasil) {
        adrchild c = p->firstchild;
        adrchild prev = nullptr;
        while (c != nullptr && !berhasil) {
            if (c->info.id == idantrian) {
                if (prev == nullptr) {
                    p->firstchild = c->next;
                } else {
                    prev->next = c->next;
                }
                delete c;
                berhasil = true;
            } else {
                prev = c;
                c = c->next;
            }
        }
        if (!berhasil) {
            p = p->next;
        }
    }
    return berhasil;
}

bool deleterelasi(listparent &lp, string idloket, string idantrian) {
    bool berhasil = false;
    adrparent p = findparent(lp, idloket);
    if (p != nullptr) {
        adrchild c = p->firstchild;
        adrchild prev = nullptr;
        while (c != nullptr && !berhasil) {
            if (c->info.id == idantrian) {
                if (prev == nullptr) {
                    p->firstchild = c->next;
                } else {
                    prev->next = c->next;
                }
                delete c;
                berhasil = true;
            } else {
                prev = c;
                c = c->next;
            }
        }
    }
    return berhasil;
}

string inttostring(int angka) {
    string hasil = "";
    if (angka == 0) {
        hasil = "0";
    } else {
        int n = angka;
        bool negatif = false;
        if (n < 0) {
            negatif = true;
            n = -n;
        }
        while (n > 0) {
            char digit = char('0' + (n % 10));
            hasil = digit + hasil;
            n = n / 10;
        }
        if (negatif) {
            hasil = "-" + hasil;
        }
    }
    return hasil;
}

string padkolom(string teks, int lebar) {
    string hasil = "";
    int panjang = 0;
    while (teks[panjang] != '\0') {
        panjang = panjang + 1;
    }
    int i = 0;
    while (i < lebar) {
        if (i < panjang) {
            hasil = hasil + teks[i];
        } else {
            hasil = hasil + " ";
        }
        i = i + 1;
    }
    return hasil;
}

void showallparentwithchild(listparent lp) {
    if (lp.first == nullptr) {
        cout << "  [!] data loket masih kosong." << endl;
    } else {
        adrparent p = lp.first;
        while (p != nullptr) {
            cout << "==========================================================================" << endl;
            cout << "loket: " << p->info.idloket
                 << " | jenis: " << p->info.jenisloket
                 << " | status: " << p->info.statusloket << endl;
            cout << "--------------------------------------------------------------------------" << endl;
            if (p->firstchild == nullptr) {
                cout << "  (belum ada nomor antrian pada loket ini)" << endl;
            } else {
                cout << "  " << padkolom("id", 6)
                     << padkolom("kode", 10)
                     << padkolom("cetak", 8)
                     << padkolom("panggil", 9)
                     << padkolom("selesai", 9)
                     << padkolom("status", 12) << endl;
                adrchild c = p->firstchild;
                while (c != nullptr) {
                    cout << "  " << padkolom(c->info.id, 6)
                         << padkolom(c->info.kodeantrian, 10)
                         << padkolom(c->info.waktucetak, 8)
                         << padkolom(c->info.waktupanggil, 9)
                         << padkolom(c->info.waktuselesai, 9)
                         << padkolom(c->info.status, 12) << endl;
                    c = c->next;
                }
            }
            p = p->next;
        }
        cout << "==========================================================================" << endl;
    }
}

void showallchildwithparent(listparent lp) {
    bool adachild = false;
    cout << "==================================================================================" << endl;
    cout << padkolom("id antri", 10)
         << padkolom("kode", 10)
         << padkolom("status", 12)
         << padkolom("cetak", 8)
         << padkolom("panggil", 9)
         << padkolom("selesai", 9)
         << padkolom("loket (jenis)", 20) << endl;
    cout << "----------------------------------------------------------------------------------" << endl;

    adrparent p = lp.first;
    while (p != nullptr) {
        adrchild c = p->firstchild;
        while (c != nullptr) {
            adachild = true;
            string infoloket = p->info.idloket + " (" + p->info.jenisloket + ")";
            cout << padkolom(c->info.id, 10)
                 << padkolom(c->info.kodeantrian, 10)
                 << padkolom(c->info.status, 12)
                 << padkolom(c->info.waktucetak, 8)
                 << padkolom(c->info.waktupanggil, 9)
                 << padkolom(c->info.waktuselesai, 9)
                 << padkolom(infoloket, 20) << endl;
            c = c->next;
        }
        p = p->next;
    }

    if (!adachild) {
        cout << "  [!] belum ada data nomor antrian pada loket manapun." << endl;
    }
    cout << "==================================================================================" << endl;
}

int countchildofparent(listparent lp, string idloket) {
    int jumlah = -1;
    adrparent p = findparent(lp, idloket);
    if (p != nullptr) {
        jumlah = 0;
        adrchild c = p->firstchild;
        while (c != nullptr) {
            jumlah = jumlah + 1;
            c = c->next;
        }
    }
    return jumlah;
}

int countparentofchild(listparent lp, string idantrian) {
    int jumlah = 0;
    adrchild c = findchild(lp, idantrian);
    if (c != nullptr) {
        jumlah = 1; // pada model mll-00 (1-n), 1 antrian dilayani oleh tepat 1 loket
    }
    return jumlah;
}

int waktukemenit(string hhmm) {
    int hasil = -1;
    int panjang = 0;
    while (hhmm[panjang] != '\0') {
        panjang = panjang + 1;
    }
    if (panjang == 5 && hhmm[2] == ':') {
        char j1 = hhmm[0];
        char j2 = hhmm[1];
        char m1 = hhmm[3];
        char m2 = hhmm[4];
        if (j1 >= '0' && j1 <= '9' && j2 >= '0' && j2 <= '9' &&
            m1 >= '0' && m1 <= '9' && m2 >= '0' && m2 <= '9') {
            int jam = (j1 - '0') * 10 + (j2 - '0');
            int menit = (m1 - '0') * 10 + (m2 - '0');
            if (jam >= 0 && jam <= 23 && menit >= 0 && menit <= 59) {
                hasil = jam * 60 + menit;
            }
        }
    }
    return hasil;
}

void tampilkanantrianbystatus(listparent lp) {
    string daftarstatus[3] = {"dipanggil", "selesai", "menunggu"};
    string judulstatus[3] = {
        "nomor antrian sedang dipanggil",
        "nomor antrian sudah selesai dilayani",
        "nomor antrian masih menunggu"
    };

    int i = 0;
    while (i < 3) {
        cout << "\n--- " << judulstatus[i] << " ---" << endl;
        bool ada = false;
        adrparent p = lp.first;
        while (p != nullptr) {
            adrchild c = p->firstchild;
            while (c != nullptr) {
                if (c->info.status == daftarstatus[i]) {
                    ada = true;
                    cout << "  * [" << c->info.kodeantrian << "] (id: " << c->info.id
                         << ") -> loket " << p->info.idloket << " (" << p->info.jenisloket
                         << ") | cetak: " << c->info.waktucetak
                         << " | panggil: " << c->info.waktupanggil
                         << " | selesai: " << c->info.waktuselesai << endl;
                }
                c = c->next;
            }
            p = p->next;
        }
        if (!ada) {
            cout << "  (tidak ada antrian dengan status " << daftarstatus[i] << ")" << endl;
        }
        i = i + 1;
    }
}

bool ubahstatusantrian(listparent &lp, listbatal &lb, string idantrian, string statusbaru, string waktuinput, string alasanbatal) {
    bool berhasil = false;
    adrparent p = lp.first;
    adrchild target = nullptr;
    adrparent pemilik = nullptr;

    while (p != nullptr && target == nullptr) {
        adrchild c = p->firstchild;
        while (c != nullptr && target == nullptr) {
            if (c->info.id == idantrian) {
                target = c;
                pemilik = p;
            } else {
                c = c->next;
            }
        }
        if (target == nullptr) {
            p = p->next;
        }
    }

    if (target != nullptr &&
        (statusbaru == "menunggu" || statusbaru == "dipanggil" ||
         statusbaru == "selesai" || statusbaru == "batal")) {
        target->info.status = statusbaru;
        if (statusbaru == "dipanggil") {
            target->info.waktupanggil = waktuinput;
        } else if (statusbaru == "selesai") {
            if (target->info.waktupanggil == "-") {
                target->info.waktupanggil = waktuinput;
            }
            target->info.waktuselesai = waktuinput;
        } else if (statusbaru == "batal") {
            adrbatal b = new elmbatal;
            b->info.idantrian = target->info.id;
            b->info.kodeantrian = target->info.kodeantrian;
            b->info.idloket = pemilik->info.idloket;
            b->info.waktubatal = waktuinput;
            b->info.keterangan = alasanbatal;
            b->next = nullptr;

            if (lb.first == nullptr) {
                lb.first = b;
            } else {
                adrbatal q = lb.first;
                while (q->next != nullptr) {
                    q = q->next;
                }
                q->next = b;
            }
        }
        berhasil = true;
    }
    return berhasil;
}

void tampilkanantrianperloket(listparent lp, string idloket) {
    adrparent p = findparent(lp, idloket);
    if (p == nullptr) {
        cout << "  [!] loket dengan id " << idloket << " tidak ditemukan." << endl;
    } else {
        cout << "\n=== daftar nomor antrian hari ini - loket " << p->info.idloket
             << " (" << p->info.jenisloket << " | " << p->info.statusloket << ") ===" << endl;
        if (p->firstchild == nullptr) {
            cout << "  (belum ada nomor antrian di loket ini)" << endl;
        } else {
            cout << "  " << padkolom("id", 6)
                 << padkolom("kode", 10)
                 << padkolom("cetak", 8)
                 << padkolom("panggil", 9)
                 << padkolom("selesai", 9)
                 << padkolom("status", 12) << endl;
            adrchild c = p->firstchild;
            while (c != nullptr) {
                cout << "  " << padkolom(c->info.id, 6)
                     << padkolom(c->info.kodeantrian, 10)
                     << padkolom(c->info.waktucetak, 8)
                     << padkolom(c->info.waktupanggil, 9)
                     << padkolom(c->info.waktuselesai, 9)
                     << padkolom(c->info.status, 12) << endl;
                c = c->next;
            }
        }
    }
}

void tampilkanwaktutunggudandurasi(listparent lp) {
    if (lp.first == nullptr) {
        cout << "  [!] data loket kosong." << endl;
    } else {
        adrparent p = lp.first;
        while (p != nullptr) {
            cout << "\n================================================================================" << endl;
            cout << "analisis waktu loket: " << p->info.idloket << " (" << p->info.jenisloket << ")" << endl;
            cout << "--------------------------------------------------------------------------------" << endl;
            cout << padkolom("kode", 10)
                 << padkolom("status", 11)
                 << padkolom("cetak", 7)
                 << padkolom("panggil", 9)
                 << padkolom("selesai", 9)
                 << padkolom("tunggu(mnt)", 13)
                 << padkolom("total(cetak-selesai)", 21) << endl;

            int totaltunggu = 0;
            int hitungtunggu = 0;
            int totaldurasi = 0;
            int hitungdurasi = 0;

            adrchild c = p->firstchild;
            while (c != nullptr) {
                int mcetak = waktukemenit(c->info.waktucetak);
                int mpanggil = waktukemenit(c->info.waktupanggil);
                int mselesai = waktukemenit(c->info.waktuselesai);

                string strtunggu = "-";
                string strdurasi = "-";

                if (mcetak != -1 && mpanggil != -1 && mpanggil >= mcetak) {
                    int tunggu = mpanggil - mcetak;
                    strtunggu = inttostring(tunggu) + " mnt";
                    totaltunggu = totaltunggu + tunggu;
                    hitungtunggu = hitungtunggu + 1;
                }

                if (mcetak != -1 && mselesai != -1 && mselesai >= mcetak) {
                    int durasi = mselesai - mcetak;
                    strdurasi = inttostring(durasi) + " mnt";
                    totaldurasi = totaldurasi + durasi;
                    hitungdurasi = hitungdurasi + 1;
                }

                cout << padkolom(c->info.kodeantrian, 10)
                     << padkolom(c->info.status, 11)
                     << padkolom(c->info.waktucetak, 7)
                     << padkolom(c->info.waktupanggil, 9)
                     << padkolom(c->info.waktuselesai, 9)
                     << padkolom(strtunggu, 13)
                     << padkolom(strdurasi, 21) << endl;

                c = c->next;
            }

            cout << "--------------------------------------------------------------------------------" << endl;
            if (hitungtunggu > 0) {
                cout << "  rata-rata waktu tunggu (cetak -> panggil)  : "
                     << (totaltunggu / hitungtunggu) << " menit" << endl;
            } else {
                cout << "  rata-rata waktu tunggu (cetak -> panggil)  : belum ada data" << endl;
            }

            if (hitungdurasi > 0) {
                cout << "  rata-rata total durasi (cetak -> selesai)  : "
                     << (totaldurasi / hitungdurasi) << " menit" << endl;
            } else {
                cout << "  rata-rata total durasi (cetak -> selesai)  : belum ada antrian selesai" << endl;
            }
            p = p->next;
        }
    }
}

void tampilkanriwayatbatal(listbatal lb) {
    cout << "\n=== riwayat perubahan status nomor antrian batal ===" << endl;
    if (lb.first == nullptr) {
        cout << "  (belum ada riwayat nomor antrian yang dibatalkan)" << endl;
    } else {
        cout << padkolom("id", 8)
             << padkolom("kode", 10)
             << padkolom("loket", 8)
             << padkolom("waktu batal", 13)
             << padkolom("keterangan", 30) << endl;
        cout << "---------------------------------------------------------------------" << endl;
        adrbatal b = lb.first;
        while (b != nullptr) {
            cout << padkolom(b->info.idantrian, 8)
                 << padkolom(b->info.kodeantrian, 10)
                 << padkolom(b->info.idloket, 8)
                 << padkolom(b->info.waktubatal, 13)
                 << padkolom(b->info.keterangan, 30) << endl;
            b = b->next;
        }
    }
}

void tampilkanrekapkinerjaloket(listparent lp) {
    cout << "\n=== rekap kinerja loket (durasi layanan < 10 menit) ===" << endl;
    if (lp.first == nullptr) {
        cout << "  [!] data loket kosong." << endl;
    } else {
        adrparent p = lp.first;
        while (p != nullptr) {
            int jumlahcepat = 0;
            int totalselesai = 0;
            cout << "loket " << p->info.idloket << " (" << p->info.jenisloket << "):" << endl;

            adrchild c = p->firstchild;
            while (c != nullptr) {
                if (c->info.status == "selesai") {
                    totalselesai = totalselesai + 1;
                    int mmulai = waktukemenit(c->info.waktupanggil);
                    if (mmulai == -1) {
                        mmulai = waktukemenit(c->info.waktucetak);
                    }
                    int mselesai = waktukemenit(c->info.waktuselesai);
                    if (mmulai != -1 && mselesai != -1 && mselesai >= mmulai) {
                        int durasilayanan = mselesai - mmulai;
                        if (durasilayanan < 10) {
                            jumlahcepat = jumlahcepat + 1;
                            cout << "  - " << c->info.kodeantrian << " (id: " << c->info.id
                                 << ") selesai dalam " << durasilayanan << " menit" << endl;
                        }
                    }
                }
                c = c->next;
            }
            cout << "  => total pelayanan < 10 menit: " << jumlahcepat
                 << " dari " << totalselesai << " antrian selesai." << endl;
            p = p->next;
        }
    }
}
