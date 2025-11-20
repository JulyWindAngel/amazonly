/*
¿Ó‘• 2500012714
yu_li25@stu.pku.edu.cn

TIME:2025.11

*/

/*
11.19
Problems:
1.sometimes clicks are not sensative
2.when I move the queens or arrows,sometimes the graphics are not smooth
3.the queens can be pulled by pressing the left button continiously
4.when I leave the game and play the new game,the arrows of the last game are remained.//solved in 2025.11.20

*/

/*
11.20
Solutions:
1.when I leave the game and play the new game,the arrows of the last game are remained.
reason:the function "memset" is wrongly used.
BLOCKS*BLOCKS=64 equals to the quantitum of int ,while the third parameter of memset need the number of bites,which is BLOCKS*BLOCKS*64.

*/

#include<iostream>
#include<graphics.h>
#include<Windows.h>
#include<algorithm>
#include<cstring>

using namespace std;

const int WIDTH = 1000;
const int HEIGHT = 700;
const int BLOCKS = 8;
const int BLOCKLENGTH = 64;
const int HALFBLOCKLENGTH = BLOCKLENGTH / 2;
const int EDGELENGTH = (HEIGHT - BLOCKS * BLOCKLENGTH) / 2;

void DrawTheBoard();
void DrawTheMenu();
void InTheMenu();
void NewGame();
void ContinueGame();
void PastGames();
void QuitGame();
void InGame();
void TEMPORARY();
void isChosen(int xrecieve,int yrecieve);
void MoveQueen(bool queencolor, int queennum);
void SetArrow(int xrecieve, int yrecieve);
ExMessage MouseLeftButtonClick();

int ArrowInBoard[BLOCKS][BLOCKS] = {};

struct queen {
	int x;
	int y;
};

queen whitequeen[4];
queen blackqueen[4];

int main() {
	initgraph(WIDTH, HEIGHT);
	InTheMenu();
	return 0;
}

void DrawTheMenu() {
	setbkcolor(CYAN);
	cleardevice();
	setfillcolor(YELLOW);
	int ydrawmenu;
	int widthdrawmenu = WIDTH * 4 / 5;
	for (ydrawmenu = (HEIGHT - BLOCKS * BLOCKLENGTH) / 2; ydrawmenu < (HEIGHT + BLOCKS * BLOCKLENGTH) / 2; ydrawmenu += 2 * BLOCKLENGTH) {
		solidrectangle( (WIDTH-widthdrawmenu)/2, ydrawmenu, (WIDTH + widthdrawmenu) / 2, ydrawmenu+BLOCKLENGTH);
	}
	settextcolor(BLACK);
	setbkcolor(YELLOW);
	outtextxy((WIDTH - widthdrawmenu) / 2, (HEIGHT - BLOCKS * BLOCKLENGTH) / 2, _T("NEW GAME"));
	outtextxy((WIDTH - widthdrawmenu) / 2, (HEIGHT - BLOCKS * BLOCKLENGTH) / 2 + 2 * BLOCKLENGTH, _T("CONTINUE"));
	outtextxy((WIDTH - widthdrawmenu) / 2, (HEIGHT - BLOCKS * BLOCKLENGTH) / 2 + 4 * BLOCKLENGTH, _T("PAST GAMES"));
	outtextxy((WIDTH - widthdrawmenu) / 2, (HEIGHT - BLOCKS * BLOCKLENGTH) / 2 + 6 * BLOCKLENGTH, _T("QUIT"));
}//DrawTheMEnu


void InTheMenu() {
	DrawTheMenu();
	flushmessage();
	ExMessage mouseclick;
	//BeginBatchDraw();
	while (1) {
		mouseclick = getmessage(EX_MOUSE);
		int widthdrawmenu = WIDTH * 4 / 5;
		if (mouseclick.lbutton && mouseclick.x >= (WIDTH - widthdrawmenu) / 2 && mouseclick.x <= (WIDTH + widthdrawmenu) / 2) {
			switch ((mouseclick.y - BLOCKLENGTH) / BLOCKLENGTH) {
			case 0:NewGame(); return;
			case 2:ContinueGame(); return;
			case 4:PastGames(); return;
			case 6:QuitGame(); return;
			}
		}
		//FlushBatchDraw();
		//Sleep(10);
		mouseclick.lbutton = 0;
	}
	//EndBatchDraw();
}//InTheMenu



