#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

enum  enlevels{Esey=1,medeum=2,Hard=3,mix=4};
enum enoperator{add=1,sub=2,mult=3,devid=4,Mix=5};
enum enWinner{Pass=1,Fail=2};

struct stRoundInfo{

    int RoundNumber;
    int number1;
    int number2;
    enoperator Operator;
    enlevels Level;
    int ansure;

};

struct stResult{

    int RoundNumber;
    enoperator Operator;
    enlevels Level;
    int WinnerNumber;
    int LoseNumber;
    enWinner Winner;
    string WinnerName;

};

int ReadNumber(){

    int number;
    cout <<"Please Enter a number How many round do you want :"<<endl;
    cin>>number;
    return number;

}

int ReadAnser(){

    int anser=0;
    cin>>anser;
    return anser;

}

void RestScrean(){

    system("cls");
    system("color 0f");

}

int RandomNumber(int from,int to){

    int Random=rand()%(to-from+1)+from;
    return Random;

}

enlevels ReadLevels(){

    int Level=1;
    do{
        cout<<"Please Enter [1]:Esey,[2]:Medum,[3]:Hard,[4]:Mix. \n";
        cin>>Level;
    }while(Level<1||Level>4);

    return (enlevels)Level;

}

enoperator ReadOperator(){

    int Operator=1;
    do{
        cout<<"Please Enter [1]:Add,[2]:Sub,[3]:Mult,[4]:Devid,[5]:Mix.\n";
        cin>>Operator;
    }while(Operator<1||Operator>5);

    return (enoperator)Operator;

}

string GetChoiseLevel(enlevels level){

    string Level[4]={"Esey","Mediom","Hard","Mix"};
    return Level[level-1];

}

string GetChoiseOperator(enoperator O_perator){

    string Operator[5]={"+","-","*","/","Mix"};
    return Operator[O_perator-1];

}

string GetWinner(enWinner Winner){

    string arrWinner[2]={"Pass","Fail"};
    return arrWinner[Winner-1];

}

void SetScreenWinner(enWinner Winner){

    switch (Winner){

    case enWinner::Pass:
    system("color 2f");
    break;
    case enWinner::Fail:
    cout<<"\a";
    system("color 4f");
    break;

    }

}

int Choise_Level(stRoundInfo Roundinfo){

    switch (Roundinfo.Level)
    {

    case enlevels::Esey:
    return RandomNumber(1,10);
    break;
    case enlevels::medeum:
    return RandomNumber(10,50);
    break;
    case enlevels::Hard:
    return RandomNumber(50,100);
    break;
    case enlevels::mix:
    return RandomNumber(1,100);
    break;

    }

}

int CheckOfAnser(stRoundInfo Roundinfo){

    switch(Roundinfo.Operator){

        case enoperator::add:
        return Roundinfo.number1+Roundinfo.number2;
        break;
        case enoperator::sub:
        return Roundinfo.number1-Roundinfo.number2;
        break;
        case enoperator::mult:
        return Roundinfo.number1*Roundinfo.number2;
        break;
        case enoperator::devid:
        return Roundinfo.number1/Roundinfo.number2;
        break;

    }

}

enWinner HowWonTheRound(int CountWin,int CountLoss){

    if (CountWin>CountLoss){
        return enWinner::Pass;
    }

    if (CountLoss>=CountWin){
        return enWinner::Fail;
    }

}

void ScreenRound(stRoundInfo Roundinfo,int howmanyround){

    cout <<"["<<Roundinfo.RoundNumber+1<<"/"<<howmanyround<<"]"<<endl;
    cout <<Roundinfo.number1<<endl;
    cout<<GetChoiseOperator(Roundinfo.Operator)<<endl;
    cout <<Roundinfo.number2<<endl;
    cout<<"----------------\n";

}

stResult FillGameResult(int HowManyRound,int CountWin,int CountFail,stRoundInfo Roundinfo,enoperator MainOperator,enlevels Mainlevel){

    stResult GameResult;
    GameResult.RoundNumber=HowManyRound;
    GameResult.Level=Mainlevel;
    GameResult.Operator=MainOperator;
    GameResult.WinnerNumber=CountWin;
    GameResult.LoseNumber=CountFail;
    GameResult.Winner=HowWonTheRound(CountWin,CountFail);
    GameResult.WinnerName=GetWinner(GameResult.Winner);

    return GameResult;

}

void ScreenGameResult(stResult GameResult){

    cout<<"-----------------------------\n";
    cout<<"Final Resuts is "<<GameResult.WinnerName<<endl;
    cout<<"-----------------------------\n";
    cout<<"Nmber of Question : "<<GameResult.RoundNumber<<endl;
    cout<<"Question Level    : "<<GetChoiseLevel(GameResult.Level)<<endl;
    cout<<"OpType            : "<<GetChoiseOperator(GameResult.Operator)<<endl;
    cout<<"Number of Right Answers : "<<GameResult.WinnerNumber<<endl;
    cout<<"Numebr of Wrong Answers : "<<GameResult.LoseNumber<<endl;
    cout<<"-----------------------------\n";

    SetScreenWinner(GameResult.Winner);

}

stResult PlayGame(int HowManyRound){

    stRoundInfo Roundinfo;
    int CountWin=0,CountLoss=0;
    enlevels Mainlevel=ReadLevels();
    enoperator MainOperator=ReadOperator();

    for (int i=0;i<HowManyRound;i++){

        Roundinfo.RoundNumber=i;
        if(MainOperator==5){
            Roundinfo.Operator=(enoperator)RandomNumber(1,4);
        }

        else {
            Roundinfo.Operator=MainOperator;
        }

        if(Mainlevel==4){
            Roundinfo.Level=(enlevels)RandomNumber(1,3);
        }

        else {
            Roundinfo.Level=Mainlevel;
        }

        Roundinfo.number1=Choise_Level(Roundinfo);
        Roundinfo.number2=Choise_Level(Roundinfo);
        ScreenRound(Roundinfo,HowManyRound);
        Roundinfo.ansure=ReadAnser();
        if(Roundinfo.ansure==CheckOfAnser(Roundinfo)){
            system("color 2f");
            CountWin++;
        }
        else {
            system("color 4f");
            CountLoss++;
            cout<<"Right Anser is: ";
            cout<<CheckOfAnser(Roundinfo)<<endl;
        }

    }

    return FillGameResult(HowManyRound,CountWin,CountLoss,Roundinfo,MainOperator,Mainlevel);
}

void StartGame(){

    char EnterKey='Y';
    do{

        RestScrean();
        stResult GameResult=PlayGame(ReadNumber());
        ScreenGameResult(GameResult);
        cout<<"Do you want play agin [Y/N] : ";
        cin>>EnterKey;

    }while(EnterKey=='y'||EnterKey=='Y');
}

int main(){

    srand((unsigned)time(NULL));
    StartGame();

}