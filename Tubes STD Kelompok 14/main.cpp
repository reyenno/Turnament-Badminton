#include <iostream>
#include "adt.h"

using namespace std;

int main() {
    listPemain LP;
    listTurnamen LT;
    listRelasi LR;

    adrP p;
    adrT t;

    createListPemain(LP);
    createListTurnamen(LT);
    createListRelasi(LR);

    int choice;
    do {
        cout << "=============================================";
        cout << "\nMenu:\n";;
        cout << "1.  Tambah Pemain\n";
        cout << "2.  Tambah Turnamen\n";
        cout << "3.  Menghubungkan Pemain dengan Turnamen\n";
        cout << "4.  Tampilkan Pemain\n";
        cout << "5.  Tampilkan Turnamen\n";
        cout << "6.  Tampilkan Turnamen Beserta Pemain\n";
        cout << "7.  Tampilkan Data Pemain Dalam Satu Turnamen\n";
        cout << "8.  Menghapus Pemain dalam Turnamen\n";
        cout << "9.  Tampilkan Pemain di Turnamen yang Sama\n";
        cout << "10. Menghapus Turnamen\n";
        cout << "11. Mencari Pemain\n";
        cout << "12. Mencari Turnamen\n";
        cout << "13. Menghapus Pemain\n";
        cout << "0. Exit\n";
        cout << "=============================================" << endl;
        cout << "Masukkan Pilihan: ";
        cin >> choice;

        string nameR, month, namaT;
        int i, j, idPmn, idTrn, data, x, y;

        switch (choice) {
            case 1:
                cout << "Masukan berapa bannyak data: ";
                cin >> data;
                for(i = 1; i <= data; i++) {
                    cout << "=============================================" << endl;
                    cout << "Masukkan ID Pemain: ";
                    cin >> idPmn;
                    cout << "Masukkan nama Pemain: ";
                    cin >> nameR;
                    addPemain(LP, nameR, idPmn);
                    cout << "Data berhasil ditambahkan" << endl;
                    cout << "=============================================" << endl;
                }

                break;

            case 2:
                cout << "Masukan berapa bannyak data: ";
                cin >> data;
                for (j = 1; j <= data; j++) {
                    cout << "=============================================" << endl;
                    cout << "Masuskkan ID Turnamen: ";
                    cin >> idTrn;
                    cout << "Masukkan nama Turnamen: ";
                    cin >> namaT;
                    cout << "Masukkan bulan Turnamen: ";
                    cin >> month;
                    addTurnamen(LT, namaT, month, idTrn);
                    cout << "Data berhasil ditambahkan" << endl;
                    cout << "=============================================" << endl;
                }
                break;

            case 3:
                if (LT.firstT != NULL && LP.firstP != NULL) {
                    cout << "Masukkan ID Pemain: ";
                    cin >> idPmn;
                    cout << "Masukkan ID Turnamen: ";
                    cin >> idTrn;
                    connectPemainTurnamen(LR, LP, LT, idPmn, idTrn);
                } else {
                    cout << "List masih kosong" << endl;
                }

                break;

            case 4:
                if (LP.firstP != NULL) {
                    displayPemain(LP);
                } else {
                    cout << "List Kosong" << endl;
                }
                break;

            case 5:
                if (LT.firstT != NULL) {
                    displayTurnamen(LT);
                } else {
                   cout << "List Kosong" << endl;
                }

                break;

            case 6:
                if (LR.firstR != NULL) {
                    displayTournamentsWithPlayers(LR);
                } else {
                    cout << "List Kosong" << endl;
                }

                break;

            case 7:
                if (LT.firstT != NULL) {
                    cout << "Masukkan nama Turnamen: ";
                    cin >> namaT;
                    displayPlayersInTournament(LR, namaT);
                } else {
                    cout << "Belum ada relasi yang terbentuk" << endl;
                }

                break;

            case 8:
                cout << "Masukkan ID Pemain: ";
                cin >> idPmn;
                cout << "Masukkan ID Turnamen: ";
                cin >> idTrn;
                removePlayerFromTournament(LR, idPmn, idTrn);
                break;

            case 9:
                if (LR.firstR != NULL) {
                    displayPlayersInSameTournament(LR);
                } else {
                    cout << "List turnamen kosong" << endl;
                }

                break;

            case 10:
                cout << "Masukkan Nama Turnamen: ";
                cin >> namaT;
                deleteTurnamen(LT, LR, namaT);
                break;

            case 11:
                if (firstP(LP) == NULL) {
                    cout << "List Kosong" <<endl;
                } else {
                    cout << "Masukkan ID Pemain yang Dicari: ";
                    cin >> x;
                    p = findPemain(LP, x);
                    if (p != NULL) {
                        cout << "ID: " << infoP(p).idP << ", Nama: " << infoP(p).namaP << endl;;
                    }
                }

                break;

            case 12:
                if (firstT(LT) == NULL) {
                    cout << "List Kosong" <<endl;
                } else {
                    cout << "Masukkan ID Turnamen yang Dicari: ";
                    cin >> x;
                    t = findTurnamen(LT, x);
                    if (p != NULL) {
                        cout << "ID: " << infoT(t).idT << ", Nama: " << infoT(t).namaT << ", Bulan: " << infoT(t).bulan << endl;;
                    }
                }

                break;
            case 13:
                cout << "Masukkan ID Pemain: ";
                cin >> y;
                deletePlayer(LP, LR, y);
                break;
            case 0:
                cout << "Keluar Dari Program.\n";
                break;

            default:
                cout << "Pilihan Salah!\n";
        }
    } while (choice != 0);

    return 0;
}
