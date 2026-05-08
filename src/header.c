#include "header.h"

void comparescore(){
    if (p1.score == p2.score) {
		printf("permainan seri\n");
	} else if (p1.score > p2.score){
		printf("%s memenangkan pertandingan dengan skor %d\n", p1.name, p1.score);
	} else {
		printf("%s memenangkan pertandingan dengan skor %d\n", p2.name, p2.score);
	}
		printf("cukup? (entrykan huruf apa saja untuk melanjutkan!)");
		scanf(" %c", &cukup);
}

void manualPaddingleft(){
    printf("                            ");
}

void manualPaddingtop(){
    printf("\n");
}

void sortHighscores(Player *pl, int ascending){
    int i, j, index;
    Player temp;
    Player sortedPlayers[100];  // array untuk menyimpan hasil pengurutan

    for (i = 0; i < counter; i++) {
        sortedPlayers[i] = pl[i];
    }

    for (i = 0; i < counter - 1; i++) {
        index = i;
        for (j = i + 1; j < counter; j++) {
            if ((ascending && sortedPlayers[j].total_poin < sortedPlayers[index].total_poin) ||
                (!ascending && sortedPlayers[j].total_poin > sortedPlayers[index].total_poin)) {
                index = j;
            }
        }
        // Swap sortedPlayers[i] and sortedPlayers[index]
        temp = sortedPlayers[i];
        sortedPlayers[i] = sortedPlayers[index];
        sortedPlayers[index] = temp;
    }

    // Set peringkat berdasarkan urutan setelah diurutkan
    for (i = 0; i < counter; i++) {
        sortedPlayers[i].rank = i + 1;
    }

    // Menyalin hasil pengurutan ke array pemain utama
    for (i = 0; i < counter; i++) {
        pl[i] = sortedPlayers[i];
    }
}

void sortHistoryByTime(Player *pl, int size) {
    int i, j;
    Player temp;

    for (i = 1; i < size; i++) {
        temp = pl[i];
        j = i - 1;

        // Bandingkan waktu untuk menentukan urutan
        while (j >= 0 && strcmp(pl[j].date, temp.date) < 0) {
            pl[j + 1] = pl[j];
            j = j - 1;
        }

    	pl[j + 1] = temp;
    }
}

/*void sortHistoryByTime(struct PlayerHistory *history, int size) {
    int i, j;
    struct PlayerHistory temp;

    for (i = 1; i < size; i++) {
        temp = history[i];
        j = i - 1;

        while (j >= 0 && strcmp(history[j].date, temp.date) < 0) {
            history[j + 1] = history[j];
            j = j - 1;
        }

        history[j + 1] = temp;
    }
}*/

int get_total_poin(Player pl) {
    int total;
    total = pl.score + 0;
    return total;
}

void printDataPlayer(Player pl[100]) {
    if (counter == 0) {
        printf("|                       Ups! Nampaknya data masih kosong.                       |\n");
    } else {
        for (int i = 0; i < counter; i++) {
            manualPaddingleft(); printf("| %s \t\t|\t %d \t|\t%d \t| %s \t|\n", pl[i].name, pl[i].rank, pl[i].total_poin, pl[i].date);
        }
    }
}

void readDataPlayer(Player (*pl)[100]) {
    //dataPlayer = fopen("data/scores.txt", "r");
	dataPlayer = fopen("data/new_score.txt", "r");
    int i = 0;
    int hasil;

    while (!feof(dataPlayer)) {
        hasil = fscanf(dataPlayer, "%[^#]#%d#%d#%[^\n]\n", (*pl)[i].name, &(*pl)[i].rank, &(*pl)[i].score, (*pl)[i].date);
        if (hasil == 4) {
            (*pl)[i].total_poin = get_total_poin((*pl)[i]);
            i++;
        }
    }

    counter = i;
    fclose(dataPlayer);
}

void saveDataPlayer(Player pl[100],Player p1, Player p2) {
    //dataPlayer = fopen("data/scores.txt", "a");
	dataPlayer = fopen("data/new_score.txt", "a");

    strcpy(pl[0].name, p1.name); pl[0].score = p1.score; strcpy(pl[0].date, p1.date);
    strcpy(pl[1].name, p2.name); pl[1].score = p2.score; strcpy(pl[1].date, p2.date);

    for (int i = 0; i < 2; i++) {
        pl[i].rank = counter + i + 1;
        fprintf(dataPlayer, "%s#%d#%d#%s\n", pl[i].name, pl[i].rank, pl[i].score, pl[i].date);
    }
    fclose(dataPlayer);
    printf("Data input Berhasil Disimpan di scores.txt !\nInput apa saya untuk melanjutkan\n");
    selectedOption = 1;
    submenuOption = 0;
    key = 0;
    scanf(" %c",&cukup);
}

void saveSortedData(Player pl[100], char *filename) {
    dataPlayer = fopen(filename, "w");
    for (int i = 0; i < counter; i++) {
        fprintf(dataPlayer, "%s#%d#%d#%s\n", pl[i].name, pl[i].rank, pl[i].score, pl[i].date);
    }
    fclose(dataPlayer);
    manualPaddingleft(); printf("\t\t\t[!] data sorted saved in %s!\n", filename);
}

void saveHighscoresDescending(Player pl[100]) {
    saveSortedData(pl, "data/top_score.txt");
}

void displayScoremenu(int selectedOption) {
    manualPaddingleft(); printf("+-------------------------------------------------------------------------------+\n");
    manualPaddingleft(); printf("|                                 HIGHSCORE                                     |\n");
    manualPaddingleft(); printf("+-------------------------------------------------------------------------------+\n");
    manualPaddingleft(); printf("|       PLAYER          |      RANK     |     SCORE     |        DATE           |\n");
    manualPaddingleft(); printf("+-------------------------------------------------------------------------------+\n");
}

void footerSubmenu(){
    manualPaddingleft(); printf("+-------------------------------------------------------------------------------+\n");
    manualPaddingleft(); printf("|                [i] Press any Key for Back to Main menu ...                    |\n");
    manualPaddingleft(); printf("+-------------------------------------------------------------------------------+\n");
}

void inputPlayerhumanP1() {
    manualPaddingleft(); printf("+-------------------------------------------------------------------------------+\n");
    manualPaddingleft(); printf("|                                P1 VS P2                                       |\n");
    manualPaddingleft(); printf("+-------------------------------------------------------------------------------+\n");
    manualPaddingleft(); printf("| [PILIH LEVEL] || 1 = EASY || 2 = MEDIUM || 3 = HARD ||                        |\n");
    manualPaddingleft(); printf("| ");scanf(" %d", &p1.level_choosed);

    manualPaddingleft(); printf("| [Data for Player 1]                                                           |\n");
        
    manualPaddingleft(); printf("        >>> Username    :"); scanf(" %[^\n]", &p1.name);
        
    time_t currentTime;
    struct tm *timeInfo;

    time(&currentTime);
    timeInfo = localtime(&currentTime);

    strftime(p1.date, sizeof(p1.date), "%A, %d %m %Y (%H:%M:%S)", timeInfo);
        //stuckdisini
        //p1.total_poin = get_total_poin(pl[i]);
}

void inputPlayerhumanP2() {
    manualPaddingleft(); printf("+-------------------------------------------------------------------------------+\n");
    manualPaddingleft(); printf("|                                P1 VS P2                                       |\n");
    manualPaddingleft(); printf("+-------------------------------------------------------------------------------+\n");
    manualPaddingleft(); printf("| [Data for Player 2]                                                           |\n");
        
    manualPaddingleft(); printf("        >>> Username    :"); scanf(" %[^\n]", &p2.name);
        
    time_t currentTime;
    struct tm *timeInfo;

    time(&currentTime);
    timeInfo = localtime(&currentTime);

    strftime(p2.date, sizeof(p2.date), "%A, %d %m %Y (%H:%M:%S)", timeInfo);
        //stuckdisini
        //p1.total_poin = get_total_poin(pl[i]);
    
}

void inputPlayercomp(Player pl[100]) {
    printf("+-------------------------------------------------------------------------------+\n");
    printf("|                                P1 VS COMP                                     |\n");
    printf("+-------------------------------------------------------------------------------+\n");
    for (int i = 0; i < 1; i++) {
        printf("| [Data for Player %d]                                                           |\n", i + 1);
        printf("        >>> Username  :");
        scanf(" %[^\n]", pl[i].name);
    }
}

void displayKop() {
    manualPaddingtop();
    manualPaddingtop();
    manualPaddingtop();
    manualPaddingtop();
    manualPaddingtop();
    printf(
        "                            ______   ______   ______   ______   ______   ______   __       ______    \n"
        "                           /\\  ___\\ /\\  ___\\ /\\  == \\ /\\  __ \\ /\\  == \\ /\\  == \\ /\\ \\     /\\  ___\\   \n"
        "                           \\ \\___  \\\\ \\ \\____\\ \\  __< \\ \\  __ \\\\ \\  __< \\ \\  __< \\ \\ \\____\\ \\  __\\   \n"
        "                            \\/\\_____\\\\ \\_____\\\\ \\_\\ \\_\\\\ \\_\\ \\_\\\\ \\_____\\\\ \\_____\\\\ \\_____\\  \\_____\\ \n"
        "                             \\/_____/ \\/_____/ \\/_/ /_/ \\/_/\\/_/ \\/_____/ \\/_____/ \\/_____/ \\/_____/ \n"
        "\n");
}

void displayMenu(int selectedOption) {
    manualPaddingleft(); printf("                +---------------------------------------+\n");
    manualPaddingleft(); printf("                |       Main Menu (Choose submenu)      |\n");
    manualPaddingleft(); printf("                +---------------------------------------+\n");
    manualPaddingleft(); printf("                |       [%c]Start Game                   |\n", (selectedOption == 1) ? 'x' : ' ');
    manualPaddingleft(); printf("                |       [%c]Highscores                   |\n", (selectedOption == 2) ? 'x' : ' ');
    manualPaddingleft(); printf("                |       [%c]Guide                        |\n", (selectedOption == 3) ? 'x' : ' ');
    manualPaddingleft(); printf("                |       [%c]Credits                      |\n", (selectedOption == 4) ? 'x' : ' ');
    manualPaddingleft(); printf("                |       [%c]Exit                         |\n", (selectedOption == 5) ? 'x' : ' ');
    manualPaddingleft(); printf("                +---------------------------------------+\n");
}

void displaySetPlayersMenu(int selectedOption) {
    manualPaddingleft(); printf("                +---------------------------------------+\n");
    manualPaddingleft(); printf("                |         New Game : Set Players        |\n");
    manualPaddingleft(); printf("                +---------------------------------------+\n");
    manualPaddingleft(); printf("                |       [%c]P1 VS P2                     |\n", (selectedOption == 1) ? 'x' : ' ');
    manualPaddingleft(); printf("                |       [%c]P1 VS COM(SOON)              |\n", (selectedOption == 2) ? 'x' : ' ');
    manualPaddingleft(); printf("                |       [%c]Back to Main menu            |\n", (selectedOption == 3) ? 'x' : ' ');
    manualPaddingleft(); printf("                +---------------------------------------+\n");
}

