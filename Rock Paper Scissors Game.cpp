#include <iostream>   
#include <cstdlib>    
#include <ctime>      
using namespace std;  
enum enWinner { Player1 = 1, Computer = 2, Draw = 3 };
enum enGameChoice { Stone = 1, Paper = 2, Scissors = 3 };
struct stRoundInfo {

	short RoundNumber = 0;
	enGameChoice Player1Choice;
	enGameChoice ComputerChoice;
	enWinner Winner;
	string WinnerName = "";

};

struct stGameResult {

	short GameRound = 0;
	short Player1WinTimes = 0;
	short ComputerWinTimes = 0;
	short DrawTimes = 0;
	enWinner GameWinner;
	string WinnerName = "";

};

int ReadNumber() {

	int Number = 0;

	do {
		cout << "How Many Rounds 1 TO 10 ?";
		cin >> Number;

	} while (Number <= 0 || Number > 10);

	return Number;
}

int RandomNumber(int From, int To) {

	int RandNum = rand() % (To - From + 1) + From;

	return RandNum;
}

enGameChoice GetComputerChoice() {
	return (enGameChoice)RandomNumber(1, 3);
}

void SetWinnerScreenColor(enWinner Winner) {

	switch (Winner) {

	case enWinner::Player1:
		system("color 2F");
		break;
	case enWinner::Computer:
		system("color 4F");
		cout << "\a";
		break;

	default:
		system("color 6F");
		break;
	}

}

enGameChoice ReadPlayer1Choice() {

	short PlayerChoice = 1;

	do {
		cout << "Your Choice: [1]:Stone, [2]:Paper, [3]:Scissors ? ";
		cin >> PlayerChoice;
	} while (PlayerChoice < 1 || PlayerChoice > 3);

	return  (enGameChoice)PlayerChoice;

}

enWinner WhoWonTheRound(stRoundInfo RoundInfo) {

	if (RoundInfo.ComputerChoice == RoundInfo.Player1Choice) {

		return enWinner::Draw;
	}

	switch (RoundInfo.Player1Choice) {

	case enGameChoice::Stone:
		if (RoundInfo.ComputerChoice == enGameChoice::Paper) {

			return enWinner::Computer;

		}

		break;

	case enGameChoice::Paper:
		if (RoundInfo.ComputerChoice == enGameChoice::Scissors) {

			return enWinner::Computer;

		}
		break;


	case enGameChoice::Scissors:
		if (RoundInfo.ComputerChoice == enGameChoice::Stone) {

			return enWinner::Computer;

		}
		break;
	}

	return enWinner::Player1;
}

string ChoiceName(enGameChoice Choice) {

	string ArrayChoice[3] = { "Stone" , "Paper" , "Scissors" };

	return  ArrayChoice[Choice - 1];

}

string Tabs(int Number) {

	string t = "";

	for (int i = 1; i <= Number; i++) {

		t = t + "\t";

	}

	return t;
}
void  ShowGameOverScreen() {

	cout << Tabs(3) << "--------------------------------------------" << Tabs(3) << endl;
	cout << Tabs(3) << "\t  +++ G a m e   O v e r  +++" << Tabs(3) << endl;
	cout << Tabs(3) << "--------------------------------------------" << Tabs(3) << endl;

}
void ShowFinalGameResult(stGameResult Game) {


	cout << Tabs(3) << "\n--------------------- [ Game Results ]-----------------" << Tabs(3) << endl;

	cout << Tabs(3) << "Game Rounds         : " << Game.GameRound << endl;
	cout << Tabs(3) << "Player1 Won Times   : " << Game.Player1WinTimes << endl;
	cout << Tabs(3) << "Computer Won Times  : " << Game.ComputerWinTimes << endl;
	cout << Tabs(3) << "Draw Times          : " << Game.DrawTimes << endl;
	cout << Tabs(3) << "Final Winner        : " << Game.WinnerName << endl;

}
void PrintResult(stRoundInfo RoundInfo) {

	cout << "\n_____________Round [ " << RoundInfo.RoundNumber << " ]______________" << endl;
	cout << "Player1 Choice  : " << ChoiceName(RoundInfo.Player1Choice) << endl;
	cout << "Computer Choice : " << ChoiceName(RoundInfo.ComputerChoice) << endl;
	cout << "Round Winner    : [" << RoundInfo.WinnerName << "]\n";
	cout << "_______________________________________\n" << endl;

}
string WinnerName(enWinner Winner) {

	string ArrayWinner[3] = { "Player1" , "Computer" , "Draw" };

	return  ArrayWinner[Winner - 1];
}

enWinner WhoWonTheGame(short PlayerWinTimes, short ComputerWinTimes) {

	if (PlayerWinTimes > ComputerWinTimes) {

		return enWinner::Player1;
	}
	else if (PlayerWinTimes < ComputerWinTimes) {

		return enWinner::Computer;
	}
	else {

		return enWinner::Draw;

	}

}

stGameResult FillGameResults(short GameRounds, short Player1WinTimes, short ComputerWinTimes, short DrawTimes) {

	stGameResult GameResult;
	GameResult.GameRound = GameRounds;
	GameResult.Player1WinTimes = Player1WinTimes;
	GameResult.ComputerWinTimes = ComputerWinTimes;
	GameResult.DrawTimes = DrawTimes;
	GameResult.GameWinner = WhoWonTheGame(Player1WinTimes, ComputerWinTimes);
	GameResult.WinnerName = WinnerName(GameResult.GameWinner);
	return GameResult;
}
stGameResult PlayGame(short HowManyRounds) {

	stRoundInfo RoundInfo;

	short PlayerWinTime = 0, ComputerWinTime = 0, DrawTime = 0;

	for (int GameRound = 1; GameRound <= HowManyRounds; GameRound++) {
		cout << "\nRounds [ " << GameRound << " ] begins: \n";

		RoundInfo.RoundNumber = GameRound;
		RoundInfo.Player1Choice = ReadPlayer1Choice();
		RoundInfo.ComputerChoice = GetComputerChoice();
		RoundInfo.Winner = WhoWonTheRound(RoundInfo);
		RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);

		if (RoundInfo.Winner == enWinner::Player1) {

			PlayerWinTime++;
		}
		else if (RoundInfo.Winner == enWinner::Computer) {

			ComputerWinTime++;

		}
		else {

			DrawTime++;

		}
		PrintResult(RoundInfo);
		SetWinnerScreenColor(RoundInfo.Winner);
	}

	return FillGameResults(HowManyRounds, PlayerWinTime, ComputerWinTime, DrawTime);
}

void ResetScreen() {

	system("cls");
	system("color 0F");
}

void StartGame() {

	char PlayAgain = 'Y';
	do {
		ResetScreen();
		stGameResult GameResult = PlayGame(ReadNumber());
		ShowGameOverScreen();
		ShowFinalGameResult(GameResult);
		cout << endl << Tabs(3) << "Do You Want to play again? Y/N? ";
		cin >> PlayAgain;
	} while (PlayAgain == 'Y' || PlayAgain == 'y');
}
int main() {

	srand(unsigned(time(NULL)));

	StartGame();

	return 0;
}