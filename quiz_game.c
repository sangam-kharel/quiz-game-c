#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TOTAL_QUESTIONS 10

struct Question
{
    char question[200];
    char optionA[100];
    char optionB[100];
    char optionC[100];
    char optionD[100];
    char answer;
};

struct Question quiz[TOTAL_QUESTIONS]=
{
{
"What is the capital of Nepal?",
"Kathmandu",
"Pokhara",
"Butwal",
"Biratnagar",
'A'
},

{
"Which language is used in C Programming?",
"C",
"Java",
"Python",
"HTML",
'A'
},

{
"Who developed C language?",
"Dennis Ritchie",
"James Gosling",
"Bjarne Stroustrup",
"Guido van Rossum",
'A'
},

{
"Which symbol ends a C statement?",
".",
",",
";",
":",
'C'
},

{
"How many bits are in one byte?",
"4",
"8",
"16",
"32",
'B'
},

{
"Which function prints output?",
"scanf()",
"print()",
"printf()",
"display()",
'C'
},

{
"Which operator is used for addition?",
"+",
"-",
"*",
"/",
'A'
},

{
"Which header file is needed for printf()?",
"stdlib.h",
"stdio.h",
"math.h",
"string.h",
'B'
},

{
"Which loop always executes at least once?",
"for",
"while",
"do while",
"none",
'C'
},

{
"Which keyword returns a value?",
"stop",
"exit",
"return",
"break",
'C'
}
};

void shuffle()
{
    srand(time(NULL));

    for(int i=0;i<TOTAL_QUESTIONS;i++)
    {
        int j=rand()%TOTAL_QUESTIONS;

        struct Question temp=quiz[i];
        quiz[i]=quiz[j];
        quiz[j]=temp;
    }
}

void saveScore(char name[],int score)
{
    FILE *fp=fopen("highscores.txt","a");

    if(fp==NULL)
    {
        printf("Cannot open file.\n");
        return;
    }

    fprintf(fp,"%s %d\n",name,score);

    fclose(fp);
}

void showScores()
{
    FILE *fp=fopen("highscores.txt","r");

    char name[100];
    int score;

    if(fp==NULL)
    {
        printf("\nNo High Scores Yet!\n");
        return;
    }

    printf("\n====== HIGH SCORES ======\n");

    while(fscanf(fp,"%s %d",name,&score)!=EOF)
    {
        printf("%-20s %d\n",name,score);
    }

    fclose(fp);
}

int main()
{
    int score=0;
    char choice;
    char name[100];

    printf("====================================\n");
    printf("      QUIZ GAME SYSTEM\n");
    printf("====================================\n");

    printf("Enter your name: ");
    scanf("%s",name);

    shuffle();

    for(int i=0;i<TOTAL_QUESTIONS;i++)
    {
        printf("\nQuestion %d\n",i+1);

        printf("%s\n",quiz[i].question);

        printf("A. %s\n",quiz[i].optionA);
        printf("B. %s\n",quiz[i].optionB);
        printf("C. %s\n",quiz[i].optionC);
        printf("D. %s\n",quiz[i].optionD);

        printf("Your Answer: ");
        scanf(" %c",&choice);

        if(choice>='a' && choice<='z')
            choice-=32;

        if(choice==quiz[i].answer)
        {
            printf("Correct!\n");
            score++;
        }
        else
        {
            printf("Wrong! Correct Answer: %c\n",quiz[i].answer);
        }
    }

    printf("\n=====================\n");
    printf("Quiz Finished!\n");
    printf("Player : %s\n",name);
    printf("Score  : %d/%d\n",score,TOTAL_QUESTIONS);
    printf("=====================\n");

    saveScore(name,score);

    printf("\n");

    showScores();

    return 0;
}
