#include<iostream>
#include <cstdlib>
#include<string>
using namespace std;
enum enlevel {Easy=1,Mid=2,Hard=3,Mix=4};
enum enoptype {Add=1,Sub=2,Mul=3,Div=4,mix=5};
struct stQuest
{
	short Number1 = 0;
	short Number2 = 0;
	enlevel level;
	enoptype optype;
	short Useranswer;
	short RightAnswer;
	bool isRight = false;
};
struct stQuiz
{
	stQuest QuestList[100];
	short QuestionNumber;
	enlevel level;
	enoptype optype;
	short RightAnswers = 0;
	short WrongAnswers = 0;
	bool isPass = false;
};
void restart()
{
	system("cls");
	system("color 0F");
}
short QuestionNumber()
{
	short Number;
	do
	{
		cout << "How many Questions do you want to answer : ";
		cin >> Number;
	} while (Number<1||Number>10);
	return Number;
}
enlevel ReadLevel()
{
	short Level;
	do
	{
		cout << "Which level : [1]:Easy [2]:Mid [3]:Hard [4]:Mix : ";
		cin >> Level;
	} while (Level<1||Level>4);
	return (enlevel)Level;
}
enoptype ReadOpType()
{
	short Op;
	do
	{
		cout << "Which Operation : [1]:Add [2]:Sub [3]:Mul [4]:Div [5]:Mix : ";
		cin >> Op;
	} while (Op<1||Op>5);
	return (enoptype)Op;
}
short RandNum(short from ,short to)
{
	return (from + rand() % (to - from + 1));
}
short calulteAnswer(short num1, short num2, enoptype optype)
{
	switch (optype)
	{
	case enoptype::Add:
		return num1 + num2;
	case enoptype::Sub:
		return num1 - num2;
	case enoptype::Mul:
		return num1 * num2;
	case enoptype::Div:
		return num1 / num2;
	defult:
		return num1 + num2;
	}
}
stQuest GenrateQuest(enlevel level, enoptype optype)
{
	stQuest Quest;
	if (level == enlevel::Mix)
	{
		level = (enlevel)RandNum(1, 3);
	}
	if (optype == enoptype::mix)
	{
		optype = (enoptype)RandNum(1, 4);
	}
	switch (level)
	{
	case enlevel::Easy:
	{
		Quest.Number1 = RandNum(1, 10);
		Quest.Number2 = RandNum(1, 10);
		Quest.optype = optype;
		Quest.RightAnswer = calulteAnswer(Quest.Number1, Quest.Number2, optype);
		return Quest;

	case enlevel::Mid:
	{
		Quest.Number1 = RandNum(1, 50);
		Quest.Number2 = RandNum(1, 50);
		Quest.optype = optype;
		Quest.RightAnswer = calulteAnswer(Quest.Number1, Quest.Number2, optype);
		return Quest;
	}
	case enlevel::Hard:
	{
		Quest.Number1 = RandNum(50, 100);
		Quest.Number2 = RandNum(50, 100);
		Quest.optype = optype;
		Quest.RightAnswer = calulteAnswer(Quest.Number1, Quest.Number2, optype);
		return Quest;
	}
	}
	return Quest;
	}
}
void GenrateQuetions(stQuiz &Quiz)
{
	for (short QuestNum = 0; QuestNum < Quiz.QuestionNumber; QuestNum++)
	{
		Quiz.QuestList[QuestNum] = GenrateQuest(Quiz.level, Quiz.optype);
	}
}
string operationtext(enoptype optype)
{
	string arr[5] = { "+","-","*","/","Mix" };
	return arr[optype - 1];
}
void PrintQuest(stQuiz Quiz, short QuestNum)
{
	cout << "Question [" << QuestNum << "/" << Quiz.QuestionNumber << "] :\n";
	cout << Quiz.QuestList[QuestNum].Number1 << endl;
	cout << Quiz.QuestList[QuestNum].Number2<<"  "<< operationtext(Quiz.QuestList[QuestNum].optype) << endl;
	cout << "---------\n";
}
short ReadAnswer()
{
	short Answer;
	cin >> Answer;
	return Answer;
}
void colorTheScreen(bool pass)
{
	if (pass)
	{
		system("color 2F");
	}
	else
		system("color 4F");
}
void correctAnswer(stQuiz &Quiz,short QuestNum)
{
	if (Quiz.QuestList[QuestNum].RightAnswer == Quiz.QuestList[QuestNum].Useranswer)
	{
		cout << "Right Answer :-)\n\n";
		Quiz.QuestList[QuestNum].isRight = true;
		Quiz.RightAnswers++;
	}
	else
	{
		cout << "Wrong Answer :-(\n";
		cout << "The Right answer is : " << Quiz.QuestList[QuestNum].RightAnswer<<endl<<endl;
		Quiz.WrongAnswers++;
	}
	 colorTheScreen(Quiz.QuestList[QuestNum].isRight);
}
void AskAndCorrect(stQuiz &Quiz)
{
	for (short QuestNum = 0; QuestNum < Quiz.QuestionNumber; QuestNum++)
	{
		PrintQuest(Quiz, QuestNum);
		Quiz.QuestList[QuestNum].Useranswer = ReadAnswer();
		correctAnswer(Quiz, QuestNum);
	}
	Quiz.isPass = (Quiz.RightAnswers > Quiz.WrongAnswers);
}
string Result(bool isPass)
{
	if (isPass)
	{
		return"pass";
	}
	else
	{
		return "fail";
	}
}
string levelText(enlevel level)
{
	string arr[4] = { "Easy","Mid","Hard","Mix" };
	return arr[level - 1];
}
void ShowFinalResult(stQuiz Quiz)
{
	cout << "_____________________________________________\n";
	cout << "            The Result is " << Result(Quiz.isPass)<<endl;
	cout << "_____________________________________________\n";

	cout << "Questions Number    : " << Quiz.QuestionNumber << endl;
	cout << "Questions Level     : " << levelText(Quiz.level)<<endl;
	cout << "Question opreation  : " << operationtext(Quiz.optype)<<endl;
	cout << "Right Answers       : " << Quiz.RightAnswers << endl;
	cout << "Wrong Answers       : " << Quiz.WrongAnswers << endl;
	colorTheScreen(Quiz.isPass);
}
void playGame()
{
	stQuiz Quiz;
	Quiz.QuestionNumber=QuestionNumber();
	Quiz.level=ReadLevel();
	Quiz.optype=ReadOpType();

	GenrateQuetions(Quiz);
	AskAndCorrect(Quiz);
	ShowFinalResult(Quiz);

}
void StartGame()
{
	char PlayAgain;
	do
	{
		restart();
		playGame();
		cout << "Do you want to play again ? Y/N : ";
		cin >> PlayAgain;

	} while (PlayAgain=='y'||PlayAgain=='Y');
}
int main()
{
	srand((unsigned)time(NULL));
	StartGame();
}