void displayStartmenu(int selectedOption) {
    manualPaddingleft(); printf("                +---------------------------------------+\n");
    manualPaddingleft(); printf("                |               Start Game              |\n");
    manualPaddingleft(); printf("                +---------------------------------------+\n");
    manualPaddingleft(); printf("                |       [%c]New Game                     |\n", (selectedOption == 1) ? 'x' : ' ');
    manualPaddingleft(); printf("                |       [%c]Continue(SOON)               |\n", (selectedOption == 2) ? 'x' : ' ');
    manualPaddingleft(); printf("                |       [%c]Back to Main Menu            |\n", (selectedOption == 3) ? 'x' : ' ');
    manualPaddingleft(); printf("                +---------------------------------------+\n");
}

void displayGuidemenu(int selectedOption) {
    printf("+---------------------------------------------------------------------------------------------------------------------------------------------------+\n");
    printf("|                                                           GUIDE PAGE                                                                              |\n");
    printf("+---------------------------------------------------------------------------------------------------------------------------------------------------+\n");
    printf("| BRAND SCRABBLE                                        W o R                                                                                       |\n");
    printf("| GAME RULES FOR 2 TO 4 PLAYERS / AGES 8 TO ADULT                                                                                                   |\n");
    printf("|                                                                                                                                                   |\n");
    printf("| CONTENTS:                                                                                                                                         |\n");
    printf("| Gameboard, 100 letter tiles, letter pouch, 4 tile racks.                                                                                          |\n");
    printf("+---------------------------------------------------------------------------------------------------------------------------------------------------+\n");
    printf("| Object:                                                                                                                                           |\n");
    printf("| In the SCRABBLE@ game, players form interlocking words, crossword fashion, on the board using letter tiles of different values.                   |\n");
    printf("| Each player competes for high score by taking advantage of the letter tiles, as well as the premium squares on the board.                         |\n");
    printf("| In a 2-player game, a good player scores in the 300-400 point range.                                                                              |\n");
    printf("|                                                                                                                                                   |\n");
    printf("| Setup:                                                                                                                                            |\n");
    printf("| Place all letter tiles in the pouch or facedown beside the board and mix them up.                                                                 |\n");
    printf("| Draw for first play. The player with the letter closest to 'A' plays first. A blank tile beats any letter.                                        |\n");
    printf("| Return the letters to the pool and remix. All players draw seven new letters each and place them in their racks.                                  |\n");
    printf("+---------------------------------------------------------------------------------------------------------------------------------------------------+\n");
    printf("| Gameplay:                                                                                                                                         |\n");
    printf("| (1) The first player combines two or more of his or her letters to form a word and places the word on the board to read either across or down with|\n");
    printf("|     one letter on the center * square. Diagonal words are not allowed.                                                                            |\n");
    printf("| (2) Complete your turn by counting and announcing the score for that turn. Then draw as many new letters as you played, always keeping seven      |\n");
    printf("|     letters on your rack, as long as there are enough left in the pouch.                                                                          |\n");
    printf("| (3) Play passes to the left. The second player, and then each in turn, adds one or more letters to those already played to form new words. All    |\n");
    printf("|     letters played on a turn must be placed in one row across or down the board to form at least one complete word. If, at the same time, they    |\n");
    printf("|     touch other letters in adjacent rows, those must form complete words, crossword fashion, with all such letters. The player gets full credit   |\n");
    printf("|     for all words formed or modified on his or her turn.                                                                                          |\n");
    printf("| (4) New words may be formed by:                                                                                                                   |\n");
    printf("|     a. Adding one or more letters to a word or letters already on the board.                                                                      |\n");
    printf("|     b. Placing a word at right angles to a word already on the board. The new word must use one of the letters already on the board or must add a |\n");
    printf("|        letter to it.                                                                                                                              |\n");
    printf("|     c. Placing a complete word parallel to a word already played so the adjacent letters also form complete words.                                |\n");
    printf("| (5) No tile may be shifted or replaced after it has been played and scored.                                                                       |\n");
    printf("| (6) Blanks: The two blank tiles may be used as any letters. When playing a blank, you must state which letter it represents. It remains that      |\n");
    printf("|     letter for the rest of the game.                                                                                                              |\n");
    printf("| (7) You may use a turn to exchange all, some, or none of your letters. To do this, place your discarded letter(s) facedown. Draw the same number  |\n");
    printf("|      of letters from the pool, then mix your discarded letter(s) into the pool. This ends your turn.                                              |\n");
    printf("| (8) Before the game begins, players should agree on which dictionary they will use in case of a challenge. All words labeled as a part of speech  |\n");
    printf("|     including those listed of foreign origin, and as archaic, obsolete, colloquial, slang, etc.) are permitted with the exception of the following|\n");
    printf("|     : words always capitalized, abbreviations, prefixes and suffixes standing alone, words requiring a hyphen or an apostrophe. Any play may be   |\n");
    printf("|     challenged before the next player starts a turn. If the play challenged is unacceptable, the challenged player takes back his or her tiles and|\n");
    printf("|     loses that turn. If the play challenged is acceptable, the challenger loses his or her next turn. All words (not just one) made in one play   |\n");
    printf("|     challenged simultaneously. If any word is unacceptable, the entire play is unacceptable. Only one turn is lost on any challenge. Consult the  |\n");
    printf("|     dictionary for challenges only.                                                                                                               |\n");
    printf("| (9) Ending the Game: The game ends when all letters have been drawn, and one player uses his or her last letter, or when all possible plays have  |\n");
    printf("|     been made.                                                                                                                                    |\n");
    printf("+---------------------------------------------------------------------------------------------------------------------------------------------------+\n");
    printf("| Scoring:                                                                                                                                          |\n");
    printf("| (1) The scorekeeper tallies each player's score, entering it after each turn. The score value of each letter is indicated by a number at the      |\n");
    printf("      bottom of the tile. The score value of a blank is zero.                                                                                       |\n");
    printf("| (2) The score for each turn is the sum of the letter values in each word(s) formed or modified on that turn, plus the additional points obtained  |\n");
    printf("|     from placing letters on premium squares.                                                                                                      |\n");
    printf("| (3) Premium Letter Squares: A light blue square doubles the score of a letter placed on it; a dark blue square triples the letter score.          |\n");
    printf("| (4) Premium Word Squares: The score for an entire word is doubled when one of its letters is placed on a pink square; it is tripled when one of   |\n");
    printf("|     its letters is placed on a red square. Include premiums for double or triple letter values, if any, before doubling or tripling the word      |\n");
    printf("|     score. If a word covers two premium word squares, the score is doubled and then re-doubled (4 times the letter count) or tripled and then     |\n");
    printf("|     re-tripled (9 times the letter count). NOTE: The center * square is a pink square, which doubles the score for the first word.                |\n");
    printf("| (5) Letter and word premiums count only on the turn in which they are played. On later turns, letters already played on premium squares count at  |\n");
    printf("|     face value.                                                                                                                                   |\n");
    printf("| (6) When a blank tile is played on a pink or red square, the value of the word is doubled or tripled, even though the blank itself has no score   |\n");
    printf("|    value.                                                                                                                                         |\n");
    printf("| (7) When two or more words are formed in the same play, each is scored. The common letter is counted (with full premium value, if any) for each   |\n");
    printf("|     word.                                                                                                                                         |\n");
    printf("| (8) BINGO! - If you play seven tiles on a turn, it's a Bingo. You earn a premium of 50 points after totaling your score for the turn.             |\n");
    printf("| (9) Unplayed Letters: When the game ends, each player's score is reduced by the sum of his or her unplayed letters. If a player used all his or   |\n");
    printf("|     her letters, the sum of the other players' unplayed letters is added to that player's score.                                                  |\n");
    printf("|                                                                                                                                                   |\n");
    printf("| How to Win:                                                                                                                                       |\n");
    printf("| The player with the highest final score wins the game. In case of a tie, the player with the highest score before adding or deducting unplayed    |\n");
    printf("| letters wins.                                                                                                                                     |\n");
    printf("+---------------------------------------------------------------------------------------------------------------------------------------------------+\n");
    printf("| Finish Line Scrabble Game:                                                                                                                        |\n");
    printf("| In this variant, the game is over when one player reaches a pre-decided score, no matter how many tiles are left. This variant allows mixed play- |\n");
    printf("| level groups, as the score needed to win depends on the level of the player (Beginner, Intermediate, or Expert). Here are the points needed to    |\n");
    printf("| win the game:                                                                                                                                     |\n");
    printf("|                                                                                                                                                   |\n");
    printf("|                      Beginner      Intermediate     Expert                                                                                        |\n");
    printf("| Three Players        60             100               180                                                                                         |\n");
    printf("| Two Players          70             120               200                                                                                         |\n");
    printf("| Four Players         50             90                160                                                                                         |\n");
    printf("|                                                                                                                                                   |\n");
    printf("| If players of the same level are playing, each needs to reach the same score. For example, two Intermediate players would be playing to 120, and  |\n");
    printf("| four Beginners would each be playing to 50.                                                                                                       |\n");
    printf("+---------------------------------------------------------------------------------------------------------------------------------------------------+\n");
    printf("| 10 Ways to Become an Instant SCRABBLE Game Expert:                                                                                                |\n");
    printf("| (1) Learn the 2-letter and 3-letter words. They are the building blocks of expert play and can boost your average score by as much as 50 points   |\n");
    printf("|    per game.                                                                                                                                      |\n");
    printf("| (2) Use an S to form two words at once. Pluralize one word while forming another at the same time. Use your S wisely; don't add it unless you can |\n");
    printf("|    fearn at least 8 points by doing so.                                                                                                           |\n");
    printf("| (3) Shuffle the tiles on your rack frequently. Look for common ways that letters go together.                                                     |\n");
    printf("| (4) Always look for ways to play across premium squares, especially those next to vowels.                                                         |\n");
    printf("| (5) Make your play with an eye toward your next play. Save good tiles on your rack for future turns.                                              |\n");
    printf("| (6) Always look for Bingos (using all 7 tiles at once). Learn common word beginnings and endings.                                                 |\n");
    printf("| (7) Learn the Q-without-U words. The Official SCRABBLE Players Dictionary lists these: QAT(S), QAID(S), QOPH(S), FAQIR(S), QANAT(S), TRANQ(S),    |\n");
    printf("|    QWERTY(S), SHEQEL, QINDARKA, and SHEQALIM.                                                                                                     |\n");
    printf("| (8) Look for 'hooks' - single letters that can be added to existing words to form other words.                                                    |\n");
    printf("| (9) After finding a good play, if you have time, look for a better one. Give yourself a choice of plays.                                          |\n");
    printf("| (10) Maintain a positive attitude and enjoy playing. Learn from your mistakes and focus on having fun!                                            |\n");
    printf("+---------------------------------------------------------------------------------------------------------------------------------------------------+\n");
    printf("|                                                               [%c] Back to Main Menu                                                               |\n", (selectedOption == 1) ? 'x' : ' ');
    printf("+---------------------------------------------------------------------------------------------------------------------------------------------------+\n");
}

