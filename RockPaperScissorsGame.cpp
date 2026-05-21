#include <iostream>
#include <cmath>
#include <cstdlib>
using namespace std;

enum enGameChoice { Rock = 1, Paper, Scissors };

enum enWinner { Player = 1, Computer, Draw };

struct stRoundInfo {
	short RoundNumber = 0;
	enGameChoice PlayerChoice;
	enGameChoice ComputerChoice;
	enWinner Winner;
	string WinnerName;
};

struct stGameResults {
	short GameRounds = 0;
	short PlayerWins = 0;
	short ComputerWins = 0;
	short DrawTimes = 0;
	enWinner GameWinner;
	string WinnerName = "";
};

int RandomNum(int From, int To) {
	int RandNum = rand() % (To - From + 1) + From;
	return RandNum;
}

short ReadHowManyRounds() {
	short Rounds;
	cout << "How Many Rounds From 1 To 10 ?\n"; cin >> Rounds;
	return Rounds;
}

enWinner WhoWinTheRound(stRoundInfo RoundInfo) {

	if (RoundInfo.ComputerChoice == RoundInfo.PlayerChoice)
		return enWinner::Draw;
	else
	{
		if ((RoundInfo.ComputerChoice == enGameChoice::Rock && RoundInfo.PlayerChoice == enGameChoice::Paper) ||
			(RoundInfo.ComputerChoice == enGameChoice::Paper && RoundInfo.PlayerChoice == enGameChoice::Scissors) ||
			(RoundInfo.ComputerChoice == enGameChoice::Scissors && RoundInfo.PlayerChoice == enGameChoice::Rock))
			return enWinner::Player;
		else
			return enWinner::Computer;
	}
}

enWinner WhoWinTheGame(stGameResults GameResults) {
	if (GameResults.PlayerWins > GameResults.ComputerWins)
		return enWinner::Player;
	else if (GameResults.PlayerWins < GameResults.ComputerWins)
		return enWinner::Computer;
	else
		return enWinner::Draw;
}

string WinnerName(enWinner Winner) {
	string ArrWinnerGame[3] = { "Player", "Computer", "No Winner" };
	return ArrWinnerGame[Winner - 1];
}

string ChoiceName(enGameChoice Choice) {
	string ArrWinnerGame[3] = { "Rock", "Paper", "Scissors" };
	return ArrWinnerGame[Choice - 1];
}

string Tabs(short NumOfTabs) {
	string Tabs = "";
	for (int i = 0; i < NumOfTabs; i++)
		Tabs += "\t";
	return Tabs;
}

enGameChoice ReadPlayerChoice() {
	short PlayerChoice;

	do {
		cout << "\nYour Choice: [1]:Rock, [2]:Paper, [3]:Scissors? "; cin >> PlayerChoice;

	} while (PlayerChoice < 1 || PlayerChoice > 3);

	return (enGameChoice)PlayerChoice;
}

enGameChoice GetComputerChoice() {
	return(enGameChoice)RandomNum(1, 3);
}

void SetWinnerScreenColor(enWinner Winner) {
	switch (Winner) {
	case enWinner::Player:
		//Green Screen
		system("color 27");
		break;
	case enWinner::Computer:
		//Red Screen
		system("color 47");
		cout << '\a';
		break;
	default:
		// Yellow Screen
		system("color 67");
		break;
	}
}

void PrintRoundResults(stRoundInfo RoundInfo)
{
	cout << "\n____________Round [" << RoundInfo.RoundNumber << "]____________\n\n";
	cout << "Player1 Choice : " << ChoiceName(RoundInfo.PlayerChoice) << endl;
	cout << "Computer Choice: " << ChoiceName(RoundInfo.ComputerChoice) << endl;
	cout << "Round Winner   : [" << RoundInfo.WinnerName << "]\n";
	cout << "_________________________________________\n" << endl;
	SetWinnerScreenColor(RoundInfo.Winner);
}

void PrintGameOverHeader() {

	cout << "\n" << Tabs(2) << "------------------------------------------------------------------------------\n";
	cout << "\n" << Tabs(5) << "   +++ G a m e  O v e r +++\n";
	cout << "\n" << Tabs(2) << "------------------------------------------------------------------------------\n";

}

void PrintGameResults(stGameResults GameResults)
{
	PrintGameOverHeader();
	cout << "\n" << Tabs(2) << "--------------------------------[Game Results]--------------------------------\n";
	cout << "\n" << Tabs(2) << "Game Rounds        : " << GameResults.GameRounds;
	cout << "\n" << Tabs(2) << "Player Win Times   : " << GameResults.PlayerWins;
	cout << "\n" << Tabs(2) << "Computer Win Times : " << GameResults.ComputerWins;
	cout << "\n" << Tabs(2) << "Draw Times         : " << GameResults.DrawTimes;
	cout << "\n" << Tabs(2) << "Final Winner       : " << GameResults.WinnerName;
	cout << "\n" << Tabs(2) << "------------------------------------------------------------------------------\n";
	SetWinnerScreenColor(GameResults.GameWinner);
}

stGameResults FillGameResults(short GameRounds, short PlayerWinTimes, short ComputerWinTimes, short DrawTimes) {
	stGameResults GameResults;
	GameResults.GameRounds = GameRounds;
	GameResults.PlayerWins = PlayerWinTimes;
	GameResults.ComputerWins = ComputerWinTimes;
	GameResults.DrawTimes = DrawTimes;
	GameResults.GameWinner = WhoWinTheGame(GameResults);
	GameResults.WinnerName = WinnerName(GameResults.GameWinner);
	return GameResults;
}

stGameResults PlayGame(short HowManyRounds) {

	stRoundInfo RoundInfo;
	short PlayerWinTimes = 0, ComputerWinTimes = 0, DrawTimes = 0;

	for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++)
	{
		// Read & Store Round Info
		cout << "\nRound [" << GameRound << "] Begins:\n";
		RoundInfo.RoundNumber = GameRound;
		RoundInfo.PlayerChoice = ReadPlayerChoice();
		RoundInfo.ComputerChoice = GetComputerChoice();
		RoundInfo.Winner = WhoWinTheRound(RoundInfo);
		RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);

		//Increase Wins / Draws Counters
		if (RoundInfo.Winner == enWinner::Player)
			PlayerWinTimes++;
		else if (RoundInfo.Winner == enWinner::Computer)
			ComputerWinTimes++;
		else
			DrawTimes++;

		// Print Round Results
		PrintRoundResults(RoundInfo);

	}
	return FillGameResults(HowManyRounds, PlayerWinTimes, ComputerWinTimes, DrawTimes);
}

void ResetScreen() {
	system("cls");
	system("color 07");
}

void StartGame() {

	char PlayAgain;

	do {
		ResetScreen();
		stGameResults GameResults = PlayGame(ReadHowManyRounds());
		PrintGameResults(GameResults);
		cout << "\n" << Tabs(2) << "Do You Want To Play Again? (Y/N): ";
		cin >> PlayAgain;

	} while (PlayAgain == 'Y' || PlayAgain == 'y');
}

int main()
{
	srand((unsigned)time(NULL));

	StartGame();

	return 0;
}