void DrawTheBoard() {
	setbkcolor(CYAN);
	cleardevice();
	int xdrawboard, ydrawboard;
	int flagdrawboard = 0;
	for (ydrawboard = (HEIGHT - BLOCKS * BLOCKLENGTH) / 2; ydrawboard < (HEIGHT + BLOCKS * BLOCKLENGTH) / 2; ydrawboard += BLOCKLENGTH) {
		for (xdrawboard = (HEIGHT - BLOCKS * BLOCKLENGTH) / 2; xdrawboard < (HEIGHT + BLOCKS * BLOCKLENGTH) / 2; xdrawboard += BLOCKLENGTH) {
			if (flagdrawboard % 2) {
				setfillcolor(WHITE);
			}
			else {
				setfillcolor(LIGHTGRAY);
			}
			solidrectangle(xdrawboard, ydrawboard, xdrawboard + BLOCKLENGTH, ydrawboard + BLOCKLENGTH);
			flagdrawboard++;
		}
		flagdrawboard++;
	}
	char numbersOfBoard ='0';
	for (xdrawboard = (HEIGHT - BLOCKS * BLOCKLENGTH) / 2; xdrawboard < (HEIGHT + BLOCKS * BLOCKLENGTH) / 2; xdrawboard += BLOCKLENGTH) {
		outtextxy(xdrawboard+30, (HEIGHT - BLOCKS * BLOCKLENGTH) / 2 - 32, numbersOfBoard);
		outtextxy((HEIGHT - BLOCKS * BLOCKLENGTH) / 2 - 32,xdrawboard + 30, numbersOfBoard);
		numbersOfBoard++;
	}
	//board

	setfillcolor(LIGHTGRAY);
	setbkcolor(LIGHTGRAY);
	settextcolor(BLACK);
	solidrectangle((HEIGHT - BLOCKS * BLOCKLENGTH) / 2 + 10 * BLOCKLENGTH, (HEIGHT - BLOCKS * BLOCKLENGTH) / 2, (HEIGHT - BLOCKS * BLOCKLENGTH) / 2 + 13 * BLOCKLENGTH, (HEIGHT - BLOCKS * BLOCKLENGTH) / 2 + BLOCKLENGTH);
	solidrectangle((HEIGHT - BLOCKS * BLOCKLENGTH) / 2 + 10 * BLOCKLENGTH, (HEIGHT - BLOCKS * BLOCKLENGTH) / 2+2*BLOCKLENGTH, (HEIGHT - BLOCKS * BLOCKLENGTH) / 2 + 13 * BLOCKLENGTH, (HEIGHT - BLOCKS * BLOCKLENGTH) / 2 + 3*BLOCKLENGTH);
	outtextxy((HEIGHT - BLOCKS * BLOCKLENGTH) / 2 + 10 * BLOCKLENGTH, (HEIGHT - BLOCKS * BLOCKLENGTH) / 2 + 2 * BLOCKLENGTH, _T("LEAVE"));
	solidrectangle((HEIGHT - BLOCKS * BLOCKLENGTH) / 2 + 10 * BLOCKLENGTH, (HEIGHT - BLOCKS * BLOCKLENGTH) / 2+4*BLOCKLENGTH, (HEIGHT - BLOCKS * BLOCKLENGTH) / 2 + 13 * BLOCKLENGTH, (HEIGHT - BLOCKS * BLOCKLENGTH) / 2 + 5*BLOCKLENGTH);
	outtextxy((HEIGHT - BLOCKS * BLOCKLENGTH) / 2 + 10 * BLOCKLENGTH, (HEIGHT - BLOCKS * BLOCKLENGTH) / 2 + 4 * BLOCKLENGTH, _T("RESIGN"));
	solidrectangle((HEIGHT - BLOCKS * BLOCKLENGTH) / 2 + 10 * BLOCKLENGTH, (HEIGHT - BLOCKS * BLOCKLENGTH) / 2+6*BLOCKLENGTH, (HEIGHT - BLOCKS * BLOCKLENGTH) / 2 + 13 * BLOCKLENGTH, (HEIGHT - BLOCKS * BLOCKLENGTH) / 2 + 7*BLOCKLENGTH);
}//DrawTheBoard