void displayCreditmenu(int selectedOption) {
    manualPaddingleft(); printf("+-------------------------------------------------------------------------------+\n");
    manualPaddingleft(); printf("|                                CREDITS                                        |\n");
    manualPaddingleft(); printf("+-------------------------------------------------------------------------------+\n");
    manualPaddingleft(); printf("|  BACKGROUND:                                                                  |\n");
    manualPaddingleft(); printf("|  Scrabble is a classic word game that has been enjoyed by people of all ages  |\n");
    manualPaddingleft(); printf("|  for decades. It provides a challenging and entertaining way to expand your   |\n");
    manualPaddingleft(); printf("|  vocabulary while having fun with friends and family.                         |\n");
    manualPaddingleft(); printf("|                                                                               |\n");
    manualPaddingleft(); printf("|  CREATOR:                                                                     |\n");
    manualPaddingleft(); printf("|                                                                               |\n");
    manualPaddingleft(); printf("|  $$$$$$\\  $$\\   $$\\ $$$$$$$$\\ $$\\       $$$$$$\\ $$\\   $$\\  $$$$$$\\  $$$$$$\\   |\n");
    manualPaddingleft(); printf("| $$  __$$\\ $$ | $$  |$$  _____|$$ |      \\_$$  _|$$$\\  $$ |$$  __$$\\ \\_$$  _|  |\n");
    manualPaddingleft(); printf("| \\__/  $$ |$$ |$$  / $$ |      $$ |        $$ |  $$$$\\ $$ |$$ /  \\__|  $$ |    |\n");
    manualPaddingleft(); printf("|  $$$$$$  |$$$$$  /  $$$$$\\    $$ |        $$ |  $$ $$\\$$ |$$ |        $$ |    |\n");
    manualPaddingleft(); printf("| $$  ____/ $$  $$<   $$  __|   $$ |        $$ |  $$ \\$$$$ |$$ |        $$ |    |\n");
    manualPaddingleft(); printf("| $$ |      $$ |\\$$\\  $$ |      $$ |        $$ |  $$ |\\$$$ |$$ |  $$\\   $$ |    |\n");
    manualPaddingleft(); printf("| $$$$$$$$\\ $$ | \\$$\\ $$$$$$$$\ $$$$$$$\\ $$$$$$\\ $$ | \\$$ | \\$$$$$$  |$$$$$$\\    |\n");
    manualPaddingleft(); printf("| \\________|\\__|  \\__|\\_______|\\________|\\______|\\__|  \\__| \\______/ \\______|   |\n");
    manualPaddingleft(); printf("|                                                                               |\n");
    manualPaddingleft(); printf("|  MEMBER(S) :                                                                  |\n");
    manualPaddingleft(); printf("|  FARRAS AHMAD RASYID  | FAR | 231524006                                       |\n");
    manualPaddingleft(); printf("|  NIETO SALIM MAULA    | NSM | 231524019                                       |\n");
    manualPaddingleft(); printf("|                                                                               |\n");
    manualPaddingleft(); printf("|  SOURCE CODE:                                                                 |\n");
    manualPaddingleft(); printf("|  The source code for this Scrabble game is created by [Your Name].            |\n");
    manualPaddingleft(); printf("|  It is an original implementation in the C programming language.              |\n");
    manualPaddingleft(); printf("|                                                                               |\n");
    manualPaddingleft(); printf("|  SPECIAL THANKS:                                                              |\n");
    manualPaddingleft(); printf("|  - [Name of contributor/source for specific code]                             |\n");
    manualPaddingleft(); printf("|  - [Name of contributor/source for specific code]                             |\n");
    manualPaddingleft(); printf("|  - [Name of contributor/source for specific code]                             |\n");
    manualPaddingleft(); printf("|                                                                               |\n");
    manualPaddingleft(); printf("|  ADDITIONAL INFO:                                                             |\n");
    manualPaddingleft(); printf("|  - This game is inspired by the classic Scrabble board game.                  |\n");
    manualPaddingleft(); printf("|  - All rights to the Scrabble game concept and trademarks belong to           |\n");
    manualPaddingleft(); printf("|    their respective owners.                                                   |\n");
    manualPaddingleft(); printf("+-------------------------------------------------------------------------------+\n");
    manualPaddingleft(); printf("|                          [%c] Back to Main Menu                                |\n", (selectedOption == 1) ? 'x' : ' ');
    manualPaddingleft(); printf("+-------------------------------------------------------------------------------+\n");
}

void startGame(){
	//tempat berulangnya permainan sampai endGame terpenuhi
	p1.score = 0;
	p2.score = 0;
	p1.turn_noPoint = 0;
	p2.turn_noPoint = 0;
	
	do {
		p1.isTurn = true;
		p2.isTurn = false;
		turnP1();
		
		p1.isTurn = false;
		p2.isTurn = true;
		turnP2();

	} while (isEndGame() == false);
    stopper = 6;
	
}

bool isEndGame(){
//mengembalikan nilai apakah game sudah masuk kondisi permainan berakhir
	bool endGame = false;
	if ((!isLetterAvailableP1() && !isLetterAvailableP2()) || (p1.turn_noPoint == 6 || p2.turn_noPoint == 6)){
		endGame = true;
	}
	
	return endGame;
}

bool isLetterAvailableP1(){
//mengembalikan banyaknya huruf yang masih dimiliki P1
	int totalAllLettersP1;
	bool availableP1;

	totalAllLettersP1 = p1.A.totalLetter + p1.B.totalLetter + p1.C.totalLetter + p1.D.totalLetter + p1.E.totalLetter + p1.F.totalLetter + p1.G.totalLetter + p1.H.totalLetter + p1.I.totalLetter + p1.J.totalLetter + p1.K.totalLetter 
	+ p1.L.totalLetter + p1.M.totalLetter + p1.N.totalLetter + p1.O.totalLetter + p1.P.totalLetter + p1.Q.totalLetter + p1.R.totalLetter + p1.S.totalLetter + p1.T.totalLetter + p1.U.totalLetter + p1.V.totalLetter + p1.W.totalLetter + p1.X.totalLetter + p1.Y.totalLetter + p1.Z.totalLetter;
	
	availableP1 = (totalAllLettersP1 != 0);// jika tidak ada huruf tersisa, kondisi false

	return availableP1;
}

bool isLetterAvailableP2(){
//mengembalikan banyaknya huruf yang masih dimiliki P2
	int totalAllLettersP2;
	bool availableP2;
	
	totalAllLettersP2 = p2.A.totalLetter + p2.B.totalLetter + p2.C.totalLetter + p2.D.totalLetter + p2.E.totalLetter + p2.F.totalLetter + p2.G.totalLetter + p2.H.totalLetter + p2.I.totalLetter + p2.J.totalLetter + p2.K.totalLetter 
	+ p2.L.totalLetter + p2.M.totalLetter + p2.N.totalLetter + p2.O.totalLetter + p2.P.totalLetter + p2.Q.totalLetter + p2.R.totalLetter + p2.S.totalLetter + p2.T.totalLetter + p2.U.totalLetter + p2.V.totalLetter + p2.W.totalLetter + p2.X.totalLetter + p2.Y.totalLetter + p2.Z.totalLetter;
	
	availableP2 = (totalAllLettersP2 != 0);// jika tidak ada huruf tersisa, kondisi false
	
	return availableP2;
}

void randomizeRackP1(){
//IS: Rack masih ada yang berisi '_'
//FS: Rack sudah terisi oleh huruf-huruf yang dipilih acak
	
	int a;		//a adalah untuk random berapa banyak huruf vokal yang dimasukkan pada looping ini
	int b;		//b dalah angka random untuk huruf rack p1
	bool isi;	//untuk mengetahui apakah suatu index bisa berhasil terisi atau tidak
	
	if (isLetterAvailableP1()){		//apakah P1 masih mempunyai huruf?
		srand(time(0));
		a = rand()%5 + 1;
		for (i=0 ; i<a ; i++) { //pengisian setiap rak
			isi = false;
			if(rackP1[i] == '_'){
				do{
					b = rand()%5 + 1; //mengacak angka untuk dapatkan huruf
					
					switch (b){ 
						case 1: if (p1.A.totalLetter-- > 0) {rackP1[i] = p1.A.letter; isi = true;} 
						break;
						case 2: if (p1.E.totalLetter-- > 0) {rackP1[i] = p1.E.letter; isi = true;} 
						break;
						case 3: if (p1.I.totalLetter-- > 0) {rackP1[i] = p1.I.letter; isi = true;}  
						break;
						case 4: if (p1.O.totalLetter-- > 0) {rackP1[i] = p1.O.letter; isi = true;}
						break;
						case 5: if (p1.U.totalLetter-- > 0) {rackP1[i] = p1.U.letter; isi = true;} 
						break;
					} 
				}	while (isi == false);
			}
		}
		
		for (i ; i<7 ; i++) { //pengisian setiap rackP1 untuk huruf konsonan
			isi = false;
			if(rackP1[i] == '_'){
				do{
					b = rand()%21 + 1; //mengacak angka untuk dapatkan huruf
					switch (b){ 
						case 1: if (p1.B.totalLetter-- > 0) {rackP1[i] = p1.B.letter; isi = true;;} 
						break; 
						case 2: if (p1.C.totalLetter-- > 0) {rackP1[i] = p1.C.letter; isi = true;}  
						break;
						case 3: if (p1.D.totalLetter-- > 0) {rackP1[i] = p1.D.letter; isi = true;} 
						break;
						case 4: if (p1.F.totalLetter-- > 0) {rackP1[i] = p1.F.letter; isi = true;} 
						break;
						case 5: if (p1.G.totalLetter-- > 0) {rackP1[i] = p1.G.letter; isi = true;} 
						break;
						case 6: if (p1.H.totalLetter-- > 0) {rackP1[i] = p1.H.letter; isi = true;} 
						break;
						case 7: if (p1.J.totalLetter-- > 0) {rackP1[i] = p1.J.letter; isi = true;} 
						break;
						case 8: if (p1.K.totalLetter-- > 0) {rackP1[i] = p1.K.letter; isi = true;} 
						break;
						case 9: if (p1.L.totalLetter-- > 0) {rackP1[i] = p1.L.letter; isi = true;} 
						break;
						case 10: if (p1.M.totalLetter-- > 0) {rackP1[i] = p1.M.letter; isi = true;} 
						break;
						case 11: if (p1.N.totalLetter-- > 0) {rackP1[i] = p1.N.letter; isi = true;} 
						break;
						case 12: if (p1.P.totalLetter-- > 0) {rackP1[i] = p1.P.letter; isi = true;} 
						break;
						case 13: if (p1.Q.totalLetter-- > 0) {rackP1[i] = p1.Q.letter; isi = true;}  
						break;
						case 14: if (p1.R.totalLetter-- > 0) {rackP1[i] = p1.R.letter; isi = true;} 
						break;
						case 15: if (p1.S.totalLetter-- > 0) {rackP1[i] = p1.S.letter; isi = true;} 
						break;
						case 16: if (p1.T.totalLetter-- > 0) {rackP1[i] = p1.T.letter; isi = true;} 
						break;
						case 17: if (p1.V.totalLetter-- > 0) {rackP1[i] = p1.V.letter; isi = true;} 
						break;
						case 18: if (p1.W.totalLetter-- > 0) {rackP1[i] = p1.W.letter; isi = true;} 
						break;
						case 19: if (p1.X.totalLetter-- > 0) {rackP1[i] = p1.X.letter; isi = true;} 
						break;
						case 20: if (p1.Y.totalLetter-- > 0) {rackP1[i] = p1.Y.letter; isi = true;} 
						break;
						case 21: if (p1.Z.totalLetter-- > 0) {rackP1[i] = p1.Z.letter; isi = true;} 
						break; 
					}
					
				} while (isi == false);
			}
		}
	}
}

