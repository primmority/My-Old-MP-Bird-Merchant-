/******************************************************************************
This is to certify that this project is my own work, based on my personal
efforts in studying and applying the concepts learned. I have constructed
the functions and their respective algorithms and corresponding code by
myself. The program was run, tested, and debugged by my own efforts. I
further certify that I have not copied in part or whole or otherwise
plagiarized the work of other students and/or persons.
Shann Kendrick C. Chua - 12523755 - S20B
******************************************************************************/
/*   
     Description:      <Describe what this program does briefly>
     Programmed by:    Shann Kendrick C. Chua   - S20B
     Last modified:    Nov 24, 2025
     Version:          Base(1)
    [Acknowledgements: <list of sites or borrowed libraries and sources>]
*/
#include <stdio.h>


void BuyingSeed(float *pSeeds, float *fCorn, char *cLocation, float *pInput);
void BuyingCorn(float *pSeeds, float *fCorn, char *cLocation, float *pInput);
void TravelAndSeedGain (int *pCurrentDay, float *pSeeds, char *pLocation, char cInput);
void DisplayInfo (float fSeed, float fCorn, char pLocation, int pCurrentDay);
int WinCondition(float *pCorn);

/* 
    This function serves to exchange Corn for Seeds
    Precondition: The player chose to buy Seed (S) and has inputted a valid amount(Relative to their current inventory)
    @param pSeeds is how much seeds the player has and will have after the trade
    @param fCorn is how much corn the player has and will have after the trade
    @param*pInput is how much Seed the Player wants to buy
    @param pLocation indicates the current Location (i.e Duck Land) of the player
    @return is how much seed the player gains and the corn the player spent
*/
void BuyingSeed(float *pSeeds, float *fCorn, char *cLocation, float *pInput)
{
	
    float LocVal, Cost;
    char cLoc;
    cLoc = *cLocation;

  switch(cLoc)
    {
        case 'Q': LocVal =  1.00;
        break;
        case 'T': LocVal = 2.00;
        break;
        case 'D': LocVal = 0.75;
        break;
        case 'P': LocVal = 1.00;
        break;
    }

  Cost = (*pInput) * (LocVal);
  if (Cost <= *fCorn)
  { 
    *pSeeds += *pInput;
    *fCorn -= Cost;  
  }

} 

/*
    This function serves to exchange Seeds to Corn
    Precondtion: The player chose to buy Corn (C) and has inputted a valid amount(Relative to their current inventory) 
    @param pSeeds is how much seeds the player has and will have after the trade
    @param fCorn is how much corn the player has and will have after the trade
    @param*pInput is how much Seed the Player wants to buy
    @param pLocation indicates the current Location (i.e Duck Land) of the player
    @return is how the seed the player gains and the corn the player spent*/
void BuyingCorn(float *pSeeds, float *fCorn, char *cLocation, float *pInput)
{
	
    float LocVal, Cost;
    char cLoc;

    cLoc = *cLocation;

  switch(cLoc)
    {
        case 'Q': LocVal =  1.50;
        break;
        case 'T': LocVal = 1.00;
        break;
        case 'D': LocVal = 1.50;
        break;
        case 'P': LocVal = 0.75;
        break;
    }

  Cost = (*pInput) * (LocVal);
  
  if (Cost <= *pSeeds){

  *fCorn += *pInput;
  *pSeeds -= Cost;  
 }

} 

/*  
    Move to a different location and Get a seed per day that has passed
    Precondition: The player chose to to travel to a new location (Inputted Q, D, T, or P)
    @param nCurrentDay indicates the current day in the game
    @param pSeeds is used to give the player seeds depending on how many days their travel taked
    @param pLocation is to indicate the player's current location
    @param cInput indicates the player's decision which is also affected by their location
    @return the player's seeds

*/

void TravelAndSeedGain (int *pCurrentDay, float *pSeeds, char *pLocation, char cInput)
{

    int nInitialDay = *pCurrentDay,
        nCDay = *pCurrentDay;
    char cLoc = *pLocation;

    if(cLoc == 'Q')
    {
        switch(cInput)
        {
            case 'T': 
            *pLocation = 'T';
            nCDay += 3; 
            break;

            case 'D': 
            *pLocation = 'D'; 
            nCDay += 5;
            break;
        }
        
    }
    if(cLoc == 'T')
    {
        switch(cInput)
        {
            case 'P': 
            *pLocation = 'P';
            nCDay += 4; 
            break;
   
            case 'D': 
            *pLocation = 'D';
            nCDay += 3;
            break;

            case 'Q':
            *pLocation = 'Q';
            nCDay += 3;
            break;
        }
        
    }
    if(cLoc == 'D')
    {
        switch(cInput)
        {
            case 'P':
            *pLocation = 'P';
            nCDay += 2; 
            break;

            case 'T': 
            *pLocation = 'T';
            nCDay += 3;
            break;

            case 'Q': 
            *pLocation = 'Q';
            nCDay += 5;
            break;
        }
        
    }
    if(cLoc == 'P')
    {
        switch(cInput)
        {
            case 'T':
            *pLocation = 'T';
            nCDay += 4; 
            break;

            case 'D': 
            *pLocation = 'D';
            nCDay += 2;
            break;
        } 

    }

    *pCurrentDay = nCDay;
    *pSeeds += (nCDay - nInitialDay);
    nInitialDay = nCDay;

}

