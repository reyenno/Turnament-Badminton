#ifndef TEST_H_INCLUDED
#define TEST_H_INCLUDED
#define nextP(P) P->nextP
#define prevP(P) P->prevP
#define nextT(P) P->nextT
#define afterP(P) P->afterP
#define afterT(P) P->afterT
#define afterR(P) P->afterR
#define firstP(LP) LP.firstP
#define lastP(LP) LP.lastP
#define firstT(LT) LT.firstT
#define firstR(LR) LR.firstR
#define infoP(P) P->infoP
#define infoT(P) P->infoT

#include <iostream>
#include <string>
using namespace std;

typedef struct elmPemain *adrP;
typedef struct elmTurnamen *adrT;
typedef struct elmRelasi *adrR;

struct infotypePemain {
    string namaP;
    int idP;
};

struct infotypeTurnamen {
    string namaT;
    int idT;
    string bulan;
};

struct elmPemain {
    infotypePemain infoP;
    adrP nextP;
    adrP prevP;
};

struct elmTurnamen {
    infotypeTurnamen infoT;
    adrT nextT;
};

struct elmRelasi {
    adrP afterP;
    adrT afterT;
    adrR afterR;
};

struct listPemain {
    adrP firstP;
    adrP lastP;
};

struct listTurnamen {
    adrT firstT;
};

struct listRelasi {
    adrR firstR;
};

void createListPemain(listPemain &LP);
void createListTurnamen(listTurnamen &LT);
void createListRelasi(listRelasi &LR);
void addPemain(listPemain &LP, string namaP, int id);
void addTurnamen(listTurnamen &LT, string namaT, string bulan, int id);
void deleteTurnamen(listTurnamen &LT, listRelasi &LR, string namaT);
adrT findTurnamen(listTurnamen LT, int idTrn);
adrP findPemain(listPemain LP, int idPmn);
void connectPemainTurnamen(listRelasi &LR, listPemain LP, listTurnamen LT, int idP, int idT);
void displayTurnamen(listTurnamen LT);
void displayPemain(listPemain LP);
void displayTournamentsWithPlayers(listRelasi LR);
void displayPlayersInTournament(listRelasi LR, string namaT);
void removePlayerFromTournament(listRelasi &LR, int idP, int idT);
void displayPlayersInSameTournament(listRelasi LR);
void deletePlayer(listPemain &LP, listRelasi &LR, int idP);

#endif // ADT_H_INCLUDED