void DrawQueenArrow(){
	DrawTheBoard();
	int xDrawQueenArrow, yDrawQueenArrow;

	//draw the arrows
	setfillcolor(BLUE);
	for (xDrawQueenArrow = 0; xDrawQueenArrow < BLOCKS; xDrawQueenArrow++) {
		for (yDrawQueenArrow = 0; yDrawQueenArrow < BLOCKS; yDrawQueenArrow++) {
			if (ArrowInBoard[xDrawQueenArrow][yDrawQueenArrow]==1) {
				solidcircle(EDGELENGTH + (xDrawQueenArrow)*BLOCKLENGTH + HALFBLOCKLENGTH, EDGELENGTH + yDrawQueenArrow * BLOCKLENGTH + HALFBLOCKLENGTH,HALFBLOCKLENGTH/2);
			}
		}
	}

	//draw the queens
	setlinecolor(BLACK);
	int iDrawQueenArrow;
	for (iDrawQueenArrow = 0; iDrawQueenArrow < 4; iDrawQueenArrow++) {
		setfillcolor(BLACK);
		fillcircle(blackqueen[iDrawQueenArrow].x * BLOCKLENGTH + EDGELENGTH + HALFBLOCKLENGTH, blackqueen[iDrawQueenArrow].y * BLOCKLENGTH + EDGELENGTH + HALFBLOCKLENGTH, HALFBLOCKLENGTH / 2);
		setfillcolor(WHITE);
		fillcircle(whitequeen[iDrawQueenArrow].x * BLOCKLENGTH + EDGELENGTH + HALFBLOCKLENGTH, whitequeen[iDrawQueenArrow].y * BLOCKLENGTH + EDGELENGTH + HALFBLOCKLENGTH, HALFBLOCKLENGTH / 2);
	}

	

}

void NewGame() {
	memset(ArrowInBoard, 0, sizeof(ArrowInBoard));
	//int iNewGame;
	
	
	//initialize the queens
	blackqueen[0].x = 0;
	blackqueen[0].y = 2;
	blackqueen[1].x = 2;
	blackqueen[1].y = 0;
	blackqueen[2].x = 5;
	blackqueen[2].y = 0;
	blackqueen[3].x = 7;
	blackqueen[3].y = 2;

	whitequeen[0].x = 7;
	whitequeen[0].y = 5;
	whitequeen[1].x = 5;
	whitequeen[1].y = 7;
	whitequeen[2].x = 2;
	whitequeen[2].y = 7;
	whitequeen[3].x = 0;
	whitequeen[3].y = 5;
	//DrawQueenArrow();

	InGame();
}

void ContinueGame() {
	TEMPORARY();
}

void PastGames() {
	TEMPORARY();
}

void QuitGame() {
	setbkcolor(CYAN);
	cleardevice();
	outtextxy(WIDTH / 2, HEIGHT / 2, _T("GOODBYE!"));
	Sleep(500);
	//TEMPORARY();
}

