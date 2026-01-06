#include <stdio.h>


/*gcc -Wall -std=c99 Test_Cases.c Bird_Merchant_V1.c -o run.exe*/
void BuyingSeed(float *pSeeds, float *fCorn, char *cLocation, float *pInput);
void BuyingCorn(float *pSeeds, float *fCorn, char *cLocation, float *pInput);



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

void BuyingCorn(float *pSeeds, float *fCorn, char *cLocation, float *fInput);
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

int BuyingCornTest(float fSeeds, float fCorn, char cLocation, float fInput, float fExpectedSeeds, float fExpectedCorns){

  char cStatus;
  float fRes, fRes2;
  
  printf("Params:\n"); 
  printf("  fSeeds = %.2f\n", fSeeds);
	printf("  fCorn = %.2f\n", fCorn);
	printf("  cLocation = %c\n", cLocation);
  printf("  fInput = %.2f\n\n",fInput);
  

 BuyingCorn(*pSeeds,*fCorn, *cLocation, *pInput);
  fRes2 = fCorn;
  fRes  = pSeeds;
	
	printf("Result:\n");
  printf("  fSeeds = %.2f\n", fRes);
  printf("  fCorns = %.2f\n\n", fRes2);
	printf("Expected:\n"); 
  printf("  fSeeds = %.2f\n", fExpectedSeeds);   
  printf("  fCorns = %.2f\n", fExpectedCorns);
	
  if(fRes == fExpectedSeeds && fRes2 == fExpectedCorns)
    	cStatus = 'P';
	else
    	cStatus = 'F';
	printf(" 	Status	: %c\n\n", cStatus);
	
  return 'P'==cStatus;
}

int BuyingSeedTest(float fSeeds, float fCorn, char cLocation, float fInput, float fExpectedSeeds, float fExpectedCorns){

  char cStatus;
  float fRes, fRes2;
  
  printf("Params:\n"); 
  printf("  fSeeds = %.2f\n", fSeeds);
	printf("  fCorn = %.2f\n", fCorn);
	printf("  cLocation = %c\n", cLocation);
  printf("  fInput = %.2f\n\n",fInput);
  BuyingSeed(*pSeeds, *fCorn, *cLocation, *fInput);

  fRes2 = fCorn;
  fRes  = fSeeds;
	
	printf("Result:\n");
  printf("  fSeeds = %.2f\n", fRes);
  printf("  fCorns = %.2f\n\n", fRes2);
	printf("Expected:\n"); 
  printf("  fSeeds = %.2f\n", fExpectedSeeds);   
  printf("  fCorns = %.2f\n", fExpectedCorns);
	
  if(fRes == fExpectedSeeds && fRes2 == fExpectedCorns)
    	cStatus = 'P';
	else
    	cStatus = 'F';
	printf(" 	Status	: %c\n\n", cStatus);
	
  return 'P'==cStatus;
}

int main(){

/*  Test Function: BUying Corn */  
int nTotal=0, nTestCases=0;

  printf("Function: BuyingCorn\n");
  printf("  1) Normal Exchange in Quail Land\n");
  nTotal += BuyingCornTest(9.00, 5.00, 'Q', 6.00, 0.00, 11.00);
  nTestCases++;
 
  printf("  2) Inputting a Decimal Value in Turkey Land\n");
  nTotal += BuyingCornTest(20.00, 0.00, 'T', 11.50, 8.50, 11.50);
  nTestCases++;
 
  printf("  3) Not enough Money to Buy in Parrot Land\n");
  nTotal += BuyingCornTest(10.00, 5.00, 'P', 50.00, 10.00, 5.00);
  nTestCases++;
 
  printf("Passed: %d/%d\n\n\n\n", nTotal, nTestCases);
 
/*Test Function: Buying Seed*/
  nTotal=0, nTestCases=0;
  printf("Function: BuyingSeed\n");
  printf("  1) Normal Exchange in Parrot Land\n");
  nTotal += BuyingSeedTest(9.00, 5.00, 'P', 5.00, 14.00, 0.00);
  nTestCases++;
 
  printf("  2) Inputting a Decimal Value in Quail Land\n");
  nTotal += BuyingSeedTest(12.75, 10.00, 'Q', 1.50, 14.25, 8.50);
  nTestCases++;
 
  printf("  3) Not enough Money to Buy in Parrot Land\n");
  nTotal += BuyingSeedTest(10.00, 5.00, 'P', 50.00, 10.00, 5.00);
  nTestCases++;
 
 printf("Passed: %d/%d\n", nTotal, nTestCases);  






return 0;

}