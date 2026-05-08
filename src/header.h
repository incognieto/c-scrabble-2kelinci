#ifndef HEADER_H
#define HEADER_H
#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <time.h>  // Tambahkan untuk penggunaan time.h
#include <pthread.h>
#include <unistd.h>
#include <math.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct {
   	char letter;		//huruf
   	int totalLetter;	//jumlah huruf
   	int point;			//nilai huruf
} letterBlock;

typedef struct {
    char name[50];
    int rank;
    char date[50];
    int score;
    int total_poin;
    int turn_noPoint;		//jumlah giliran yang tidak menghasilkan poin atau skip
    int level_choosed;  	//level yang dipilih
    letterBlock A, B, C, D, E, F, G, H, I, J, K, L, M, N, O, P, Q, R, S, T, U, V, W, X, Y, Z;
    int totalTurn;//jumlah giliran yang telah dimainkan pemain
    bool isTurn; 			//menentukan gilirannya
} Player;

Player p1, p2, psimpen[100], pl[100];
FILE *dataPlayer;
int counter;

typedef struct{   		//penampung sementara sebelum huruf yang dientry masuk ke board;
	int kolom;
	int baris;
	char huruf;	
} temp;
temp array_temp[7], arrFormedWords[100][2];		//arrFormedWords dibuat 2 kolom. 1 kolom untuk menampung index awal dan kolom satunya lagi untuk menampung index akhir sebuah kata yang terbentuk
int formedWords;

bool segaris_baris; //jika segaris berdasarkan baris, maka akan bernilai true
bool segaris_kolom; //jika segaris berdasarkan kolom, maka akan bernilai true
int i; //iterasi

char rackP1[7], rackP2[7], board[15][15]; //rak huruf dan papan permainan

int timeLimit;
time_t startTime;
int limitnya;
pthread_t waktudalamthread;
bool isLimit;
int stopper;
char cukup;

int key; /////KUNCI MAIN()
int selectedOption;
int submenuOption;

//////DEKARASIIIIIIIII
void turnP1();//
void turnP2();//
bool isEndGame();
bool isLetterAvailableP1();//
bool isLetterAvailableP2();//
void gotoxy(int x, int y);
void StartTimer();
void EndTimer();
void assign1_array_temp();
void pullback();
void entryLetter_first();
void entryLetter_second();
void entryLetter_continue(char *stillEntry);
int check();
void* Timer(void* arg);
int	TimeLimit();
int checkRack();
int checkIndex();
int checkLine();
void checkNoSpace(bool *line, bool *spaceIsWord);
bool checkAround(bool spaceIsWord);
bool checkWord();
bool checkFormedWords(temp array_check[], int b);
bool toDictionary(temp array_check[]);
int minBoard();
int maxBoard();
void scoring(temp array_check[], int b);
void bonusLetter(int *point, temp array_check[] , int a);
void bonusWord(int *scor_temp, temp array_check[], int a);
void assign1_LetterBlock();
void assign1_Rack();
void assign1_Board();
void comparescore();
void manualPaddingleft();
void manualPaddingtop();
void sortHighscores(Player *pl, int ascending);
void sortHistoryByTime(Player *pl, int ascending);
int get_total_poin(Player pl);
void printDataPlayer(Player pl[100]);
void readDataPlayer(Player (*pl)[100]) ;
void saveDataPlayer(Player pl[100],Player a, Player p) ;
void saveSortedData(Player pl[100], char *filename) ;
void saveHighscoresDescending(Player pl[100]) ;
void displayScoremenu(int selectedOption) ;
void footerSubmenu();
void inputPlayerhumanP1();
void inputPlayerhumanP2();
void startGame();
void inputPlayercomp(Player pl[100]) ;
void displayKop();
void displayMenu(int selectedOption) ;
void displaySetPlayersMenu(int selectedOption);
void displayStartmenu(int selectedOption) ;
void displayGuidemenu(int selectedOption) ;
void displayCreditmenu(int selectedOption) ;

#endif