void randomizeRackP1U(){
int a;		//a adalah untuk random berapa banyak huruf vokal yang dimasukkan pada looping ini
	int b;		//b dalah angka random untuk huruf rack p1
	bool isi;	//untuk mengetahui apakah suatu index bisa berhasil terisi atau tidak
	
	if (isLetterAvailableP1()){		//apakah P1 masih mempunyai huruf?
		srand(time(0));
		a = rand()%5 + 1;
		for (i=0 ; i<a ; i++) { //pengisian setiap rak
			isi = false;
			do{
				b = rand()%5 + 1; //mengacak angka untuk dapatkan huruf
				
				switch (b){ 
					case 1: if (p1.A.totalLetter > 0) {rackP1[i] = p1.A.letter; isi = true;} 
					break;
					case 2: if (p1.E.totalLetter > 0) {rackP1[i] = p1.E.letter; isi = true;} 
					break;
					case 3: if (p1.I.totalLetter > 0) {rackP1[i] = p1.I.letter; isi = true;}  
					break;
					case 4: if (p1.O.totalLetter > 0) {rackP1[i] = p1.O.letter; isi = true;}
					break;
					case 5: if (p1.U.totalLetter > 0) {rackP1[i] = p1.U.letter; isi = true;} 
					break;
				} 
			}while (isi == false);
			
		}
		
		for (i ; i<7 ; i++) { //pengisian setiap rackP1 untuk huruf konsonan
			isi = false;
			
			do{
				b = rand()%21 + 1; //mengacak angka untuk dapatkan huruf
				switch (b){ 
					case 1: if (p1.B.totalLetter > 0) {rackP1[i] = p1.B.letter; isi = true;;} 
					break; 
					case 2: if (p1.C.totalLetter > 0) {rackP1[i] = p1.C.letter; isi = true;}  
					break;
					case 3: if (p1.D.totalLetter > 0) {rackP1[i] = p1.D.letter; isi = true;} 
					break;
					case 4: if (p1.F.totalLetter > 0) {rackP1[i] = p1.F.letter; isi = true;} 
					break;
					case 5: if (p1.G.totalLetter > 0) {rackP1[i] = p1.G.letter; isi = true;} 
					break;
					case 6: if (p1.H.totalLetter > 0) {rackP1[i] = p1.H.letter; isi = true;} 
					break;
					case 7: if (p1.J.totalLetter > 0) {rackP1[i] = p1.J.letter; isi = true;} 
					break;
					case 8: if (p1.K.totalLetter > 0) {rackP1[i] = p1.K.letter; isi = true;} 
					break;
					case 9: if (p1.L.totalLetter > 0) {rackP1[i] = p1.L.letter; isi = true;} 
					break;
					case 10: if (p1.M.totalLetter > 0) {rackP1[i] = p1.M.letter; isi = true;} 
					break;
					case 11: if (p1.N.totalLetter > 0) {rackP1[i] = p1.N.letter; isi = true;} 
					break;
					case 12: if (p1.P.totalLetter > 0) {rackP1[i] = p1.P.letter; isi = true;} 
					break;
					case 13: if (p1.Q.totalLetter > 0) {rackP1[i] = p1.Q.letter; isi = true;}  
					break;
					case 14: if (p1.R.totalLetter > 0) {rackP1[i] = p1.R.letter; isi = true;} 
					break;
					case 15: if (p1.S.totalLetter > 0) {rackP1[i] = p1.S.letter; isi = true;} 
					break;
					case 16: if (p1.T.totalLetter > 0) {rackP1[i] = p1.T.letter; isi = true;} 
					break;
					case 17: if (p1.V.totalLetter > 0) {rackP1[i] = p1.V.letter; isi = true;} 
					break;
					case 18: if (p1.W.totalLetter > 0) {rackP1[i] = p1.W.letter; isi = true;} 
					break;
					case 19: if (p1.X.totalLetter > 0) {rackP1[i] = p1.X.letter; isi = true;} 
					break;
					case 20: if (p1.Y.totalLetter > 0) {rackP1[i] = p1.Y.letter; isi = true;} 
					break;
					case 21: if (p1.Z.totalLetter > 0) {rackP1[i] = p1.Z.letter; isi = true;} 
					break; 
				}
					
			} while (isi == false);
			
		}
	}
}

void randomizeRackP2(){
//IS: Rack masih ada yang berisi '_'
//FS: Rack sudah terisi oleh huruf-huruf yang dipilih acak

	int a;		//a adalah untuk random berapa banyak huruf vokal yang dimasukkan pada looping ini
	int m;		//m dalah angka random untuk huruf rack p2
	bool isi = false;	//untuk mengetahui apakah suatu index bisa berhasil terisi atau tidak
	
	if (isLetterAvailableP2()){
		srand(time(0));
		a = rand()%5 + 1;
		for (i=0 ; i<a ; i++) { //pengisian setiap rackP2 untuk huruf vokal
			isi = false;
			if(rackP2[i] == '_'){
				do{
					m = rand()%5 + 1; //mengacak angka untuk dapatkan huruf
					
					switch (m){ 
						case 1: if (p2.A.totalLetter-- > 0) {rackP2[i] = p2.A.letter; isi = true;} 
						break;
						case 2: if (p2.E.totalLetter-- > 0) {rackP2[i] = p2.E.letter; isi = true;} 
						break;
						case 3: if (p2.I.totalLetter-- > 0) {rackP2[i] = p2.I.letter; isi = true;} 
						break;
						case 4: if (p2.O.totalLetter-- > 0) {rackP2[i] = p2.O.letter; isi = true;}
						break;
						case 5: if (p2.U.totalLetter-- > 0) {rackP2[i] = p2.U.letter; isi = true;} 
						break;
					} 
				}	while (isi == false);
			}
		}
		
		for (i ; i<7 ; i++) { //pengisian setiap rackP2 untuk huruf konsonan
			if(rackP2[i] == '_'){
				do{
					m = rand()%21 + 1; //mengacak angka untuk dapatkan huruf
					switch (m){ 
						case 1: if (p2.B.totalLetter-- > 0) {rackP2[i] = p2.B.letter; isi = true;} 
						break; 
						case 2: if (p2.C.totalLetter-- > 0) {rackP2[i] = p2.C.letter; isi = true;}  
						break;
						case 3: if (p2.D.totalLetter-- > 0) {rackP2[i] = p2.D.letter; isi = true;} 
						break;
						case 4: if (p2.F.totalLetter-- > 0) {rackP2[i] = p2.F.letter; isi = true;} 
						break;
						case 5: if (p2.G.totalLetter-- > 0) {rackP2[i] = p2.G.letter; isi = true;} 
						break;
						case 6: if (p2.H.totalLetter-- > 0) {rackP2[i] = p2.H.letter; isi = true;} 
						break;
						case 7: if (p2.J.totalLetter-- > 0) {rackP2[i] = p2.J.letter; isi = true;} 
						break;
						case 8: if (p2.K.totalLetter-- > 0) {rackP2[i] = p2.K.letter; isi = true;} 
						break;
						case 9: if (p2.L.totalLetter-- > 0) {rackP2[i] = p2.L.letter; isi = true;} 
						break;
						case 10: if (p2.M.totalLetter-- > 0) {rackP2[i] = p2.M.letter; isi = true;} 
						break;
						case 11: if (p2.N.totalLetter-- > 0) {rackP2[i] = p2.N.letter; isi = true;} 
						break;
						case 12: if (p2.P.totalLetter-- > 0) {rackP2[i] = p2.P.letter; isi = true;} 
						break;
						case 13: if (p2.Q.totalLetter-- > 0) {rackP2[i] = p2.Q.letter; isi = true;}  
						break;
						case 14: if (p2.R.totalLetter-- > 0) {rackP2[i] = p2.R.letter; isi = true;} 
						break;
						case 15: if (p2.S.totalLetter-- > 0) {rackP2[i] = p2.S.letter; isi = true;} 
						break;
						case 16: if (p2.T.totalLetter-- > 0) {rackP2[i] = p2.T.letter; isi = true;} 
						break;
						case 17: if (p2.V.totalLetter-- > 0) {rackP2[i] = p2.V.letter; isi = true;} 
						break;
						case 18: if (p2.W.totalLetter-- > 0) {rackP2[i] = p2.W.letter; isi = true;} 
						break;
						case 19: if (p2.X.totalLetter-- > 0) {rackP2[i] = p2.X.letter; isi = true;} 
						break;
						case 20: if (p2.Y.totalLetter-- > 0) {rackP2[i] = p2.Y.letter; isi = true;} 
						break;
						case 21: if (p2.Z.totalLetter-- > 0) {rackP2[i] = p2.Z.letter; isi = true;} 
						break; 
					}
					
				} while (isi == false);
			}
		}
	}
}

