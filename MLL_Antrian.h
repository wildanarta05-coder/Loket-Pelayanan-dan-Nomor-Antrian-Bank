#ifndef MLL_ANTRIAN_H_INCLUDED
#define MLL_ANTRIAN_H_INCLUDED
#include <iostream>
#include <string>
using namespace std;

struct loket {
    string idloket;
    string jenisloket;
    string statusloket;
};

struct nomorantrian {
    string id;
    string kodeantrian;
    string waktucetak;
    string waktupanggil;
    string waktuselesai;
    string status;
};

struct riwayatbatal {
    string idantrian;
    string kodeantrian;
    string idloket;
    string waktubatal;
    string keterangan;
};

typedef loket infotypeparent;
typedef nomorantrian infotypechild;

typedef struct elmparent *adrparent;
typedef struct elmchild *adrchild;
typedef struct elmbatal *adrbatal;

struct elmchild {
    infotypechild info;
    adrchild next;
};

struct elmparent {
    infotypeparent info;
    adrparent next;
    adrchild firstchild;
};

struct listparent {
    adrparent first;
};

struct elmbatal {
    riwayatbatal info;
    adrbatal next;
};

struct listbatal {
    adrbatal first;
};

void createlistparent(listparent &lp);
void createlistbatal(listbatal &lb);
adrparent alokasiparent(infotypeparent x);
adrchild alokasichild(infotypechild x);
void insertfirstparent(listparent &lp, adrparent p);
void insertlastchild(adrparent p, adrchild c);
bool tambahataupindahrelasi(listparent &lp, string idlokettujuan, string idantrian);
bool deleteparent(listparent &lp, string idloket);
bool deletechild(listparent &lp, string idantrian);
bool deleterelasi(listparent &lp, string idloket, string idantrian);
adrparent findparent(listparent lp, string idloket);
adrchild findchild(listparent lp, string idantrian);
bool isrelated(listparent lp, string idloket, string idantrian);
void showallparentwithchild(listparent lp);
void showallchildwithparent(listparent lp);
int countchildofparent(listparent lp, string idloket);
int countparentofchild(listparent lp, string idantrian);
string inttostring(int angka);
int waktukemenit(string hhmm);
string padkolom(string teks, int lebar);
void tampilkanantrianbystatus(listparent lp);
bool ubahstatusantrian(listparent &lp, listbatal &lb, string idantrian, string statusbaru, string waktuinput, string alasanbatal);
void tampilkanantrianperloket(listparent lp, string idloket);
void tampilkanwaktutunggudandurasi(listparent lp);
void tampilkanriwayatbatal(listbatal lb);
void tampilkanrekapkinerjaloket(listparent lp);

#endif

#endif // MLL_ANTRIAN_H_INCLUDED
