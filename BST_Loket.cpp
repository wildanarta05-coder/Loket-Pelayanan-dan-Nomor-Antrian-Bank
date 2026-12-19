#include "BST_Loket.h"

void createtree(adrnode &root) {
    root = nullptr;
}

adrnode allocate(infoloket x) {
    adrnode p = new node;
    p->info = x;
    p->left = nullptr;
    p->right = nullptr;
    return p;
}

void inserttree(adrnode &root, infoloket x) {
    if (root == nullptr) {
        root = allocate(x);
    } else if (x.idloket < root->info.idloket) {
        inserttree(root->left, x);
    } else if (x.idloket > root->info.idloket) {
        inserttree(root->right, x);
    }
}

adrnode searchtree(adrnode root, string idloket) {
    adrnode hasil = nullptr;
    if (root != nullptr) {
        if (idloket == root->info.idloket) {
            hasil = root;
        } else if (idloket < root->info.idloket) {
            hasil = searchtree(root->left, idloket);
        } else {
            hasil = searchtree(root->right, idloket);
        }
    }
    return hasil;
}

adrnode findmintree(adrnode root) {
    adrnode hasil = root;
    if (hasil != nullptr) {
        while (hasil->left != nullptr) {
            hasil = hasil->left;
        }
    }
    return hasil;
}

adrnode findmaxtree(adrnode root) {
    adrnode hasil = root;
    if (hasil != nullptr) {
        while (hasil->right != nullptr) {
            hasil = hasil->right;
        }
    }
    return hasil;
}

void deletetree(adrnode &root, string idloket) {
    if (root != nullptr) {
        if (idloket < root->info.idloket) {
            deletetree(root->left, idloket);
        } else if (idloket > root->info.idloket) {
            deletetree(root->right, idloket);
        } else {
            // kasus 1: daun (tidak punya anak)
            if (root->left == nullptr && root->right == nullptr) {
                delete root;
                root = nullptr;
            // kasus 2a: hanya punya anak kanan
            } else if (root->left == nullptr) {
                adrnode temp = root;
                root = root->right;
                delete temp;
            // kasus 2b: hanya punya anak kiri
            } else if (root->right == nullptr) {
                adrnode temp = root;
                root = root->left;
                delete temp;
            // kasus 3: punya dua anak (ganti dengan successor dari subtree kanan)
            } else {
                adrnode successor = findmintree(root->right);
                root->info = successor->info;
                deletetree(root->right, successor->info.idloket);
            }
        }
    }
}

void inordertree(adrnode root) {
    if (root != nullptr) {
        inordertree(root->left);
        cout << "  " << root->info.idloket
             << " | " << root->info.jenisloket
             << " | " << root->info.statusloket << endl;
        inordertree(root->right);
    }
}

void preordertree(adrnode root) {
    if (root != nullptr) {
        cout << "  " << root->info.idloket
             << " | " << root->info.jenisloket
             << " | " << root->info.statusloket << endl;
        preordertree(root->left);
        preordertree(root->right);
    }
}

void postordertree(adrnode root) {
    if (root != nullptr) {
        postordertree(root->left);
        postordertree(root->right);
        cout << "  " << root->info.idloket
             << " | " << root->info.jenisloket
             << " | " << root->info.statusloket << endl;
    }
}

int heighttree(adrnode root) {
    int hasil = 0;
    if (root != nullptr) {
        int tinggikiri = heighttree(root->left);
        int tinggikanan = heighttree(root->right);
        if (tinggikiri > tinggikanan) {
            hasil = 1 + tinggikiri;
        } else {
            hasil = 1 + tinggikanan;
        }
    }
    return hasil;
}

int countnodestree(adrnode root) {
    int jumlah = 0;
    if (root != nullptr) {
        jumlah = 1 + countnodestree(root->left) + countnodestree(root->right);
    }
    return jumlah;
}