void randomizeRackP2U(){
	int a;		//a adalah untuk random berapa banyak huruf vokal yang dimasukkan pada looping ini
	int m;		//m dalah angka random untuk huruf rack p2
	bool isi = false;	//untuk mengetahui apakah suatu index bisa berhasil terisi atau tidak
	
	if (isLetterAvailableP2()){
		srand(time(0));
		a = rand()%5 + 1;
		for (i=0 ; i<a ; i++) { //pengisian setiap rackP2 untuk huruf vokal
			isi = false;
			do{
				m = rand()%5 + 1; //mengacak angka untuk dapatkan huruf
				switch (m){ 
					case 1: if (p2.A.totalLetter-- > 0) {rackP2[i] = p2.A.letter; isi = true;} 
					break;
					case 2: if (p2.E.totalLetter-- > 0) {rackP2[i] = p2.E.letter; isi = true;} 
					break;
					case 3: if (p2.I.totalLetter-- > 0) {rackP2[i] = p2.I.letter; isi = true;} 
					break;
					case 4: if (p2.O.totalLetter-- > 0) {rackP2[i] = p2.O.letter; isi = true;}
					break;
					case 5: if (p2.U.totalLetter-- > 0) {rackP2[i] = p2.U.letter; isi = true;} 
					break;
				} 
			}	while (isi == false);			
		}
		
		for (i ; i<7 ; i++) { //pengisian setiap rackP2 untuk huruf konsonan
			do{
				m = rand()%21 + 1; //mengacak angka untuk dapatkan huruf
				switch (m){ 
					case 1: if (p2.B.totalLetter > 0) {rackP2[i] = p2.B.letter; isi = true;} 
					break; 
					case 2: if (p2.C.totalLetter > 0) {rackP2[i] = p2.C.letter; isi = true;}  
					break;
					case 3: if (p2.D.totalLetter > 0) {rackP2[i] = p2.D.letter; isi = true;} 
					break;
					case 4: if (p2.F.totalLetter > 0) {rackP2[i] = p2.F.letter; isi = true;} 
					break;
					case 5: if (p2.G.totalLetter > 0) {rackP2[i] = p2.G.letter; isi = true;} 
					break;
					case 6: if (p2.H.totalLetter > 0) {rackP2[i] = p2.H.letter; isi = true;} 
					break;
					case 7: if (p2.J.totalLetter > 0) {rackP2[i] = p2.J.letter; isi = true;} 
					break;
					case 8: if (p2.K.totalLetter > 0) {rackP2[i] = p2.K.letter; isi = true;} 
					break;
					case 9: if (p2.L.totalLetter > 0) {rackP2[i] = p2.L.letter; isi = true;} 
					break;
					case 10: if (p2.M.totalLetter > 0) {rackP2[i] = p2.M.letter; isi = true;} 
					break;
					case 11: if (p2.N.totalLetter > 0) {rackP2[i] = p2.N.letter; isi = true;} 
					break;
					case 12: if (p2.P.totalLetter > 0) {rackP2[i] = p2.P.letter; isi = true;} 
					break;
					case 13: if (p2.Q.totalLetter > 0) {rackP2[i] = p2.Q.letter; isi = true;}  
					break;
					case 14: if (p2.R.totalLetter > 0) {rackP2[i] = p2.R.letter; isi = true;} 
					break;
					case 15: if (p2.S.totalLetter > 0) {rackP2[i] = p2.S.letter; isi = true;} 
					break;
					case 16: if (p2.T.totalLetter > 0) {rackP2[i] = p2.T.letter; isi = true;} 
					break;
					case 17: if (p2.V.totalLetter > 0) {rackP2[i] = p2.V.letter; isi = true;} 
					break;
					case 18: if (p2.W.totalLetter > 0) {rackP2[i] = p2.W.letter; isi = true;} 
					break;
					case 19: if (p2.X.totalLetter > 0) {rackP2[i] = p2.X.letter; isi = true;} 
					break;
					case 20: if (p2.Y.totalLetter > 0) {rackP2[i] = p2.Y.letter; isi = true;} 
					break;
					case 21: if (p2.Z.totalLetter > 0) {rackP2[i] = p2.Z.letter; isi = true;} 
					break; 
				}					
			} while (isi == false);
		}
	}
}

void printBoard(){
	//papan permainan
	
	system("cls");
	//printf("			Scrabble 2KELINCI\n");
	printf("	\\_____  \\|    |/ _|____ |  | |__| ____   ____ |__|\n");
	printf("	 /  ____/|      <_/ __ \\|  | |  |/    \\_/ ___\\|  |\n");
	printf("	/       \\|    |  \\  ___/|  |_|  |   |  \\  \\___|  |\n");
	printf("	\\_______ \\____|__ \\___  >____/__|___|  /\\___  >__|\n");
	printf("	        \\/       \\/   \\/             \\/     \\/    \n");
	printf("|Y/X| 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10| 11| 12| 13| 14|\n");
	printf("|0  |W%c | %c | %c |*%c | %c | %c | %c |W%c | %c | %c | %c |*%c | %c | %c |W%c |\n", board[0][0], board[0][1], board[0][2], board[0][3], board[0][4], board[0][5], board[0][6], board[0][7], board[0][8], board[0][9], board[0][10], board[0][11], board[0][12], board[0][13], board[0][14]);  
	printf("|1  | %c |#%c | %c | %c | %c |$%c | %c | %c | %c |$%c | %c | %c | %c |#%c | %c |\n", board[1][0], board[1][1], board[1][2], board[1][3], board[1][4], board[1][5], board[1][6], board[1][7], board[1][8], board[1][9], board[1][10], board[1][11], board[1][12], board[1][13], board[1][14]);  
	printf("|2  | %c | %c |#%c | %c | %c | %c |*%c | %c |*%c | %c | %c | %c |#%c | %c | %c |\n", board[2][0], board[2][1], board[2][2], board[2][3], board[2][4], board[2][5], board[2][6], board[2][7], board[2][8], board[2][9], board[2][10], board[2][11], board[2][12], board[2][13], board[2][14]);  
	printf("|3  |*%c | %c | %c |#%c | %c | %c | %c |*%c | %c | %c | %c |#%c | %c | %c |*%c |\n", board[3][0], board[3][1], board[3][2], board[3][3], board[3][4], board[3][5], board[3][6], board[3][7], board[3][8], board[3][9], board[3][10], board[3][11], board[3][12], board[3][13], board[3][14]);  
	printf("|4  | %c | %c | %c | %c |#%c | %c | %c | %c | %c | %c |#%c | %c | %c | %c | %c |\n", board[4][0], board[4][1], board[4][2], board[4][3], board[4][4], board[4][5], board[4][6], board[4][7], board[4][8], board[4][9], board[4][10], board[4][11], board[4][12], board[4][13], board[4][14]); 
	printf("|5  | %c |$%c | %c | %c | %c |$%c | %c | %c | %c |$%c | %c | %c | %c |$%c | %c |\n", board[5][0], board[5][1], board[5][2], board[5][3], board[5][4], board[5][5], board[5][6], board[5][7], board[5][8], board[5][9], board[5][10], board[5][11], board[5][12], board[5][13], board[5][14]);  
	printf("|6  | %c | %c |*%c | %c | %c | %c |*%c | %c |*%c | %c | %c | %c |*%c | %c | %c |\n", board[6][0], board[6][1], board[6][2], board[6][3], board[6][4], board[6][5], board[6][6], board[6][7], board[6][8], board[6][9], board[6][10], board[6][11], board[6][12], board[6][13], board[6][14]);  
	printf("|7  |W%c | %c | %c |*%c | %c | %c | %c |!%c!| %c | %c | %c |*%c | %c | %c |W%c |\n", board[7][0], board[7][1], board[7][2], board[7][3], board[7][4], board[7][5], board[7][6], board[7][7], board[7][8], board[7][9], board[7][10], board[7][11], board[7][12], board[7][13], board[7][14]);  
	printf("|8  | %c | %c |*%c | %c | %c | %c |*%c | %c |*%c | %c | %c | %c |*%c | %c | %c |\n", board[8][0], board[8][1], board[8][2], board[8][3], board[8][4], board[8][5], board[8][6], board[8][7], board[8][8], board[8][9], board[8][10], board[8][11], board[8][12], board[8][13], board[8][14]);  
	printf("|9  | %c |$%c | %c | %c | %c |$%c | %c | %c | %c |$%c | %c | %c | %c |$%c | %c |\n", board[9][0], board[9][1], board[9][2], board[9][3], board[9][4], board[9][5], board[9][6], board[9][7], board[9][8], board[9][9], board[9][10], board[9][11], board[9][12], board[9][13], board[9][14]);
	printf("|10 | %c | %c | %c | %c |#%c | %c | %c | %c | %c | %c |#%c | %c | %c | %c | %c |\n", board[10][0], board[10][1], board[10][2], board[10][3], board[10][4], board[10][5], board[10][6], board[10][7], board[10][8], board[10][9], board[10][10], board[10][11], board[10][12], board[10][13], board[10][14]);  
	printf("|11 |*%c | %c | %c |#%c | %c | %c | %c |*%c | %c | %c | %c |#%c | %c | %c |*%c |\n", board[11][0], board[11][1], board[11][2], board[11][3], board[11][4], board[11][5], board[11][6], board[11][7], board[11][8], board[11][9], board[11][10], board[11][11], board[11][12], board[11][13], board[11][14]);  
	printf("|12 | %c | %c |#%c | %c | %c | %c |*%c | %c |*%c | %c | %c | %c |#%c | %c | %c |\n", board[12][0], board[12][1], board[12][2], board[12][3], board[12][4], board[12][5], board[12][6], board[12][7], board[12][8], board[12][9], board[12][10], board[12][11], board[12][12], board[12][13], board[12][14]);  
	printf("|13 | %c |#%c | %c | %c | %c |$%c | %c | %c | %c |$%c | %c | %c | %c |#%c | %c |\n", board[13][0], board[13][1], board[13][2], board[13][3], board[13][4], board[13][5], board[13][6], board[13][7], board[13][8], board[13][9], board[13][10], board[13][11], board[13][12], board[13][13], board[13][14]);  
	printf("|14 |W%c | %c | %c |*%c | %c | %c | %c |W%c | %c | %c | %c |*%c | %c | %c |W%c |\n", board[14][0], board[14][1], board[14][2], board[14][3], board[14][4], board[14][5], board[14][6], board[14][7], board[14][8], board[14][9], board[14][10], board[14][11], board[14][12], board[14][13], board[14][14]);  						

	gotoxy(75,1); printf("Letter Points:");
	gotoxy(75,2); printf("1 Point - A, E, I, L, N, O, R, S, T and U");
	gotoxy(75,3); printf("2 Points - D and G");
	gotoxy(75,4); printf("3 Points - B, C, M and P");
 	gotoxy(75,5); printf("4 Points - F, H, V, W and Y");
	gotoxy(75,6); printf("5 Points - K");
	gotoxy(75,7); printf("8 Points - J and X");
	gotoxy(75,8); printf("10 Points - Q and Z");
	gotoxy(75,10); printf("Symbols:");
	gotoxy(75,11); printf("* = letter point x2");
	gotoxy(75,12); printf("$ = letter point x3");
	gotoxy(75,13); printf("# = word point x2");
	gotoxy(75,14); printf("W = word point x3");

	gotoxy(100,14);printf("      SCORE ");  
	
	gotoxy(100,16); printf("%s", p1.name);
	gotoxy(100,17); printf("%d",p1.score);
	gotoxy(100,19); printf("%s", p2.name);
	gotoxy(100,20); printf("%d",p2.score);  
	
	gotoxy(75,16); printf("         Wadah P1        ");
	gotoxy(79,17); printf(" {%c|%c|%c|%c|%c|%c|%c} ", rackP1[0], rackP1[1], rackP1[2], rackP1[3], rackP1[4], rackP1[5], rackP1[6]);
	gotoxy(75,19); printf("         Wadah P2        ");
	gotoxy(79,20); printf(" {%c|%c|%c|%c|%c|%c|%c} \n", rackP2[0], rackP2[1], rackP2[2], rackP2[3], rackP2[4], rackP2[5], rackP2[6]);
	printf("-----------------------------------------------------------------------\n");

}