void InGame() {//the soul part of front-end
	ExMessage ingame;
	int flagingame=0;
	//BeginBatchDraw();
	DrawQueenArrow();
	while (!flagingame){
		//DrawQueenArrow();
		ingame = getmessage(EX_MOUSE);
		if (ingame.lbutton) {
			if (ingame.x >= (HEIGHT - BLOCKS * BLOCKLENGTH) / 2 + 10 * BLOCKLENGTH && ingame.x <= (HEIGHT - BLOCKS * BLOCKLENGTH) / 2 + 13 * BLOCKLENGTH) {
				switch (ingame.y / BLOCKLENGTH) {
				case 3:flagingame = 3; break;
				case 5:flagingame = 5; break;
				}
			}
			else if (ingame.x >= EDGELENGTH && ingame.x <= EDGELENGTH + BLOCKS * BLOCKLENGTH && ingame.y >= EDGELENGTH && ingame.y < +EDGELENGTH + BLOCKS * BLOCKLENGTH) {
				int xingame = (ingame.x-EDGELENGTH) / BLOCKLENGTH;
				int yingame = (ingame.y-EDGELENGTH) / BLOCKLENGTH;
				//BeginBatchDraw();
				for (int iingame = 0; iingame < 4; iingame++) {
					if (blackqueen[iingame].x == xingame && blackqueen[iingame].y == yingame) {
						/*
							REMENBER:there will output the chess manual
						*/
						setlinecolor(RED);
						isChosen(xingame,yingame);
						MoveQueen(0, iingame);
						DrawQueenArrow();
						break;
					}
					else if (whitequeen[iingame].x == xingame && whitequeen[iingame].y == yingame) {
						/*
							REMENBER:there will output the chess manual
						*/
						setlinecolor(RED);
						isChosen(xingame,yingame);
						MoveQueen(1, iingame);
						DrawQueenArrow();
						break;
					}
				}
				//FlushBatchDraw();
				//EndBatchDraw();
			}
		}
		//Sleep(10);
		//FlushBatchDraw();
	}
	//EndBatchDraw();
	switch (flagingame) {
	case 3:InTheMenu(); break;
	case 5:TEMPORARY(); break;
	}
}

