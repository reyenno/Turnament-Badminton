#include <iostream>
#include "adt.h"
using namespace std;

void createListPemain(listPemain &LP) {
    firstP(LP) = NULL;
    lastP(LP) = NULL;
}

void createListTurnamen(listTurnamen &LT) {
    firstT(LT) = NULL;
}

void createListRelasi(listRelasi &LR) {
    firstR(LR) = NULL;
}

void addPemain(listPemain &LP, string namaP, int id) {
    adrP newP = new elmPemain;
    infoP(newP).namaP = namaP;
    infoP(newP).idP = id;
    nextP(newP) = NULL;
    prevP(newP) = NULL;

    if (firstP(LP) == NULL) {
        firstP(LP) = newP;
        lastP(LP) = newP;
    } else {
        prevP(newP) = lastP(LP);
        nextP(lastP(LP)) = newP;
        lastP(LP) = newP;
    }
}

void addTurnamen(listTurnamen &LT, string namaT, string bulan, int id) {
    adrT newT = new elmTurnamen;
    infoT(newT).namaT = namaT;
    infoT(newT).bulan = bulan;
    infoT(newT).idT = id;
    nextT(newT) = NULL;

    if (firstT(LT) == NULL) {
        firstT(LT) = newT;
    } else {
        adrT temp = firstT(LT);
        while (nextT(temp) != NULL) {
            temp = nextT(temp);
        }
        nextT(temp) = newT;
    }
}

void deleteAfterPemain(listPemain LP, adrP prec, adrP P) {
    P = nextP(prec);

}

void deleteTurnamen(listTurnamen &LT, listRelasi &LR, string namaT) {
    adrT prevT = NULL;
    adrT T = firstT(LT);

    while (T != NULL && infoT(T).namaT != namaT) {
        prevT = T;
        T = nextT(T);
    }

    if (T != NULL) {
        if (prevT == NULL) {
            firstT(LT) = nextT(T);
        } else {
            nextT(prevT) = nextT(T);
        }

        adrR prevR = NULL;
        adrR R = firstR(LR);
        while (R != NULL) {
            if (afterT(R) == T) {
                adrR nextR = afterR(R);
                if (prevR == NULL) {
                    firstR(LR) = nextR;
                } else {
                    afterR(prevR) = nextR;
                }
                afterP(R) = NULL;
                afterT(R) = NULL;
                afterR(R) = NULL;
                R = nextR;
            } else {
                prevR = R;
                R = afterR(R);
            }
        }

        nextT(T) = NULL;
        cout << "Turnamen berhasil dihapus." << endl;
    } else {
        cout << "Turnamen tidak ditemukan!" << endl;
    }
}

adrT findTurnamen(listTurnamen LT, int idTrn) {
    adrT t = firstT(LT);
    while (t != NULL && infoT(t).idT != idTrn) {
        t = nextT(t);
    }
    return t;
}

adrP findPemain(listPemain LP, int idPmn) {
    adrP p = firstP(LP);
    while (p != NULL && infoP(p).idP != idPmn) {
        p = nextP(p);
    }
    return p;
}

void connectPemainTurnamen(listRelasi &LR, listPemain LP, listTurnamen LT, int idP, int idT) {
    adrP p = findPemain(LP, idP);
    adrT t = findTurnamen(LT, idT);

    if (p != NULL && t != NULL) {
        adrR newR = new elmRelasi;
        afterP(newR) = p;
        afterT(newR) = t;
        afterR(newR) = firstR(LR);
        firstR(LR) = newR;
    } else {
        cout << "Pemain atau Turnamen tidak ditemukan!" << endl;
    }
}

void displayTurnamen(listTurnamen LT) {
    adrT t = firstT(LT);
    cout << "=============================================" << endl;
    while (t != NULL) {
        cout << "ID: " << infoT(t).idT << ", Turnamen: " << infoT(t).namaT << ", Bulan: " << infoT(t).bulan << endl;
        t = nextT(t);
    }
    cout << "=============================================" << endl;
}

void displayPemain(listPemain LP) {
    adrP p = firstP(LP);
    cout << "=============================================" << endl;
    while (p != NULL) {
        cout << "ID: " << infoP(p).idP << ", Nama: " << infoP(p).namaP << endl;
        p = nextP(p);
    }
    cout << "=============================================" << endl;
}

void displayTournamentsWithPlayers(listRelasi LR) {
    adrR r = firstR(LR);
    while (r != NULL) {
        cout << "Turnamen: " << infoT(afterT(r)).namaT << " - Pemain: " << infoP(afterP(r)).namaP << endl;
        r = afterR(r);
    }
}

void displayPlayersInTournament(listRelasi LR, string namaT) {
    adrR r = firstR(LR);
    bool found = false;
    while (r != NULL) {
        if (infoT(afterT(r)).namaT == namaT) {
            cout << "ID: " << infoP(afterP(r)).idP << ", Nama: " << infoP(afterP(r)).namaP << endl;
            found = true;
        }
        r = afterR(r);
    }
    if (!found) {
        cout << "Tidak ada pemain yang ditemukan pada turnamen ini." << endl;
    }
}

void removePlayerFromTournament(listRelasi &LR, int idP, int idT) {
    adrR prevR = NULL;
    adrR currR = firstR(LR);

    while (currR != NULL) {
        if (infoP(afterP(currR)).idP == idP && infoT(afterT(currR)).idT == idT) {
            if (prevR == NULL) {
                firstR(LR) = afterR(currR);
            } else {
                afterR(prevR) = afterR(currR);
            }
            delete currR;
            cout << "Pemain berhasil dihapus dari turnamen." << endl;
            return;
        } else {
            prevR = currR;
            currR = afterR(currR);
        }
    }
    cout << "Relasi tidak ditemukan." << endl;
}

void displayPlayersInSameTournament(listRelasi LR) {
    adrR r1 = firstR(LR);
    while (r1 != NULL) {
        adrR r2 = afterR(r1);
        while (r2 != NULL) {
            if (afterT(r1) == afterT(r2)) {
                cout << "Turnamen: " << infoT(afterT(r1)).namaT
                     << " - Pemain: " << infoP(afterP(r1)).namaP
                     << " dan " << infoP(afterP(r2)).namaP << endl;
            }
            r2 = afterR(r2);
        }
        r1 = afterR(r1);
    }
}

void deletePlayer(listPemain &LP, listRelasi &LR, int idP) {
    if (firstP(LP) == NULL) return;

    adrP P = firstP(LP);
    while (P != NULL && infoP(P).idP != idP) {
        P = nextP(P);
    }

    if (P == NULL) return;

    if (P == firstP(LP)) {
        firstP(LP) = nextP(P);
        if (firstP(LP) != NULL) {
            prevP(firstP(LP)) = NULL;
        }
    } else if (P == lastP(LP)) {
        lastP(LP) = prevP(P);
        nextP(lastP(LP)) = NULL;
    } else {
        nextP(prevP(P)) = nextP(P);
        prevP(nextP(P)) = prevP(P);
    }
    nextP(P) = NULL;
    prevP(P) = NULL;

    adrR prevR = NULL;
    adrR R = firstR(LR);
    while (R != NULL) {
        if (afterP(R) == P) {
            adrR nextR = afterR(R);
            if (prevR == NULL) {
                firstR(LR) = nextR;
            } else {
                afterR(prevR) = nextR;
            }
            afterP(R) = NULL;
            afterT(R) = NULL;
            afterR(R) = NULL;
            R = nextR;
        } else {
            prevR = R;
            R = afterR(R);
        }
    }
}