/*Displays information and options*/
void DisplayInfo (float fSeed, float fCorn, char pLocation, int pCurrentDay)
{
        
        switch(pLocation)
        {
            case 'Q':printf("Loc : Quail Land\n");
            break;
            case 'D':printf("Loc : Duck Land\n");
            break;
            case 'T':printf("Loc : Turkey Land\n");
            break;
            case 'P':printf("Loc : Parrot Land\n");
            break;
        }

        printf("Seed: %.2f\n", fSeed);
        printf("Corn: %.2f\n", fCorn);
        printf("Day : %d\n", pCurrentDay);
        printf("=========================\n");
        printf("What would you like to do?\n");

        switch(pLocation)
        {
                case 'Q': {
                printf("C - Buy Corn (1.50 Seed)\n");
                printf("S - Buy Seed (1.00 Corn)\n");
                printf("T - Go to Turkey Land (3 Days)\n");
                printf("D - Go to Duck Land (5 Days)\n\n"); 
                break;
                }
                
                case 'T': {
                printf("C - Buy Corn (1.00 Seed)\n");
                printf("S - Buy Seed (2.00 Corn)\n");    
                printf("P - Go to Parrot Land (4 Days)\n");
                printf("D - Go to Duck Land (3 Days)\n"); 
                printf("Q - Go to Quail Land (3 Days)\n\n");
                break;
                }

                case 'D': {
                printf("C - Buy Corn (1.50 Seed)\n");
                printf("S - Buy Seed (0.75 Corn)\n");       
                printf("P - Go to Parrot Land (2 Days)\n");
                printf("T - Go to Turkey Land (3 Days)\n"); 
                printf("Q - Go to Quail Land (5 Days)\n\n");
                break;
                }
                
                case 'P': {
                printf("C - Buy Corn (0.75 Seed)\n");
                printf("S - Buy Seed (1.00 Corn)\n");       
                printf("T - Go to Turkey Land (4 Days)\n");
                printf("D - Go to Duck Land (2 Days)\n\n"); 
                break;
                }

        }
}

/*
    This function checks if the player has reached their goal
    @param fCorn is the Key indicator if the player was succesful
    @param nCurrentDay ends the game regardless if the player meets the goal
    @return is a letter if the player won or not
*/

int WinCondition(float *pCorn)
{   
    float Temp = *pCorn;
    char cStatus;

    if (Temp >=30)
        cStatus = 'W';
    else
        cStatus = 'L';    

    return cStatus=='W';
}



int main(){

    int nCurrentDay = 0, *pCurrentDay;

    float fSeeds = 5.00, fCorn = 0.00, fInput,
         *pSeeds, *pCorn, *pInput;

    char cLocation = 'Q', *pLocation, 
     cInput;

    pSeeds = &fSeeds;
    pCorn = &fCorn;
    pCurrentDay = &nCurrentDay;
    pLocation = &cLocation;
    pInput = &fInput;
   

    while (nCurrentDay < 26 || fCorn >= 30.00)
    {

        DisplayInfo (fSeeds, fCorn, cLocation, nCurrentDay);

        scanf("%c", &cInput);

        if (cInput == 'C'){
            printf("How Much Corn?\n");
            scanf("%f", &fInput);
            BuyingCorn(pSeeds, pCorn, pLocation, pInput);
        }
        else if (cInput == 'S'){
            printf("How Much Seed?\n");
            scanf("%f", &fInput);
            BuyingSeed(pSeeds, pCorn, pLocation,pInput);
        }
        else
         TravelAndSeedGain (pCurrentDay, pSeeds,pLocation, cInput);

      


        printf("\n\n\n\n\n\n");
    }

    if (WinCondition(pCorn) == 1)
    printf("Congratulations, you have won!!");
    else printf("You lose  :(");

return 0;
}