void isChosen(int xrecieve,int yrecieve) {
	
	//BeginBatchDraw();
	int xisChosen, yisChosen;
	//setlinecolor(RED);
	const int radiusisChosen = HALFBLOCKLENGTH * 2 / 3;
	for (xisChosen = xrecieve + 1; xisChosen < BLOCKS; xisChosen++) {
		if (ArrowInBoard[xisChosen][yrecieve]) {
			break;
		}
		int flag = 0;
		for (int i = 0; i < 4; i++) {
			if (blackqueen[i].x == xisChosen && blackqueen[i].y == yrecieve || whitequeen[i].x == xisChosen && whitequeen[i].y == yrecieve) {
				flag = 1;
				break;
			}
		}
		if (flag) {
			break;
		}
		ArrowInBoard[xisChosen][yrecieve] = 2;//2->waiting
		circle(EDGELENGTH + xisChosen * BLOCKLENGTH + HALFBLOCKLENGTH, EDGELENGTH + yrecieve * BLOCKLENGTH + HALFBLOCKLENGTH, radiusisChosen);
	}
	for (xisChosen = xrecieve - 1; xisChosen >=0; xisChosen--) {
		if (ArrowInBoard[xisChosen][yrecieve]) {
			break;
		}
		int flag = 0;
		for (int i = 0; i < 4; i++) {
			if (blackqueen[i].x == xisChosen && blackqueen[i].y == yrecieve || whitequeen[i].x == xisChosen && whitequeen[i].y == yrecieve) {
				flag = 1;
				break;
			}
		}
		if (flag) {
			break;
		}
		ArrowInBoard[xisChosen][yrecieve] = 2;
		circle(EDGELENGTH + xisChosen * BLOCKLENGTH + HALFBLOCKLENGTH, EDGELENGTH + yrecieve * BLOCKLENGTH + HALFBLOCKLENGTH, radiusisChosen);
	}
	for (yisChosen = yrecieve + 1; yisChosen < BLOCKS; yisChosen++) {
		if (ArrowInBoard[xrecieve][yisChosen]) {
			break;
		}
		int flag = 0;
		for (int i = 0; i < 4; i++) {
			if (blackqueen[i].x == xrecieve && blackqueen[i].y == yisChosen || whitequeen[i].x == xrecieve && whitequeen[i].y == yisChosen) {
				flag = 1;
				break;
			}
		}
		if (flag) {
			break;
		}
		ArrowInBoard[xrecieve][yisChosen] = 2;
		circle(EDGELENGTH + xrecieve * BLOCKLENGTH + HALFBLOCKLENGTH, EDGELENGTH + yisChosen * BLOCKLENGTH + HALFBLOCKLENGTH, radiusisChosen);
	}
	for (yisChosen = yrecieve - 1; yisChosen>=0; yisChosen--) {
		if (ArrowInBoard[xrecieve][yisChosen]) {
			break;
		}
		int flag = 0;
		for (int i = 0; i < 4; i++) {
			if (blackqueen[i].x == xrecieve && blackqueen[i].y == yisChosen || whitequeen[i].x == xrecieve && whitequeen[i].y == yisChosen) {
				flag = 1;
				break;
			}
		}
		if (flag) {
			break;
		}
		ArrowInBoard[xrecieve][yisChosen] = 2;
		circle(EDGELENGTH + xrecieve * BLOCKLENGTH + HALFBLOCKLENGTH, EDGELENGTH + yisChosen * BLOCKLENGTH + HALFBLOCKLENGTH, radiusisChosen);
	}
	int diagsum = xrecieve + yrecieve;
	for (xisChosen = xrecieve + 1; xisChosen < BLOCKS && (diagsum - xisChosen) >= 0; xisChosen++) {
		if (ArrowInBoard[xisChosen][diagsum - xisChosen]) {
			break;
		}
		int flag = 0;
		for (int i = 0; i < 4; i++) {
			if (blackqueen[i].x == xisChosen && blackqueen[i].y == diagsum - xisChosen || whitequeen[i].x == xisChosen && whitequeen[i].y == diagsum - xisChosen) {
				flag = 1;
				break;
			}
		}
		if (flag) {
			break;
		}
		ArrowInBoard[xisChosen][diagsum - xisChosen] = 2;
		circle(EDGELENGTH + xisChosen * BLOCKLENGTH + HALFBLOCKLENGTH, EDGELENGTH + (diagsum - xisChosen) * BLOCKLENGTH + HALFBLOCKLENGTH, radiusisChosen);
	}
	for (xisChosen = xrecieve - 1; xisChosen>=0 && (diagsum - xisChosen)<BLOCKS; xisChosen--) {
		if (ArrowInBoard[xisChosen][diagsum - xisChosen]) {
			break;
		}
		int flag = 0;
		for (int i = 0; i < 4; i++) {
			if (blackqueen[i].x == xisChosen && blackqueen[i].y == diagsum - xisChosen || whitequeen[i].x == xisChosen && whitequeen[i].y == diagsum - xisChosen) {
				flag = 1;
				break;
			}
		}
		if (flag) {
			break;
		}
		ArrowInBoard[xisChosen][diagsum - xisChosen] = 2;
		circle(EDGELENGTH + xisChosen * BLOCKLENGTH + HALFBLOCKLENGTH, EDGELENGTH + (diagsum - xisChosen) * BLOCKLENGTH + HALFBLOCKLENGTH, radiusisChosen);
	}
	int diagdif = xrecieve - yrecieve + BLOCKS-1;
	for (xisChosen = xrecieve + 1; xisChosen < BLOCKS && (xisChosen+BLOCKS-1-diagdif)<BLOCKS; xisChosen++) {
		if (ArrowInBoard[xisChosen][xisChosen + BLOCKS - 1 - diagdif]) {
			break;
		}
		int flag = 0;
		for (int i = 0; i < 4; i++) {
			if (blackqueen[i].x == xisChosen && blackqueen[i].y == xisChosen + BLOCKS - 1 - diagdif || whitequeen[i].x == xisChosen && whitequeen[i].y == xisChosen + BLOCKS - 1 - diagdif) {
				flag = 1;
				break;
			}
		}
		if (flag) {
			break;
		}
		ArrowInBoard[xisChosen][xisChosen + BLOCKS - 1 - diagdif] = 2;
		circle(EDGELENGTH + xisChosen * BLOCKLENGTH + HALFBLOCKLENGTH, EDGELENGTH + (xisChosen + BLOCKS - 1 - diagdif) * BLOCKLENGTH + HALFBLOCKLENGTH, radiusisChosen);
	}
	for (xisChosen = xrecieve -1; xisChosen >=0 && (xisChosen + BLOCKS - 1 - diagdif) >=0; xisChosen--) {
		if (ArrowInBoard[xisChosen][xisChosen + BLOCKS - 1 - diagdif]) {
			break;
		}
		int flag = 0;
		for (int i = 0; i < 4; i++) {
			if (blackqueen[i].x == xisChosen && blackqueen[i].y == xisChosen + BLOCKS - 1 - diagdif || whitequeen[i].x == xisChosen && whitequeen[i].y == xisChosen + BLOCKS - 1 - diagdif) {
				flag = 1;
				break;
			}
		}
		if (flag) {
			break;
		}
		ArrowInBoard[xisChosen][xisChosen + BLOCKS - 1 - diagdif] = 2;
		circle(EDGELENGTH + xisChosen * BLOCKLENGTH + HALFBLOCKLENGTH, EDGELENGTH + (xisChosen + BLOCKS - 1 - diagdif) * BLOCKLENGTH + HALFBLOCKLENGTH, radiusisChosen);
	}
	//FlushBatchDraw();
	//EndBatchDraw();
}