void entryLetter(){
//IS: Pemain belum memainkan giliran
//FS: Pemain sudah memainkan giliran, yaitu huruf-huruf sudah dimasukkan ke board dan pemain mendapat skor; atau pemain lewati giliran
	
	i = 0; 			//iterasi agar input maksimal 7 seperti jumlah huruf di rak
	int x = 0;		//baris
	int y = 0;		//kolom
	bool segaris;  	//mengetahui apakah input ke 2 - 7 segaris dengan input pertama
	bool check_valid;
	char stillEntry, lewati;
	int counter = 0;
	char cancel;		//untuk menarik balik semua huruf
	limitnya = 0;
	do{			//perulangan jika checkAround belum true	
		first:		//goto
		i = 0;
		stopper = 0;
		//StartTimer();
        StartTimer();
		assign1_array_temp(); 		//agar data pada turn sebelumnya tidak terbawa;
		printf("Apakah anda ingin lewati('Y' untuk lewati atau 'U' untuk mengacak rak dan lewati atau 'X' untuk kembali ke menu)?\n"); // mengetahui apakah akan lanjut entry huruf atau tidak
		/*if (limitnya == 1){
			printf("\nWaktu anda habis >_<\n");
			goto lewat;
		}*/
		scanf(" %c", &lewati);
		if (stopper == 5){
            if (lewati != 'U')
            {
                goto lewat;
            }
		}
		if (lewati == 'U'){
			if(p1.isTurn==true){
				randomizeRackP1U(); 
				lewati = 'Y';
			} else{
				randomizeRackP2U();
				lewati = 'Y';
			}
		}
		lewat:
		pullback();
		if(stopper == 5){
			lewati = 'Y';
		}
		if (lewati == 'Y'){
			if(p1.isTurn==true){
				p1.turn_noPoint++;
			} else{
				p2.turn_noPoint++;
			}
			goto end;
		} 
		if (stopper == 5){
			goto lewat;
		}
		entryLetter_first();
		
		printf("Apakah anda ingin mengentry huruf lagi (entri 'Y' jika ingin lanjut memasukkan huruf)? "); // mengetahui apakah akan lanjut entry huruf atau tidak
		scanf(" %c", &stillEntry);
		if (stopper == 5){
			goto lewat;
		}
		if (stillEntry == 'Y') {
			entryLetter_second();
			entryLetter_continue(&stillEntry);
		}
		
		
		printf("Apakah anda ingin menarik semua huruf (entri 'Y' jika ingin tarik huruf)? ");
		scanf(" %c", &cancel);
		if (stopper == 5){
			goto lewat;
		}
		if (cancel == 'Y'){
			pullback();
			goto first;
		}
		
		check_valid = check();
	} while (check_valid == false);
	
	if(p1.isTurn==true){
		p1.totalTurn++;
	} else{
		p2.totalTurn++;
	}
	//EndTimer();
    //pthread_exit(NULL);
	end:	;
}

void turn(){
	entryLetter();
	printBoard();
}

void turnP1(){
//Modul untuk giliran P1
	randomizeRackP1();
	printBoard();
	printf("{ giliran p1 }\n");
	turn();
}

void turnP2(){
//Modul untuk giliran P1
	randomizeRackP2();
	printBoard();
	printf("{ giliran p2 }\n");
	turn();
}

void gotoxy(int x, int y){
                COORD coord;
                coord.X = x;
                coord.Y = y;
                SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE),coord);
}

//TIMER
void StartTimer(){
	pthread_create(&waktudalamthread, NULL, &Timer, NULL);
}

void* Timer(void* arg){
    timeLimit = TimeLimit();
    startTime = time(NULL);
    while ((difftime(time(NULL), startTime) < timeLimit)&&(stopper != 6)) {
		gotoxy(75,24); printf("\r%d detik waktu tersisa  ", timeLimit - (int)difftime(time(NULL), startTime));
		fflush(stdout);
        
        sleep(1);
        //system("cls");
	}
	printf("\nWaktu Anda Habis >_<\n");
	stopper = 5;
	//return NULL;
    pthread_exit(NULL);
}

int	TimeLimit() {
    if (p1.level_choosed == 1) {
        return 120;  // 2 menit
    } else if (p1.level_choosed == 2) {
        return 60;  // 1 menit
    } else if (p1.level_choosed == 3) {
        return 30;   // 1/2 menit
    } else {
        return 0;    // Level tidak valid
    }
}

void EndTimer(){
	pthread_join(waktudalamthread, NULL);
}
///////////
//inisialisasi awal array_temp
void assign1_array_temp(){
	int i;
	for (i = 0; i<7; i++){
		array_temp[i].baris = 20;	//diisi 20 agar diluar index board
		array_temp[i].kolom = 20;	//diisi 20 agar diluar index board
		array_temp[i].huruf = '_';
	}
}

void pullback(){
//menarik semua huruf yang ada pada board pada suatu giliran dan meletakannya kembali ke rack
	bool rackRefilled;
	int x, y, counter = 0;
	i = 0;
	if(p1.isTurn == true){			//cek p1
		do{
			rackRefilled = false;
			y = array_temp[i].baris;
			x = array_temp[i].kolom;
			while (rackRefilled == false && counter < 7){
				if (rackP1[counter] == '_'){
					rackP1[counter] = board[y][x];
					board[y][x] = '_';
					printBoard();
					rackRefilled = true;
				}
				counter++;
			}
			i++;
		} while (array_temp[i].baris < 20);			// 20 karena inisialisasi awal dari array temp jika tidak memiliki huruf, maka ia kolomnya bernilai 20
	}


	if(p2.isTurn == true){			//cek p2
		do{
			rackRefilled = false;
			y = array_temp[i].baris;
			x = array_temp[i].kolom;
			while (rackRefilled == false && counter < 7){
				if (rackP2[counter] == '_'){
					rackP2[counter] = board[y][x];
					board[y][x] = '_';
					printBoard();
					rackRefilled = true;
				}
				counter++;
			}
			i++;
		} while (array_temp[i].baris < 20);			// 20 karena inisialisasi awal dari array temp jika tidak memiliki huruf, maka ia kolomnya bernilai 20
	}
}

//// entry letter
void entryLetter_first(){
//entri huruf pertama pada masing-masing giliran	

	i = 0;
	int x, y;
	if ((p1.totalTurn == 1)&&(p2.totalTurn == 1)){  //hanya untuk giliran paling pertama ketika game dimulai
		do{
			do{
				printf("masukkan suatu huruf untuk kotak (7,7):");
				scanf(" %c", &array_temp[i].huruf);
				array_temp[i].kolom = 7;
				array_temp[i].baris = 7;					
			} while (checkRack() == false);
		} while (checkIndex() == false);
	} else {			//selain pada giLiran paling pertama
		do{
			do{
				printf("input ke 1: kolom baris huruf (eg: 7 8 A):");
				scanf(" %d %d %c", &array_temp[i].kolom, &array_temp[i].baris, &array_temp[i].huruf);					
			} while (checkRack() == false);
		} while (checkIndex() == false);		
	}
	
	y = array_temp[i].baris;
	x = array_temp[i].kolom;
	board[y][x] = array_temp[i].huruf;
	printBoard();
	i++;
}

void entryLetter_second(){
//entri huruf kedua pada masing-masing giliran
	bool segaris = false;
	segaris_baris = false;
	segaris_kolom = false;
	int x, y;

	//entry kedua, sebagai acuan apakah segaris menggunakan kolom atau baris
	do {
		do{
			do {
				printf("input ke 2: kolom baris huruf (eg: 7 8 A):");
				scanf(" %d %d %c", &array_temp[i].kolom, &array_temp[i].baris, &array_temp[i].huruf);
								
			} while (checkIndex() == false);
		} while (checkLine() == false);	
	} while (checkRack() == false);			

	
	//print board
	y = array_temp[i].baris;
	x = array_temp[i].kolom;
	board[y][x] = array_temp[i].huruf;
	printBoard();
	i++;
}

void entryLetter_continue(char *stillEntry){
//entri huruf ketiga-keempat pada masing-masing giliran. Ketika modul ini dimulai, program sudah punya data apakah pemain mengentrikan segaris secara vertikal atau secara horizontal

	char still;
	int x, y;
	if (segaris_kolom){
		do{
			printf("Apakah anda ingin mengentry huruf lagi (entri 'Y' jika ingin lanjut memasukkan huruf)? ");
			scanf(" %c", &still);
			if (still == 'Y') {	
				do {
					do{
						printf("input ke-%d: baris huruf (eg: 8 A || kolom yang sudah terisi : %d):", i+1, array_temp[0].kolom);
						scanf(" %d %c", &array_temp[i].baris, &array_temp[i].huruf);
						array_temp[i].kolom = array_temp[0].kolom;							
					} while (checkIndex() == false);
				} while (checkRack() == false);
				y = array_temp[i].baris;
				x = array_temp[i].kolom;
				board[y][x] = array_temp[i].huruf;					
				printBoard();
			}
			i++;
		} while (still == 'Y' && i < 7);
	} else {
		do{
			printf("Apakah anda ingin mengentry huruf lagi (entri 'Y' jika ingin lanjut memasukkan huruf)? ");
			scanf(" %c", &still);
			if (still == 'Y') {
				do {
					do{
						printf("input ke-%d: kolom huruf (eg: 8 A || baris sudah terisi oleh %d):", i+1, array_temp[0].baris);
						scanf(" %d %c", &array_temp[i].kolom, &array_temp[i].huruf);
						array_temp[i].baris = array_temp[0].baris;							
					} while (checkIndex() == false);
				} while (checkRack() == false);
				y = array_temp[i].baris;
				x = array_temp[i].kolom;
				board[y][x] = array_temp[i].huruf;
				printBoard();
			}
			i++;
		} while (still == 'Y' && i < 7);
	}
	
	*stillEntry = still;
}

//check
int check(){
//mengembalikan keterangan apakah huruf-huruf yang dientry sudah memenuhi aturan game
	
	bool check = false, noSpace, isAround, isWord, spaceIsWord;
	checkNoSpace(&noSpace, &spaceIsWord);
	if (noSpace == false){
		pullback();
		printf("huruf-huruf yang Anda entry tidak bersambung!\n");
	} else {
		isAround = checkAround(spaceIsWord);
		if (isAround == false){
			pullback();
			printf("huruf-huruf yang di-entry harus bersambung dengan huruf yang sudah ada di board!\n");
		} else {
			isWord = checkWord();
			if (isWord == false){
				pullback();
				printf("Tidak membentuk suatu kata dalam bahasa Inggris!\n");
			}
		}

	}
	
	if (noSpace == true && isAround == true && isWord == true){
		check = true;
	}
	return check;
}

