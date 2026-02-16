/*
Author : Philopatair Mallik
Date   : 2/13/2026 
purpose: Project2_Yahtzee_V0.cpp
         *adding stuff that i removed from project 1  
*/

//system libraries
#include <iostream>   //Input/Output library
#include <cstdlib>    //Random Number Library 
#include <ctime>      //Time Library
#include <iomanip>    //Format Library
#include <fstream>    //File Library
using namespace std;

//User libraries

//Global Constants - Physics/Chemistry/Conversons/Array Dimensions

//Function Prototype
void readHighscore(string);
void printscore(int,int[][20]);
void rolldice(int[],const int);
void printWinner(int[][20],string []);
void sort2PArrays(int [],string [],int);
void printhighscore(string,int[][20],string []);
void printScoresheet(string [],int [][20],int);
bool checkCat(int,int,int [][20],int []);
//Execution begins here
int main(int argv, char **argc){
    //Set the Random Number seed
    srand(static_cast<unsigned int>(time(0)));
    
    //Declare Variables
    const int nOfRounds=13,noOfRerolls=3;   //Rules variables maybe able to change for easier mode implementation
    int choice;
    int nOfPlyrs;        //Vaible to store number of player playing this game
    int wnrScr;
    int roll[4];         //Varible to store the rolls of the dice
    int rerollcount;     //Varible to store how many dice player want to reroll every reroll in each round
    int count;           //Varible count can be reused 
    int catNum;          //Varible to store category number for input
    int strSize;
    int sumOfRolls;      //Adding all rolls together. Make it easier for other calculation.
    int plyrsCat[4][20]; //Varibles to store the score in each category for each player
    int dice;            //Number doesn't reflect the order of dice just to know which dice to 
    string plyrNms[4];   //Variable to store player names
    string wnrNme,rules;
    string hsPlyr[5];
    int hsScr[5];
    bool inputVal;                             //Input validation
    ifstream inputFile,inputFile2;
    ofstream outputFile2,outputFile;

    //Initialize Variables
    for(int i=0;i<4;i++){
        for(int j=0;j<13;j++){     //preinitialize to -1 to know which category was used
                plyrsCat[i][j]=-1;
        }
        for(int j=13;j<20;j++){    //Preinitialize to zero so score can be add to some of them
                plyrsCat[i][j]=0;   
        }
    }
    inputVal=true;

    //starting the game
    cout <<left; 
    cout <<"Hello, Welcome to Yahtzee."<<endl;
    do{                                                                     //do/wwhile loop to keep repeating menu untill player started the game
        cout <<"Press 1 for rules."<<endl;
        cout <<"Press 2 for highscore."<<endl;
        cout <<"Press any other number for starting new game"<<endl;
        cin >>choice;
        switch(choice){
                case 1: inputFile.open("Rules.dat");                   //reading the rules from a file
                        while(getline(inputFile,rules)){
                                cout<<rules<<endl;
                        }
                        inputFile.close();     //closing the file
                        cout<<endl;
                        break;
                case 2: readHighscore("highscore.dat");                 
        }
    }while(choice==1||choice==2);
    do{                                                                              //loop to ask how many player playing and repeat if invalid number is input
        cout <<"How many players will be playing. (number between 2 and 4.)";  
        cin >>nOfPlyrs;
        if(nOfPlyrs<2||nOfPlyrs>4) cout <<"Invalid number of players"<<endl;
    }while(nOfPlyrs<2||nOfPlyrs>4);
    for(int i=0;i<nOfPlyrs;i++){
        cout <<"Input name of player no."<<i+1<<". (Max 10 characters)"<<endl;//getting the name of the players for the score sheet
        cin >>plyrNms[i];
    }

    //Mapping Process -> Inputs to Outputs
    for(int i=0; i<nOfRounds;i++){                       //starting a loop that repeat for 13 rounds
        cout <<"Round number "<<i<<"."<<endl;
        for(int j=0; j<nOfPlyrs; j++){                  //starting a loop that repeat for each player
            cout <<"It's "<<plyrNms[j+1]<<"'s turn."<<endl;

            //displaying the score first for players to keep in mind when choosing their rolls
            cout<<"Here is your score so far."<<endl;  
            printscore(j,plyrsCat);

            //rolling dice logic
            rolldice(roll,noOfRerolls);

            //choosing category for dice rolls this round;
            cout << "which category do you want to use for this roll?"<<endl;
            //Menu for scoring sheet
            printscore(j,plyrsCat);

            //Calculating bonus2 and extra yahtzee
            if(plyrsCat[j][11]==50)
                if(roll[0]==roll[1]==roll[2]==roll[3]==roll[4]){
                        plyrsCat[j][16]+=100;
                        plyrsCat[j][17]+=1;
                }

            //category choosing and validation. checking if dice rolls are legible for this category and calculating score
            do{
                inputVal=true;
                cout <<"Input the category number you want to use:"<<endl;
                cin >>catNum;
                cin.ignore();
                inputVal=(j,catNum,plyrsCat,roll);
                if(!inputVal) cout <<"Invalid input (input number between 1 to 13 and not used before)"<<endl;
            }while(!inputVal);

            //Menu for scoring sheet      //reprinting the score for the player at the end of his turn
            printscore(j,plyrsCat);
        }
    }

    //calculating total scores and bonus
    for(int i=0;i<nOfPlyrs;i++){
        plyrsCat[i][13]=plyrsCat[i][0]+plyrsCat[i][1]+plyrsCat[i][2]+plyrsCat[i][3]+plyrsCat[i][4]+plyrsCat[i][5];
        plyrsCat[i][14]=plyrsCat[i][13]>63?35:0;
        plyrsCat[i][15]=plyrsCat[i][13]+plyrsCat[0][14];
        plyrsCat[i][18]=plyrsCat[i][6]+plyrsCat[i][7]+plyrsCat[i][8]+plyrsCat[i][9]+plyrsCat[i][10]+plyrsCat[i][11]+plyrsCat[i][12]+plyrsCat[i][16];
        plyrsCat[i][19]=plyrsCat[i][15]+plyrsCat[i][18];
    }
    //printing scoresheet
    printScoresheet(plyrNms,plyrsCat,nOfPlyrs);

    //calculating the winner for this game
    printWinner(plyrsCat,plyrNms);

    //changing highscore
    printhighscore("highscore.dat",plyrsCat,plyrNms);
    return 0;
};
void readHighscore(string fileNme){
        string name;
        int score;
        ifstream inputFile;
        inputFile.open(fileNme);
        cout <<"Highscore:"<<endl<<"----------"<<endl;
        while(inputFile){
                for(int i=0;i<5;i++){
                        inputFile>>name;
                        inputFile>>score;
                        cout <<i+1<<". "<<setw(12)<<name<<setw(12)<<score<<endl;
                }
                cout<<"---------------------------"<<endl;
                inputFile.close();
        }
}
void printscore(int plyr,int plyrCat[][20]){
        cout <<left<<endl;
        cout <<setw(18)<<"1. Aces"          <<": "<<(plyrCat[plyr][0] <0?0:plyrCat[plyr][0] )<<"(count only Aces)"<<endl;
        cout <<setw(18)<<"2. Twos"          <<": "<<(plyrCat[plyr][1] <0?0:plyrCat[plyr][1] )<<"(count only Twos)"<<endl;
        cout <<setw(18)<<"3. Threes"        <<": "<<(plyrCat[plyr][2] <0?0:plyrCat[plyr][2] )<<"(count only Threes)"<<endl;
        cout <<setw(18)<<"4. Fours"         <<": "<<(plyrCat[plyr][3] <0?0:plyrCat[plyr][3] )<<"(count only Fours)"<<endl;
        cout <<setw(18)<<"5. Fives"         <<": "<<(plyrCat[plyr][4] <0?0:plyrCat[plyr][4] )<<"(count only Fives)"<<endl;
        cout <<setw(18)<<"6. Sixes"         <<": "<<(plyrCat[plyr][5] <0?0:plyrCat[plyr][5] )<<"(count only Sixes)"<<endl;
        cout <<setw(18)<<"7. 3 of a kind"   <<": "<<(plyrCat[plyr][6] <0?0:plyrCat[plyr][6] )<<"(add total of all dice)"<<endl;
        cout <<setw(18)<<"8. 4 of a kind"   <<": "<<(plyrCat[plyr][7] <0?0:plyrCat[plyr][7] )<<"(add total of all dice)"<<endl;
        cout <<setw(18)<<"9. Full House"    <<": "<<(plyrCat[plyr][8] <0?0:plyrCat[plyr][8] )<<"(3 and 2 of a kind - Score 25)"<<endl;
        cout <<setw(18)<<"10.Small Straight"<<": "<<(plyrCat[plyr][9] <0?0:plyrCat[plyr][9] )<<"(sequence of 4 - score 30)"<<endl;
        cout <<setw(18)<<"11.Large Straight"<<": "<<(plyrCat[plyr][10]<0?0:plyrCat[plyr][10])<<"(Sequence of 5 - score 40)"<<endl;
        cout <<setw(18)<<"12.Yahtzee"       <<": "<<(plyrCat[plyr][11]<0?0:plyrCat[plyr][11])<<"(5 of a kind - score50)"<<endl;
        cout <<setw(18)<<"13.Chance"        <<": "<<(plyrCat[plyr][12]<0?0:plyrCat[plyr][12])<<"(add all dice)"<<endl;
        cout <<"--------------------------------------------------------"<<endl;
}
void rolldice(int roll[], const int max){
        int i=0,reroll;
        int dice[5];
        cout <<"Press any charcter to Roll dice."; 
        cin.get();
        //cin.ignore();
        cout <<endl;
        roll[0] =(rand()%6)+1; // Generates a number between 1 and 6 for the dice roll
        roll[1] =(rand()%6)+1;
        roll[2] =(rand()%6)+1;
        roll[3] =(rand()%6)+1;
        roll[4] =(rand()%6)+1;
        cout <<"You rolled "<<roll[0]<<","<<roll[1]<<","<<roll[2]<<","<<roll[3]<<" and "<<roll[4]<<"."<<endl;
        do{     //do/while loop for rerolls. player can choose how many dice to reroll and which one
                do{
                        cout <<"How many dice do you want to reroll."<<endl;
                        cin >>reroll;
                        if (reroll==0)i=max;
                        else if(reroll>5)cout<<"wrong input. max 5 dice."<<endl;
                }while(reroll<0||reroll>5);
                cout <<"Which dice you want to reroll. (write the numbers from 1 to 6 with Space in between)"<<endl;
                for(int i=0;i<reroll;i++){
                        cin>>dice;
                        roll[dice-1]=(rand()%6)+1;
                }
                cout <<"You rolled "<<roll[0]<<","<<roll[1]<<","<<roll[2]<<","<<roll[3]<<" and "<<roll[4]<<"."<<endl;
                i++;
        }while(i<max);
}
void printWinner(int plyrCat[][20],string names[]){
        int score[4];
        for(int i=0;i<4;i++){
                score[i]=plyrCat[i][19];
        }
        sort2PArrays(score,names,4);
        cout<<"The winner is "<<names[0]<<"with score "<<score[0]<<"."<<endl;
}
void sort2PArrays(int scores[],string names[],int size){
        int tempI;
        string tempS;
        for(int i=size-1;i>0;i--){
                for(int j=0;j<i;j++){
                        if(scores[j]>scores[j+1]){
                                tempI=scores[j];
                                scores[j]=scores[j+1];
                                scores[j+1]=tempI;
                                tempS=names[j];
                                names[j]=names[j+1];
                                names[j+1]=tempS;
                        }
                }
        }
}
void printhighscore(string fileNme,int pScores[][20],string plyrs[]){
        string names[9];
        int scores[9];
        ifstream inputFile;
        ofstream outputFile;
        inputFile.open(fileNme);
        while(inputFile){
                for(int i=0;i<5;i++){
                        inputFile>>names[i];
                        inputFile>>scores[i];
                }
                inputFile.close();
        }
        for(int i=0;i<4;i++){
                names[i+5]=plyrs[i];
                scores[i+5]=pScores[i][19];
        }
        sort2PArrays(scores,names,9);
        outputFile.open(fileNme);
        for(int i=0;i<9;i++){
                 outputFile<<left<<setw(12)<<names[i]<<setw(12)<<scores[i]<<endl;
        }

}
bool checkCat(int plyrNum,int catNum,int plyrsCat[][20],int roll[]){
        if(plyrsCat[plyrNum][catNum]>=0) return false;
        int noOfVal[6];      //Varibles to count how many of each value in the dice rolls. Make it easier for other calculation
        int sumOfRolls=0;
        catNum--;
        for(int i=0; i<6; i++){   //for loop to count all aces,twos,threes,fours,fives and sixes in the dice rolls. easier for later calculation.
                noOfVal[i]=0;
                sumOfRolls+=roll[i];
                for (int j=0;j<6;j++){
                        if (roll[j]==i+1) noOfVal[i]++;
                }
            }
        if (catNum<6){  //input validation same category can't be used twice
            plyrsCat[plyrNum][catNum]=noOfVal[catNum];     //using the count of Aces that were done earlier to add all of them
        }
        switch(catNum){//switch for which category
                case  6://3 of a kind
                        for(int i=0;i<6;i++){//for 3 of a kind the count of any number in the dice roll must be more than 2 for scoring 
                                if(noOfVal[i]>2) plyrsCat[plyrNum][catNum]=sumOfRolls;
                                else plyrsCat[plyrNum][catNum]=0;
                        }
                        break;
                case  7://4 of a kind
                        for(int i=0;i<6;i++){//for 4 of a kind the count of any number in the dice roll must be more than 3 for scoring 
                                if(noOfVal[i]>3) plyrsCat[plyrNum][catNum]=sumOfRolls;
                        }
                        if(plyrsCat[plyrNum][catNum]=-1)plyrsCat[plyrNum][catNum]=0;
                        break;
                case  8://full house - 2 and 3 of a kind
                        for(int i=0;i<6;i++){
                                if (noOfVal[i]==2){
                                        for(int j=0;j<6;j++){
                                                if (noOfVal[j]==3) plyrsCat[plyrNum][catNum]=25;
                                        }
                                }
                        }
                        if(plyrsCat[plyrNum][catNum]=-1)plyrsCat[plyrNum][catNum]=0;
                        break;
                case 9://small straight - sequence 4      //for this category there is only three possible sequence available
                        if     (noOfVal[0]>0&&noOfVal[1]>0&&noOfVal[2]>0&&noOfVal[3]>0)//sequence 1,2,3,4
                                plyrsCat[plyrNum][catNum]=30;
                        else if(noOfVal[1]>0&&noOfVal[2]>0&&noOfVal[3]>0&&noOfVal[4]>0)//sequence 2,3,4,5
                                plyrsCat[plyrNum][catNum]=30;
                        else if(noOfVal[2]>0&&noOfVal[3]>0&&noOfVal[4]>0&&noOfVal[5]>0)//sequence 3,4,5,6
                                plyrsCat[plyrNum][catNum]=30;
                        else plyrsCat[plyrNum][catNum]=0;
                        break;
                case 10://large straight - sequence 5    //for this category there is only 2 possible sequence to check for
                        if     (noOfVal[0]==0&&noOfVal[1]==noOfVal[2]==noOfVal[3]==noOfVal[4]==noOfVal[5]==1){
                                plyrsCat[plyrNum][catNum]=40;
                        }
                        else if(noOfVal[5]==0&&noOfVal[0]==noOfVal[1]==noOfVal[2]==noOfVal[3]==noOfVal[4]==1){
                                plyrsCat[plyrNum][catNum]=40;
                        }
                        else    plyrsCat[plyrNum][catNum]=0;
                        break;
                case 11://yahtzee - 5 of a kind    //for this category all rolls must be equal
                        for(int i=0;i<<6;i++){
                                if(noOfVal[i]==5)plyrsCat[plyrNum][catNum]=50;
                        }
                        if(plyrsCat[plyrNum][catNum]=-1)plyrsCat[plyrNum][catNum]=0;
                        break;
                case 12://chance      //for chance i just add all rolls (using sumof rolls that is calculated earlier)
                        plyrsCat[plyrNum][catNum]=sumOfRolls;
                        break;
                default: return false;
        }
        return true;
}
void printScoresheet(string plyrs[],int cats[][20],int pCount){
    //print to screen
    cout <<setw(14)<<"Upper Sec."  <<setw(14)<<"Score req."  <<setw(14)<<plyrs[0]   <<setw(14)<<plyrs[1]   <<(pCount>2?plyrs[2]   :".")<<(pCount>3?plyrs[3]   :".")<<endl;
    cout <<setw(14)<<"Aces"        <<setw(14)<<"Count 1s"    <<setw(14)<<cats[0][0] <<setw(14)<<cats[1][0] <<(pCount>2?cats[2][0] :'.')<<(pCount>3?cats[3][0] :'.')<<endl;;
    cout <<setw(14)<<"Twos"        <<setw(14)<<"Count 2s"    <<setw(14)<<cats[0][1] <<setw(14)<<cats[1][1] <<(pCount>2?cats[2][1] :'.')<<(pCount>3?cats[3][1] :'.')<<endl;
    cout <<setw(14)<<"Threes"      <<setw(14)<<"Count3s"     <<setw(14)<<cats[0][2] <<setw(14)<<cats[1][2] <<(pCount>2?cats[2][2] :'.')<<(pCount>3?cats[3][2] :'.')<<endl;
    cout <<setw(14)<<"Fours"       <<setw(14)<<"Count 4s"    <<setw(14)<<cats[0][3] <<setw(14)<<cats[1][3] <<(pCount>2?cats[2][3] :'.')<<(pCount>3?cats[3][3] :'.')<<endl;
    cout <<setw(14)<<"Fives"       <<setw(14)<<"Count 5s"    <<setw(14)<<cats[0][4] <<setw(14)<<cats[1][4] <<(pCount>2?cats[2][4] :'.')<<(pCount>3?cats[3][4] :'.')<<endl;
    cout <<setw(14)<<"Sixes"       <<setw(14)<<"Count 6s"    <<setw(14)<<cats[0][5] <<setw(14)<<cats[1][5] <<(pCount>2?cats[2][5] :'.')<<(pCount>3?cats[3][5] :'.')<<endl;
    cout <<setw(14)<<"Tot. Score"  <<setw(14)<<"Total"       <<setw(14)<<cats[0][13]<<setw(14)<<cats[1][13]<<(pCount>2?cats[2][13]:'.')<<(pCount>3?cats[3][13]:'.')<<endl;
    cout <<setw(14)<<"Bonus points"<<setw(14)<<"Score 35"    <<setw(14)<<cats[0][14]<<setw(14)<<cats[1][14]<<(pCount>2?cats[2][14]:'.')<<(pCount>3?cats[3][14]:'.')<<endl;
    cout <<setw(14)<<"Total sec."  <<setw(14)<<"Total"       <<setw(14)<<cats[0][15]<<setw(14)<<cats[1][15]<<(pCount>2?cats[2][15]:'.')<<(pCount>3?cats[3][15]:'.')<<endl;
    cout <<setw(14)<<"Lower Sec"<<endl;
    cout <<setw(14)<<"3 of a kind" <<setw(14)<<"Add all dice"<<setw(14)<<cats[0][6] <<setw(14)<<cats[1][6] <<(pCount>2?cats[2][6] :'.')<<(pCount>3?cats[3][6] :'.')<<endl;
    cout <<setw(14)<<"4 of a kind" <<setw(14)<<"Add all dice"<<setw(14)<<cats[0][7] <<setw(14)<<cats[1][7] <<(pCount>2?cats[2][7] :'.')<<(pCount>3?cats[3][7] :'.')<<endl;
    cout <<setw(14)<<"Full House"  <<setw(14)<<"Score 25"    <<setw(14)<<cats[0][8] <<setw(14)<<cats[1][8] <<(pCount>2?cats[2][8] :'.')<<(pCount>3?cats[3][8] :'.')<<endl;
    cout <<setw(14)<<"Seq. of 4"   <<setw(14)<<"Score 30"    <<setw(14)<<cats[0][9] <<setw(14)<<cats[1][9] <<(pCount>2?cats[2][9] :'.')<<(pCount>3?cats[3][9] :'.')<<endl;
    cout <<setw(14)<<"Seq. of 5"   <<setw(14)<<"Score 40"    <<setw(14)<<cats[0][10]<<setw(14)<<cats[1][10]<<(pCount>2?cats[2][10]:'.')<<(pCount>3?cats[3][10]:'.')<<endl;
    cout <<setw(14)<<"Yahtzee"     <<setw(14)<<"Score 50"    <<setw(14)<<cats[0][11]<<setw(14)<<cats[1][11]<<(pCount>2?cats[2][11]:'.')<<(pCount>3?cats[3][11]:'.')<<endl;
    cout <<setw(14)<<"Chance"      <<setw(14)<<"Add all dice"<<setw(14)<<cats[0][12]<<setw(14)<<cats[1][12]<<(pCount>2?cats[2][12]:'.')<<(pCount>3?cats[3][12]:'.')<<endl;
    cout <<setw(14)<<"Ext. Yahtzee"<<setw(14)<<"Ext. Yahtzee"<<setw(14)<<cats[0][17]<<setw(14)<<cats[1][17]<<(pCount>2?cats[2][17]:'.')<<(pCount>3?cats[3][17]:'.')<<endl;
    cout <<setw(14)<<"Bonus"       <<setw(14)<<"100 each"    <<setw(14)<<cats[0][16]<<setw(14)<<cats[1][16]<<(pCount>2?cats[2][16]:'.')<<(pCount>3?cats[3][16]:'.')<<endl;
    cout <<setw(14)<<"Total sec."  <<setw(14)<<"Total"       <<setw(14)<<cats[0][18]<<setw(14)<<cats[1][18]<<(pCount>2?cats[2][18]:'.')<<(pCount>3?cats[3][18]:'.')<<endl;
    cout <<setw(14)<<"Grand total" <<setw(14)<<"Final Score" <<setw(14)<<cats[0][19]<<setw(14)<<cats[1][19]<<(pCount>2?cats[2][19]:'.')<<(pCount>3?cats[3][19]:'.')<<endl;
    //print to file
    ofstream outputFile;
    outputFile.open("scoresheet.dat");
    outputFile <<setw(14)<<"Upper Sec."  <<setw(14)<<"Score req."  <<setw(14)<<plyrs[0]   <<setw(14)<<plyrs[1]   <<(pCount>2?plyrs[2]   :".")<<(pCount>3?plyrs[3]   :".")<<endl;
    outputFile <<setw(14)<<"Aces"        <<setw(14)<<"Count 1s"    <<setw(14)<<cats[0][0] <<setw(14)<<cats[1][0] <<(pCount>2?cats[2][0] :'.')<<(pCount>3?cats[3][0] :'.')<<endl;;
    outputFile <<setw(14)<<"Twos"        <<setw(14)<<"Count 2s"    <<setw(14)<<cats[0][1] <<setw(14)<<cats[1][1] <<(pCount>2?cats[2][1] :'.')<<(pCount>3?cats[3][1] :'.')<<endl;
    outputFile <<setw(14)<<"Threes"      <<setw(14)<<"Count3s"     <<setw(14)<<cats[0][2] <<setw(14)<<cats[1][2] <<(pCount>2?cats[2][2] :'.')<<(pCount>3?cats[3][2] :'.')<<endl;
    outputFile <<setw(14)<<"Fours"       <<setw(14)<<"Count 4s"    <<setw(14)<<cats[0][3] <<setw(14)<<cats[1][3] <<(pCount>2?cats[2][3] :'.')<<(pCount>3?cats[3][3] :'.')<<endl;
    outputFile <<setw(14)<<"Fives"       <<setw(14)<<"Count 5s"    <<setw(14)<<cats[0][4] <<setw(14)<<cats[1][4] <<(pCount>2?cats[2][4] :'.')<<(pCount>3?cats[3][4] :'.')<<endl;
    outputFile <<setw(14)<<"Sixes"       <<setw(14)<<"Count 6s"    <<setw(14)<<cats[0][5] <<setw(14)<<cats[1][5] <<(pCount>2?cats[2][5] :'.')<<(pCount>3?cats[3][5] :'.')<<endl;
    outputFile <<setw(14)<<"Tot. Score"  <<setw(14)<<"Total"       <<setw(14)<<cats[0][13]<<setw(14)<<cats[1][13]<<(pCount>2?cats[2][13]:'.')<<(pCount>3?cats[3][13]:'.')<<endl;
    outputFile <<setw(14)<<"Bonus points"<<setw(14)<<"Score 35"    <<setw(14)<<cats[0][14]<<setw(14)<<cats[1][14]<<(pCount>2?cats[2][14]:'.')<<(pCount>3?cats[3][14]:'.')<<endl;
    outputFile <<setw(14)<<"Total sec."  <<setw(14)<<"Total"       <<setw(14)<<cats[0][15]<<setw(14)<<cats[1][15]<<(pCount>2?cats[2][15]:'.')<<(pCount>3?cats[3][15]:'.')<<endl;
    outputFile <<setw(14)<<"Lower Sec"<<endl;
    outputFile <<setw(14)<<"3 of a kind" <<setw(14)<<"Add all dice"<<setw(14)<<cats[0][6] <<setw(14)<<cats[1][6] <<(pCount>2?cats[2][6] :'.')<<(pCount>3?cats[3][6] :'.')<<endl;
    outputFile <<setw(14)<<"4 of a kind" <<setw(14)<<"Add all dice"<<setw(14)<<cats[0][7] <<setw(14)<<cats[1][7] <<(pCount>2?cats[2][7] :'.')<<(pCount>3?cats[3][7] :'.')<<endl;
    outputFile <<setw(14)<<"Full House"  <<setw(14)<<"Score 25"    <<setw(14)<<cats[0][8] <<setw(14)<<cats[1][8] <<(pCount>2?cats[2][8] :'.')<<(pCount>3?cats[3][8] :'.')<<endl;
    outputFile <<setw(14)<<"Seq. of 4"   <<setw(14)<<"Score 30"    <<setw(14)<<cats[0][9] <<setw(14)<<cats[1][9] <<(pCount>2?cats[2][9] :'.')<<(pCount>3?cats[3][9] :'.')<<endl;
    outputFile <<setw(14)<<"Seq. of 5"   <<setw(14)<<"Score 40"    <<setw(14)<<cats[0][10]<<setw(14)<<cats[1][10]<<(pCount>2?cats[2][10]:'.')<<(pCount>3?cats[3][10]:'.')<<endl;
    outputFile <<setw(14)<<"Yahtzee"     <<setw(14)<<"Score 50"    <<setw(14)<<cats[0][11]<<setw(14)<<cats[1][11]<<(pCount>2?cats[2][11]:'.')<<(pCount>3?cats[3][11]:'.')<<endl;
    outputFile <<setw(14)<<"Chance"      <<setw(14)<<"Add all dice"<<setw(14)<<cats[0][12]<<setw(14)<<cats[1][12]<<(pCount>2?cats[2][12]:'.')<<(pCount>3?cats[3][12]:'.')<<endl;
    outputFile <<setw(14)<<"Ext. Yahtzee"<<setw(14)<<"Ext. Yahtzee"<<setw(14)<<cats[0][17]<<setw(14)<<cats[1][17]<<(pCount>2?cats[2][17]:'.')<<(pCount>3?cats[3][17]:'.')<<endl;
    outputFile <<setw(14)<<"Bonus"       <<setw(14)<<"100 each"    <<setw(14)<<cats[0][16]<<setw(14)<<cats[1][16]<<(pCount>2?cats[2][16]:'.')<<(pCount>3?cats[3][16]:'.')<<endl;
    outputFile <<setw(14)<<"Total sec."  <<setw(14)<<"Total"       <<setw(14)<<cats[0][18]<<setw(14)<<cats[1][18]<<(pCount>2?cats[2][18]:'.')<<(pCount>3?cats[3][18]:'.')<<endl;
    outputFile <<setw(14)<<"Grand total" <<setw(14)<<"Final Score" <<setw(14)<<cats[0][19]<<setw(14)<<cats[1][19]<<(pCount>2?cats[2][19]:'.')<<(pCount>3?cats[3][19]:'.')<<endl;

}