void MoveQueen(bool queencolor,int queennum) {
	ExMessage msgmovequeen;
	flushmessage();
	//BeginBatchDraw();
	while (1) {
		msgmovequeen = getmessage(EX_MOUSE);
		if (msgmovequeen.lbutton) {
			int xmovequeen = (msgmovequeen.x - EDGELENGTH) / BLOCKLENGTH;
			int ymovequeen = (msgmovequeen.y - EDGELENGTH) / BLOCKLENGTH;
			if (ArrowInBoard[xmovequeen][ymovequeen] == 2) {
				if (queencolor == 0) {
					blackqueen[queennum].x = xmovequeen;
					blackqueen[queennum].y = ymovequeen;
				}
				else {
					whitequeen[queennum].x = xmovequeen;
					whitequeen[queennum].y = ymovequeen;
				}
				for (int i = 0; i < BLOCKS; i++) {
					for (int j = 0; j < BLOCKS; j++) {
						if (ArrowInBoard[i][j] == 2) {
							ArrowInBoard[i][j] = 0;
						}
					}
				}
				SetArrow(xmovequeen, ymovequeen);
				break;
			}
		}
		//FlushBatchDraw();
		//Sleep(10);
	}
	//EndBatchDraw();
}

void SetArrow(int xrecieve, int yrecieve) {
	DrawTheBoard();
	DrawQueenArrow();
	setlinecolor(BLUE);
	isChosen(xrecieve, yrecieve);
	ExMessage msgsetarrow;
	//BeginBatchDraw();
	while (1) {
		msgsetarrow = getmessage(EX_MOUSE);
		if (msgsetarrow.lbutton) {
			int xsetarrow = (msgsetarrow.x - EDGELENGTH) / BLOCKLENGTH;
			int ysetarrow = (msgsetarrow.y - EDGELENGTH) / BLOCKLENGTH;
			if (ArrowInBoard[xsetarrow][ysetarrow] == 2) {
				ArrowInBoard[xsetarrow][ysetarrow] = 1;
			}
			for (int i = 0; i < BLOCKS; i++) {
				for (int j = 0; j < BLOCKS; j++) {
					if (ArrowInBoard[i][j] == 2) {
						ArrowInBoard[i][j] = 0;
					}
				}
			}
			break;
		}
		//FlushBatchDraw();
		//Sleep(10);
	}
	//EndBatchDraw();

}

ExMessage MouseLeftButtonClick() {
	ExMessage msgsth;
	int flag=1;
	while (flag) {
		msgsth = getmessage(EX_MOUSE);
		if (msgsth.message == WM_LBUTTONDOWN) {
			while (flag) {
				msgsth = getmessage(EX_MOUSE);
				if (msgsth.message == WM_LBUTTONUP) {
					flag = 0;
				}
			}
		}
	}
	return msgsth;
}

void TEMPORARY() {
	setbkcolor(CYAN);
	settextcolor(BLACK);
	cleardevice();
	outtextxy(WIDTH / 2, HEIGHT / 2, _T("THE PART IS CONSTRUCTING,CLICK TO GO BACK"));
	ExMessage TEMPORARYwaiting;
	while (1) {

		TEMPORARYwaiting = getmessage(EX_MOUSE);
		if (TEMPORARYwaiting.lbutton) {
			break;
		}
		Sleep(10);
	}
	InTheMenu();
}