int checkRack(){
//cek apakah huruf yang akan dientri pada board itu tersedia atau tidak pada rack
	
	int counter = 0;
	bool available = false;	// untuk P1
	if (p1.isTurn == true){
		do {												//cek apakah huruf yang dientrykan terdapat pada rack
			if (rackP1[counter] == array_temp[i].huruf){
				available = true;
			} else {
				counter++;
			}
		} while (counter < 7 && available == false);
		
		if (available == true){
			rackP1[counter] = '_';
		} else {
			printf("huruf tidak ada di rack\n");
		}
	} else { //untuk p2
		do {												//cek apakah huruf yang dientrykan terdapat pada rack
			if (rackP2[counter] == array_temp[i].huruf){
				available = true;
			} else {
				counter++;
			}
		} while (counter < 7 && available == false);
		
		if (available == true){
			rackP2[counter] = '_';
		} else {
			printf("huruf tidak ada di rack\n");
		}
	}
	
	return available;
}

int checkIndex(){
//Cek apakah index board yang akan dimasukkan sebuah huruf itu kosong atau sudah terisi
	
	bool available;
	int x = array_temp[i].kolom;
	int y = array_temp[i].baris;
	if (board [y][x] == '_' ){
		available = true;
	} else {
		available = false;
		printf("sudah ada huruf di koordinat tersebut\n");
	}
	
	
	return available;
}

int checkLine(){
//mengembalikan keterangan bahwa pemain akan mengentry secara segaris kolom atau segaris baris. Bisa diketahui ketika pemain sudah menginput huruf yg kedua

	bool segaris;
	if (array_temp[i].kolom == array_temp[0].kolom){
		segaris = true;
		segaris_kolom = true;
	} else if (array_temp[i].baris == array_temp[0].baris){
		segaris = true;
		segaris_baris = true;
	} else {
		segaris = false;
		printf("tidak segaris!\n");
		
	}	
	
	return segaris;
}

void checkNoSpace(bool *line, bool *spaceIsWord){
//Modul untuk cek apakah ada kotak yang kosong di antara huruf-huruf yang diinput atau tidak
//Jika diantara huruf-huruf yang diinput terdapat huruf yang telah ada sebelumnya (hasil dari giliran-giliran sebelumnya), maka spaceIsWord true
	
	int min = minBoard(), max = maxBoard(), x, y;		//min untuk mengetahui index array board yang paling kecil di entry
	int m, counter, a ;		//m, a dan counter adalah sebagai iterasi
	*spaceIsWord=false;
	if (i == 1){
		*line = true;
	
	} else if (segaris_baris){
		*line = false;
		counter = 0;
		m = min;
		do{		//mencari apakah berurutan atau tidak
			*line = false;
			a = 0;
			do {
				if (m+1 == array_temp[a].kolom){
					*line = true;
				} 
				a++;
				
			} while (array_temp[a].kolom < 20 && *line == false);
			
			if(*line == false){	//check apakah di board sudah terisi di koordinat yang kosong ini atau tidak
				y = array_temp[0].baris;
				x = m + 1;
				if (board[y][x] != '_'){  
					*line = true;
					*spaceIsWord = true;
				}
			}
			counter++;
			m++;
		} while (array_temp[counter+1].kolom < 20 && *line == true);//karena jika array_temp tidak diisi apa-apa, dia bernilai awal 20
	
	}else {						//segaris kolom
		*line = false;
		counter = 0;
		m = min;
		do{		//mencari apakah berurutan atau tidak
			*line = false;
			a = 0;
			do {
				if (m+1 == array_temp[a].baris){
					*line = true;
				} 
				a++;
				
			} while (array_temp[a].baris < 20 && *line == false);
			
			if(*line == false){	//check apakah di board sudah terisi di koordinat yang kosong ini atau tidak
				y = array_temp[0].kolom;
				x = m + 1;				
				if (board[x][y] != '_'){  
					*line = true;
					*spaceIsWord = true;
				}
			}
			counter++;
			m++;
		} while (array_temp[counter+1].baris < 20 && *line == true);//karena jika array_temp tidak diisi apa-apa, dia bernilai awal 20
	}
}

bool checkAround(bool spaceIsWord){
//di selain giliran pertama pemain pertama, akan cek apakah salah satu huruf yang dimasukkan bertempelan dengan salah satu huruf yang terbentuk pada giliran-giliran sebelumnya
	
	int min, max, m, x, y, right, left, up, down;
	bool isAround = false;
	min = minBoard();
	max = maxBoard();
	if (p1.totalTurn == 1){
		isAround = true;
	} else {
		if (segaris_kolom){
			x = array_temp[0].kolom;
			if (spaceIsWord == true){
				isAround = true;
			} else if (board[min - 1][x] != '_'){
				isAround = true;
			} else if (board[max + 1][x] != '_'){
				isAround = true;
			} else {
				left = x - 1;
				right = x + 1;
				m = min;
				while (m <= max && isAround == false){
					if (board[m][right] != '_' || board[m][left] != '_'){
						isAround = true;
					}
					m++;
				}
			}
		} else {
			y = array_temp[0].baris;
			if (board[y][min - 1] != '_'){
				isAround = true;
			} else if (board[y][max + 1] != '_'){
				isAround = true;
			} else {
				up = y - 1;
				down = y + 1;
				m = min;
				while (m <= max && isAround == false){
					if (board[up][m] != '_' || board[down][m] != '_'){
						isAround = true;
					}
					m++;
				}
			}	
		}
	}
	return isAround;	
}

bool checkWord(){
//cek apakah pada suatu giliran bisa membentuk suatu kata
	bool isWord = false, isFormedWord = false;
	int a, b, c, d, e, totalWords = 0;
	temp array_check[15];
				
	for (e=0; e < 15; e++){   //agar array kosong
		array_check[e].huruf = 0;
		array_check[e].kolom = 20;	//20 sebagai tanda bahwa di luar board
		array_check[e].baris = 20;	//20 sebagai tanda bahwa di luar board
	}	
	
	for (a = 0; a < 15; a++){			//check horizontal
		for (b = 0; b < 15; b++){
			e = 0;
			while (e < 15 && array_check[e].huruf != 0){   //agar array kosong
				array_check[e].huruf = 0;
				array_check[e].kolom = 20;	//20 sebagai tanda bahwa di luar board
				array_check[e].baris = 20;	//20 sebagai tanda bahwa di luar board
				e++;
			}
			c = b;
			if (board[a][c] != '_'){
				//check horizontal
				d = 0;
				while (c < 15 && board[a][c] != '_'){
					array_check[d].huruf =  board[a][c];
					array_check[d].baris = a;
					array_check[d].kolom = c;
					d++;
					c++;
				}
				isFormedWord = checkFormedWords(array_check, d);
				if (isFormedWord == false && d > 1){
					isWord = toDictionary(array_check);
					if (isWord == true){
						totalWords++;
						arrFormedWords[formedWords][0].baris = array_check[0].baris;
						arrFormedWords[formedWords][0].kolom = array_check[0].kolom;
						arrFormedWords[formedWords][1].baris = array_check[d-1].baris;
						arrFormedWords[formedWords][1].kolom = array_check[d-1].kolom;
						formedWords++;		
						scoring(array_check , d);
										
					}
					isWord = false;
				}
				
				//check vertical
				e = 0;
				while (e < 15 && array_check[e].huruf != 0){   //agar array kosong
					array_check[e].huruf = 0;
					array_check[e].kolom = 20;	//20 sebagai tanda bahwa di luar board
					array_check[e].baris = 20;	//20 sebagai tanda bahwa di luar board
					e++;
				}
				c = a;
				d = 0;
				while (c < 15 && board[c][b] != '_'){
					array_check[d].huruf =  board[c][b];
					array_check[d].kolom = b;
					array_check[d].baris = c;
					d++;
					c++;
				}
				isFormedWord = checkFormedWords(array_check, d);
				if (isFormedWord == false){
					isWord = toDictionary(array_check);
					if (isWord == true){
						totalWords++;
						arrFormedWords[formedWords][0].baris = array_check[0].baris;
						arrFormedWords[formedWords][0].kolom = array_check[0].kolom;
						arrFormedWords[formedWords][1].baris = array_check[d-1].baris;
						arrFormedWords[formedWords][1].kolom = array_check[d-1].kolom;
						formedWords++;
						scoring(array_check , d);
					}
					isWord = false;
				}
			}
		}
	}
	
	if (totalWords != 0){
		isWord = true;
	}
	
	return isWord;
}

bool checkFormedWords(temp array_check[], int b){
// cek apakah index-index yang diperiksa adalah index-index yang pada giliran-giliran sebelumnya sudah terbentuk suatu kata

	int a = 0, m, n, o, p;		//iteration
	bool isFormedWord = false;
	m = array_check[0].baris;
	n = array_check[0].kolom;
	o = array_check[b-1].baris;
	p = array_check[b-1].kolom;
	
	while (a < formedWords && isFormedWord == false){
		if ((m >= arrFormedWords[a][0].baris && n >= arrFormedWords[a][0].kolom) && (o <= arrFormedWords[a][1].baris && p <= arrFormedWords[a][1].kolom)){
			isFormedWord = true;
		}
		a++;
	}
	return isFormedWord;
	
}

/////KAMUS
bool toDictionary(temp array_check[]){
// membandingkan huruf-huruf yang dicek, apakah ada pada kamus atau tidak

	bool exist = false;
	int counter;
	char word[30];
	char checkWord[15];
	
	for (counter = 0; counter < 15; counter++){
		checkWord[counter] = tolower(array_check[counter].huruf);
	}
	FILE *dict;
	dict = fopen("data/Dictionary.txt","r");
	rewind(dict);
	fscanf(dict, "%s\n", &word);
	while(!feof(dict) && exist == false){
		if(strcmp(checkWord,word)==0){
			exist = true;
		}else{
			fscanf(dict, "%s\n", &word);
	 }
	}
	
	fclose(dict);
	
	return exist;
}



//////PENENTUAN INDEX
int minBoard(){
//mengetahui index terkecil pada huruf-huruf yang dientri (index paling atas / index paling kiri)	

	int counter = 0, min;
	if (segaris_kolom){
		min = array_temp[0].baris;
		do {		//mencari nilai yang paling kecil
			if (array_temp[counter].baris < min){
				min = array_temp[counter].baris;
			}
			counter++;
		} while (array_temp[counter].baris < 20);		//karena jika array_temp tidak diisi apa-apa, dia bernilai awal 20
	} else {
		min = array_temp[0].kolom;
		do {		//mencari nilai yang paling kecil
			if (array_temp[counter].kolom < min){
				min = array_temp[counter].kolom;
			}
			counter++;
		} while (array_temp[counter].kolom < 20);		//karena jika array_temp tidak diisi apa-apa, dia bernilai awal 20
	}
	return min;
}

int maxBoard(){
//mengetahui index terbesar pada huruf-huruf yang dientri (index paling bawah / index paling kanan)
	int counter = 0, max;
	if (segaris_kolom){
		max = array_temp[0].baris;
		do {		//mencari nilai yang paling kecil
			if (array_temp[counter].baris > max){
				max = array_temp[counter].baris;
			}
			counter++;
		} while (array_temp[counter].baris < 20);		//karena jika array_temp tidak diisi apa-apa, dia bernilai awal 20
	} else {
		max = array_temp[0].kolom;
		do {		//mencari nilai yang paling kecil
			if (array_temp[counter].kolom > max){
				max = array_temp[counter].kolom;
			}
			counter++;
		} while (array_temp[counter].kolom < 20);		//karena jika array_temp tidak diisi apa-apa, dia bernilai awal 20
	}
	return max;
}

////////SCORING
void scoring(temp array_check[], int b){
//memberi skor pada pemain
	int scor_temp=0, a, point;
	char letter_temp;
	
	for(a = 0; a <= b-1; a++){
		letter_temp = array_check[a].huruf;
		switch(letter_temp){ 
			 case 'A': point = p1.A.point; break;
			 case 'B': point = p1.B.point; break; 
			 case 'C': point = p1.C.point; break;
			 case 'D': point = p1.D.point; break;
			 case 'E': point = p1.E.point; break;
			 case 'F': point = p1.F.point; break;
			 case 'G': point = p1.G.point; break;
			 case 'H': point = p1.H.point; break;
			 case 'I': point = p1.I.point; break;
			 case 'J': point = p1.J.point; break;
			 case 'K': point = p1.K.point; break;
			 case 'L': point = p1.L.point; break;
			 case 'M': point = p1.M.point; break;
			 case 'N': point = p1.N.point; break;
			 case 'O': point = p1.O.point; break;
			 case 'P': point = p1.P.point; break;
			 case 'Q': point = p1.Q.point; break;
			 case 'R': point = p1.R.point; break;
			 case 'S': point = p1.S.point; break;
			 case 'T': point = p1.T.point; break;
			 case 'U': point = p1.U.point; break;
			 case 'V': point = p1.V.point; break;
			 case 'W': point = p1.W.point; break;
			 case 'X': point = p1.X.point; break;
			 case 'Y': point = p1.Y.point; break;
			 case 'Z': point = p1.Z.point; break; 
		}
		bonusLetter(&point, array_check, a);
		scor_temp += point;
	}
	for(a = 0; a <= b-1; a++){
		bonusWord(&scor_temp, array_check, a);
	}
	
	
	if (p1.isTurn == true){
		p1.score += scor_temp;
		p1.turn_noPoint = 0;
	} else {
		p2.score += scor_temp;
		p2.turn_noPoint = 0;
	}
}

////////UBIN BONU$
void bonusLetter(int *point, temp array_check[] , int a) {
//Jika huruf pada kata yang terbentuk menyentuh index bonus huruf, maka poin huruf tersebut akan dikali 2 atau dikali 3
	int y,x;
	y = array_check[a].baris;
	x = array_check[a].kolom;
	
	if ( (y == 0 && x == 3) || (y == 3 && x == 0) ||
		 (y == 0 && x == 11) || (y == 11 && x == 0) ||
		 (y == 2 && x == 6) || (y == 6 && x == 2) ||
		 (y == 2 && x == 8) || (y == 8 && x == 2) ||
		 (y == 3 && x == 7) || (y == 7 && x == 3) ||
		 (y == 6 && x == 8) || (y == 8 && x == 6) ||
		 (y == 8 && x == 8) || (y == 6 && x == 6) ||
		 (y == 8 && x == 12) || (y == 12 && x == 8) ||
		 (y == 11 && x == 7) || (y == 7 && x == 11) ||
		 (y == 11 && x == 14) || (y == 14 && x == 11) ||
		 (y == 12 && x == 6) || (y == 6 && x == 12) ||
		 (y == 14 && x == 3) || (y == 3 && x == 14)
	){
		*point *= 2;
	}
	if ( (y == 1 && x == 5) || (y == 5 && x == 1) ||
		 (y == 1 && x == 9) || (y == 9 && x == 1) ||
		 (y == 5 && x == 5) || (y == 9 && x == 9) ||
		 (y == 5 && x == 13) || (y == 13 && x == 5) ||
		 (y == 5 && x == 9) || (y == 9 && x == 5) ||
		 (y == 9 && x == 13) || (y == 13 && x == 9) 
	){
		*point *= 3;
	}
}

void bonusWord(int *scor_temp, temp array_check[], int a){
//Jika kata yang terbentuk menyentuh index bonus kata, maka poin huruf tersebut akan dikali 2 atau dikali 3
	int y,x;
	y = array_check[a].baris;
	x = array_check[a].kolom;
	
	if ( (y == 1 && x == 1) || (y == 2 && x == 2) ||
		 (y == 3 && x == 3) || (y == 4 && x == 4) ||
		 (y == 11 && x == 11) || (y == 12 && x == 12) ||
		 (y == 10 && x == 10) || (y == 13 && x == 13) ||
		 (y == 1 && x == 13) || (y == 13 && x == 1) ||
		 (y == 2 && x == 12) || (y == 12 && x == 2) ||
		 (y == 3 && x == 11) || (y == 11 && x == 3) ||
		 (y == 4 && x == 10) || (y == 10 && x == 4) 
	){
		*scor_temp *= 2;
	}
	if ( (y == 0 && x == 0) || (y == 14 && x == 14) ||
		 (y == 0 && x == 14) || (y == 14 && x == 0) ||
		 (y == 7 && x == 14) || (y == 14 && x == 7) ||
		 (y == 0 && x == 7) || (y == 7 && x == 0) 
	){
		*scor_temp *= 3;
	}	
}

//inisialisasi letterBlock
void assign1_LetterBlock(){
	p1.A.letter = 'A';		p1.A.totalLetter = 9;		p1.A.point = 1;
	p1.B.letter = 'B';		p1.B.totalLetter = 2;		p1.B.point = 3;
	p1.C.letter = 'C';		p1.C.totalLetter = 2;		p1.C.point = 3;
	p1.D.letter = 'D';		p1.D.totalLetter = 4;		p1.D.point = 2;
	p1.E.letter = 'E';		p1.E.totalLetter = 12;		p1.E.point = 1;
	p1.F.letter = 'F';		p1.F.totalLetter = 2;		p1.F.point = 4;
	p1.G.letter = 'G';		p1.G.totalLetter = 3;		p1.G.point = 2;
	p1.H.letter = 'H';		p1.H.totalLetter = 2;		p1.H.point = 4;
	p1.I.letter = 'I';		p1.I.totalLetter = 9;		p1.I.point = 1;
	p1.J.letter = 'J';		p1.J.totalLetter = 1;		p1.J.point = 8;
	p1.K.letter = 'K';		p1.K.totalLetter = 1;		p1.K.point = 5;
	p1.L.letter = 'L';		p1.L.totalLetter = 4;		p1.L.point = 1;
	p1.M.letter = 'M';		p1.M.totalLetter = 2;		p1.M.point = 3;
	p1.N.letter = 'N';		p1.N.totalLetter = 6;		p1.N.point = 1;
	p1.O.letter = 'O';		p1.O.totalLetter = 8;		p1.O.point = 1;
	p1.P.letter = 'P';		p1.P.totalLetter = 2;		p1.P.point = 3;
	p1.Q.letter = 'Q';		p1.Q.totalLetter = 1;		p1.Q.point = 10;
	p1.R.letter = 'R';		p1.R.totalLetter = 6;		p1.R.point = 1;
	p1.S.letter = 'S';		p1.S.totalLetter = 4;		p1.S.point = 1;
	p1.T.letter = 'T';		p1.T.totalLetter = 6;		p1.T.point = 1;
	p1.U.letter = 'U';		p1.U.totalLetter = 4;		p1.U.point = 1;
	p1.V.letter = 'V';		p1.V.totalLetter = 2;		p1.V.point = 4;
	p1.W.letter = 'W';		p1.W.totalLetter = 2;		p1.W.point = 4;
	p1.X.letter = 'X';		p1.X.totalLetter = 1;		p1.X.point = 8;
	p1.Y.letter = 'Y';		p1.Y.totalLetter = 2;		p1.Y.point = 4;
	p1.Z.letter = 'Z';		p1.Z.totalLetter = 1;		p1.Z.point = 10;
	
	p2.A.letter = 'A';		p2.A.totalLetter = 9;		p2.A.point = 1;
	p2.B.letter = 'B';		p2.B.totalLetter = 2;		p2.B.point = 3;
	p2.C.letter = 'C';		p2.C.totalLetter = 2;		p2.C.point = 3;
	p2.D.letter = 'D';		p2.D.totalLetter = 4;		p2.D.point = 2;
	p2.E.letter = 'E';		p2.E.totalLetter = 12;		p2.E.point = 1;
	p2.F.letter = 'F';		p2.F.totalLetter = 2;		p2.F.point = 4;
	p2.G.letter = 'G';		p2.G.totalLetter = 3;		p2.G.point = 2;
	p2.H.letter = 'H';		p2.H.totalLetter = 2;		p2.H.point = 4;
	p2.I.letter = 'I';		p2.I.totalLetter = 9;		p2.I.point = 1;
	p2.J.letter = 'J';		p2.J.totalLetter = 1;		p2.J.point = 8;
	p2.K.letter = 'K';		p2.K.totalLetter = 1;		p2.K.point = 5;
	p2.L.letter = 'L';		p2.L.totalLetter = 4;		p2.L.point = 1;
	p2.M.letter = 'M';		p2.M.totalLetter = 2;		p2.M.point = 3;
	p2.N.letter = 'N';		p2.N.totalLetter = 6;		p2.N.point = 1;
	p2.O.letter = 'O';		p2.O.totalLetter = 8;		p2.O.point = 1;
	p2.P.letter = 'P';		p2.P.totalLetter = 2;		p2.P.point = 3;
	p2.Q.letter = 'Q';		p2.Q.totalLetter = 1;		p2.Q.point = 10;
	p2.R.letter = 'R';		p2.R.totalLetter = 6;		p2.R.point = 1;
	p2.S.letter = 'S';		p2.S.totalLetter = 4;		p2.S.point = 1;
	p2.T.letter = 'T';		p2.T.totalLetter = 6;		p2.T.point = 1;
	p2.U.letter = 'U';		p2.U.totalLetter = 4;		p2.U.point = 1;
	p2.V.letter = 'V';		p2.V.totalLetter = 2;		p2.V.point = 4;
	p2.W.letter = 'W';		p2.W.totalLetter = 2;		p2.W.point = 4;
	p2.X.letter = 'X';		p2.X.totalLetter = 1;		p2.X.point = 8;
	p2.Y.letter = 'Y';		p2.Y.totalLetter = 2;		p2.Y.point = 4;
	p2.Z.letter = 'Z';		p2.Z.totalLetter = 1;		p2.Z.point = 10;
}

void assign1_Rack(){
//IS: isi Rack masih tidak beraturan
//FS: Isi rack beraturan, terisi dengan '_'
	
	for (i = 0; i<7; i++){
		rackP1[i]='_';
	}
	for (i = 0; i<7; i++){
		rackP2[i]='_';
	}
}

//inisialisasi awal board
void assign1_Board(){
//IS: isi board masih tidak beraturan
//FS: Isi board beraturan, terisi dengan '_'
	
	int x, y;
	for (y = 0; y < 15; y++){
		for (x = 0; x < 15; x++){
			board[y][x]='_';
		}
	}
}