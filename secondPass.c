#include "general.h"
#include "secondPass.h"
void secondPass(char fileBase[], char **input[], codeLine code[], int instructionCounter, int dataCounter, reserved *headFixed, reserved *headNonFixed, int *numSpaceSegments, int *numCSVsegments, int *numStrSegments, int *firstPassErrorFlag)
{
/* Declarations */
int secondPassError = FALSE, errorFlag = *firstPassErrorFlag, relevantSegment, externFlag = FALSE, entryFlag = FALSE, i, extLine = 0;
char obFileName[FILE_NAME_LEN], extFileName[FILE_NAME_LEN], entFileName[FILE_NAME_LEN], printToFile[MAX_PRINT_TO_OB_FILE], extChar[MAX_PRINT_TO_EXT_FILE];
FILE *fPtrOb, *fPtrExt;
reserved *tempNonFixed;
headNonFixed = reset_reserved_list_head(headNonFixed);
/* Create OB file & ENT files */
char_arrays_initializing(entFileName, FILE_NAME_LEN);
strcpy(entFileName, fileBase);
strcat(entFileName, DOT_ENT);
createEntFile(headNonFixed, &entryFlag, entFileName);
strcpy(obFileName, fileBase);
strcat(obFileName, DOT_OB);
fPtrOb = fopen(obFileName,APPEND_MODE);
/* Add OB file's header */
char_arrays_initializing(printToFile, MAX_PRINT_TO_OB_FILE);
sprintf(printToFile, "%7d %d\n", instructionCounter, dataCounter);
fputs(printToFile, fPtrOb);
/* fix data labels's address by adding ICF */
tempNonFixed = headNonFixed;
while(tempNonFixed != NULL)
	{
	if(tempNonFixed->type == LABEL && tempNonFixed->codeOrData == DATA)
		tempNonFixed->address = tempNonFixed->address + instructionCounter;
	tempNonFixed = tempNonFixed->next;
	}
/* Go over codeLine code array (here is a merged array of both the original code & data). If the code part is incomplete, fix it. in anyhow, add it in order to OB file */
for(i = 0; i < instructionCounter + dataCounter; i++)
	{
	secondPassError = FALSE;
	if(code[i].isCompletedOnFirstPass == FALSE)
		{
		lineParsing(input, code[i].line, code[i].lineCount, numSpaceSegments, numCSVsegments, numStrSegments, headFixed, &relevantSegment, FALSE);
		tempNonFixed = fixIncompleteCodeLines(code, i, input[SECOND_SEGMENT], headNonFixed, headFixed, &secondPassError, &externFlag, 				&entryFlag);				
		numSegmentsCleaner(numSpaceSegments, numCSVsegments, numStrSegments, input);	/* initiating input array segments */ 
		}
	if(secondPassError == FALSE)
		{
	
		fileLinePrinting(i + LINE_COUNTING_STARTING_POINT, fPtrOb);
		if(code[i].signedOrUnsigned == SIGNED)
			printIntInHexadecimal(code[i].SintToBeTranslatedToBinary, fPtrOb);
		else if(code[i].signedOrUnsigned == UNSIGNED)
			printIntInHexadecimal(code[i].USintToBeTranslatedToBinary, fPtrOb);
		}
	if(errorFlag == FALSE && secondPassError == TRUE)	/* if an error was raised, flag it to eventually the .ob file will be deleted. However, 								secondPassError will be reset to FALSE in the next while iteration, to allow further processing of 									additional input lines */
		errorFlag = TRUE;
	}
fclose(fPtrOb);
/* Create EXT file, if needed */
if(externFlag == TRUE)
	{
	char_arrays_initializing(extFileName, FILE_NAME_LEN);
	strcpy(extFileName, fileBase);
	strcat(extFileName, DOT_EXT);
	fPtrExt = fopen(extFileName,APPEND_MODE);
	tempNonFixed = headNonFixed;
	while(tempNonFixed != NULL)
		{
		if(tempNonFixed->isExtern == TRUE)
			{
			char_arrays_initializing(extChar, MAX_PRINT_TO_EXT_FILE);
			extLine = tempNonFixed->address + LINE_COUNTING_STARTING_POINT;
			strcpy(extChar, tempNonFixed->name);
			strcat(extChar, " ");
			char_arrays_initializing(printToFile, MAX_PRINT_TO_OB_FILE);
			zerosCalculating(extLine, printToFile);
			strcat(extChar, printToFile);	
			fputs(extChar, fPtrExt);
			}
		tempNonFixed = tempNonFixed->next;
		}
	fclose(fPtrExt);
	}
/* if an error was raised at any point, remove .ob file */
if(errorFlag == TRUE)
	remove(obFileName);
/* Remove ENT/EXT file/s if there weren't any entries or externs, accordingly, or if an error was raised in second pass */
if (entryFlag == FALSE || errorFlag == TRUE)
	remove(entFileName);
if(externFlag == FALSE || errorFlag == TRUE)
	remove(extFileName);
return;
}


/* A function which "translates" a number to its hexadecimel representation and adds it to the OB file, including leading zeros- to fill up 6 digits */
static void printIntInHexadecimal(int num,  FILE *fPtrOb)
{
char zeros[HEXA_NUM_LEN], hexa[HEXA_NUM_LEN], negNumHexa[MIN_STR_FOR_NEG_NUM_HEXA];
char_arrays_initializing(zeros, HEXA_NUM_LEN);
char_arrays_initializing(hexa, HEXA_NUM_LEN);
char_arrays_initializing(negNumHexa, MIN_STR_FOR_NEG_NUM_HEXA);
if(num >= 0)
	{
	leadingZerosForPrintingHexadecimal(num,zeros);
	sprintf(hexa,"%x\n",num);
	strcat(zeros,hexa);
	}
else
	{
	sprintf(negNumHexa,"%x\n",num);
	shortenStrings(negNumHexa, zeros, MIN_STR_FOR_NEG_NUM_HEXA - HEXA_NUM_LEN, MIN_STR_FOR_NEG_NUM_HEXA);
	}
fputs(zeros, fPtrOb);
}

/* A static function which supports the printIntInHexadecimal by filling in the correct number of leading zeros to match 6 digits */
static void leadingZerosForPrintingHexadecimal(int num, char zeros[])
{
if(num < HEXA0x10)
	strcat(zeros,FIVE_ZEROS);
else if(num >= HEXA0x10 && num < HEXA0x100)
	strcat(zeros,FOUR_ZEROS);
else if(num >= HEXA0x100 && num < HEXA0x1000)
	strcat(zeros,THREE_ZEROS);
else if(num >= HEXA0x1000 && num < HEXA0x10000)
	strcat(zeros,TWO_ZEROS);
else if(num >= HEXA0x10000 && num < HEXA0x100000)
	strcat(zeros,ONE_ZERO);
return;
}

/* A function which adds the correct amount of leading zeros to code's line number to fit 7 digits. The function adds it to th OB file */
static void fileLinePrinting(int lineNum, FILE *fPtr)
{
char printToFile[MAX_PRINT_TO_OB_FILE];
zerosCalculating(lineNum, printToFile);
fputs(printToFile, fPtr);
}


/* A static function which supports fileLinePrinting in calculating how many leading zeros is needed to add (assuming numbers starting at 100 and 7 digits are needed to be printed) */
static char * zerosCalculating(int lineNum, char zeros[])
{
if(lineNum < FOUR_DIGITS)
	sprintf(zeros, "%s%d ",OUTPUT_FILE_4_LEADING_ZEROS, lineNum);
else if(lineNum >= FOUR_DIGITS && lineNum < FIVE_DIGITS)
	sprintf(zeros, "%s%d ",OUTPUT_FILE_3_LEADING_ZEROS, lineNum);
else if(lineNum >= FIVE_DIGITS && lineNum < SIX_DIGITS)
	sprintf(zeros, "%s%d ",OUTPUT_FILE_2_LEADING_ZEROS, lineNum);
else if(lineNum >= SIX_DIGITS && lineNum < SEVEN_DIGITS)
	sprintf(zeros, "%s%d ",OUTPUT_FILE_1_LEADING_ZEROS, lineNum);
else
	sprintf(zeros, "%d ", lineNum);
return zeros;
}


/* A function which creates an ent file for entries in the code, if there are any. It iterate over the fixed reserved list to see if there are any entry objects there. if there are, it creates an ent file. it populates the file with the entry names and address, which it finds while iterates over the nonFixed reserved list */
static void createEntFile(reserved *headNonFixed, int *entryFlag, char entFileName[])
{
reserved *temp1, *temp2;
short whileBreakFlag;
char entName[SEGMENT_LEN];
int lineNum;
FILE *fPtrEnt;
char_arrays_initializing(entName, SEGMENT_LEN);
temp1 = headNonFixed;
while(temp1 != NULL)	/* create ENT file, if needed */
	{
	if((temp1->type == ENTRY) && (*entryFlag == FALSE))	/* first entry-type in nonFixed list was hit. create an entry file and flag it. Then, add the entry 									details to the file: name, space, line number in right format */
		{
		*entryFlag = TRUE;
		fPtrEnt = fopen(entFileName,APPEND_MODE);
		strcpy(entName, temp1->name);
		fputs(entName, fPtrEnt);
		fputc(ASCII_VALUE_OF_SPACE, fPtrEnt);
		temp2 = headNonFixed;
		whileBreakFlag = FALSE;
		while(whileBreakFlag == FALSE)
			{
			if((temp2->type == LABEL) && (strcmp(temp2->name,entName) == 0))
				{
				lineNum = temp2->address + LINE_COUNTING_STARTING_POINT;
				fileLinePrinting(lineNum, fPtrEnt);
				whileBreakFlag = TRUE;
				}
			if(whileBreakFlag == FALSE)
				temp2 = temp2->next;
			}
		}
	else if(temp1->type == ENTRY)	/* additional entry-type in nonFixed list were hit. add it to the file in the right format */
		{
		strcpy(entName, temp1->name);
		fputs(entName, fPtrEnt);
		fputc(ASCII_VALUE_OF_SPACE, fPtrEnt);
		temp2 = headNonFixed;
		whileBreakFlag = FALSE;
		while(whileBreakFlag == FALSE)
			{
			if((temp2->type == LABEL) && (strcmp(temp2->name,entName) == 0))
				{
				lineNum = temp2->address + LINE_COUNTING_STARTING_POINT;
				fileLinePrinting(lineNum, fPtrEnt);
				whileBreakFlag = TRUE;
				}
			if(whileBreakFlag == FALSE)
				temp2 = temp2->next;
			}
		}
	temp1 = temp1->next;
	}
if(*entryFlag == FALSE)
	return;
else
	fclose(fPtrEnt);
return;
}


/* A function which recieves a pointer to codeArray cell, which is marked as incomplete and complete it. In order to do so, the function first determines which of the possible two types of addressing system the label operand(s) are, and once identified, it finds the label's address, from it it calculates the missing codeLine parts. it returns a pointer to a reserved object of the label, which was impossible to process in firstPass. if there are more than one labels in the incomplete code line, it returns a pointer to the last of it */
static reserved * fixIncompleteCodeLines(codeLine code[], int codeIndex, char *CSVinput[], reserved *headNonFixed, reserved *headFixed, int *error, int *externFlag, int *entryFlag)
{
reserved *temp = NULL;
signed int sign = 0;
unsigned int unsign = 0;
short j, whileBreakFlag;
char label[SEGMENT_LEN], externCharArray[SEGMENT_LEN];
for(j = FIRST_SEGMENT; j < MAX_OPERANDS; j++)	/* iterate over the operands (which are stored in CSVinput array) */
	{	
	if(CSVinput[j][FIRST_SEGMENT] == ASCII_VALUE_OF_AMPERSAND)	/* meaning, this is a label, and the addressing system is #2, relative one */
		{		
		sign = codeIndex -1;	/* the address of the command. That is, one codeline before the address of the relative operand */		
		temp = headNonFixed;
		whileBreakFlag = FALSE;
		char_arrays_initializing(label, SEGMENT_LEN);
		getRidOfLeadingChar(CSVinput[j], label);	/* get gid of leading ampersand char, to get the net label */
		while(temp != NULL && whileBreakFlag == FALSE)
			{
			if(strcmp(label, temp->name) == 0)
				{				
				sign = temp->address - sign;
				whileBreakFlag = TRUE;
				}
			if(whileBreakFlag == FALSE)
				temp = temp->next;
			}		
		/* possible errors */
		if(temp == NULL)	/* no such label found in nonFixed list, but still could be a register */
			{
			printf(ERROR_12, code[codeIndex].lineCount);
			*error = TRUE;
			}
		else if(sign < MIN_INT_FOR_SIGNED_21_BITS || sign > MAX_INT_FOR_SIGNED_21_BITS)
			{
			printf(ERROR_23, code[codeIndex].lineCount);
			*error = TRUE;
			}
		else if(temp->codeOrData == DATA || temp->isExtern == TRUE)	/* relative addressing system is only allowed for code labels. data and externs 										should raise an error*/
			{
			whileBreakFlag = FALSE;
			temp = headFixed;
			while(temp != NULL && whileBreakFlag == FALSE)
				{
				if(strcmp(temp->name , label) == 0)
					whileBreakFlag = TRUE;
				if(whileBreakFlag == FALSE)
					temp = temp->next;
				}
			if(temp != NULL && temp->type == REGISTER)
				continue;
			else	/* not a register, so an error */
				{
				printf(ERROR_21, code[codeIndex].lineCount);
				*error = TRUE;
				}
			}
		if(*error == FALSE)
			{
			sign = sign << NUM_ARE_BITS;	/* shift left 3 bits, to leave room for the ARE fields */
			sign = sign | ARE_A;
			code[codeIndex].SintToBeTranslatedToBinary = sign;
			}
		}
	else if( isalpha(CSVinput[j][FIRST_SEGMENT]) == 0)	/* The only other option for incomplete codeLine is for addressing system #1, direct, which 									requires a label name without no prefix. Therefore, if the first char is anything but alphnumeric, 									the segment being checked is not a legal label. either the label in search will be found later on, 									or no label will be found, which will later raise an error */
		continue;
	else	/* might be a direct addressing system label, but needs to be checked */
		{
		temp = headNonFixed;
		whileBreakFlag = FALSE;
		while(temp != NULL && whileBreakFlag == FALSE)
			{
			if(strcmp(CSVinput[j], temp->name) == 0)
				{
				unsign = temp->address;
				whileBreakFlag = TRUE;
				}
			if(whileBreakFlag == FALSE)
				temp = temp->next;
			}
		if(temp == NULL)	/* no such label/extern/entry found in nonFixed list, but still could be a register */
			{
			whileBreakFlag = FALSE;
			temp = headFixed;
			while(temp != NULL && whileBreakFlag == FALSE)
				{
				if(strcmp(temp->name , CSVinput[j]) == 0)
					whileBreakFlag = TRUE;
				if(whileBreakFlag == FALSE)
					temp = temp->next;
				}
			if(temp != NULL && temp->type == REGISTER)
				continue;
			else	/* not a register, so an error */
				{
				printf(ERROR_12, code[codeIndex].lineCount);
				*error = TRUE;
				}
			}
		else if(temp->isExtern == TRUE)	/* extern handling: externs definitions were mapped into nonFixed list during first pass, with a DUMMY_ADDRESS. 						When iterating over operands and encounter an extern, the question is if it's the first time it was encountered. 							So, id address is dummy, all is needed is to update the address to a real one. Otherwise, a new nonFixed object is 							to be created, and the nonFixed list to be re-sorted. different usages of the same extern will be resulted by 							different nonFixed objects, which have the same name, but different address. Per sorting criteria, the two objects 							will be next to each other */
			{
			if(temp->address == DUMMY_ADDRESS)
				{		
				temp->address = codeIndex;
				if(*externFlag == FALSE)
					*externFlag = TRUE;
				}
			else
				{
				char_arrays_initializing(externCharArray, SEGMENT_LEN);
				strcpy(externCharArray, temp->name);
				temp = addingReservedObjectToList(headNonFixed, EXTERN, externCharArray);
				temp->address = codeIndex;
				headNonFixed = alphbetically_orgenize_reserved_list(temp, headNonFixed, error, code[codeIndex].lineCount);
				}
			unsign = ARE_E;
			code[codeIndex].USintToBeTranslatedToBinary = unsign;
			}
		else if(temp->type == ENTRY)	/* entries are handled elsewhere */
			continue;
		else	/* a direct addressing system label */
			{
			if(temp->codeOrData == CODE)	/* direct addresing can only reffers to a data label. If it reffers to a code, raise an error */
				{
				printf(ERROR_25, code[codeIndex].lineCount);
				*error = TRUE;
				}
			if(*error == FALSE)
				{
				unsign = temp->address;
				unsign = unsign << NUM_ARE_BITS;
				if(unsign > MAX_INT_FOR_UNSIGNED_21_BITS)
					{
					printf(ERROR_24, code[codeIndex].lineCount);
					*error = TRUE;				
					}
				}
			if(*error == FALSE)
				{
				if(temp->isExtern == TRUE)
					unsign += ARE_E;
				else
					unsign += ARE_R;
				code[codeIndex].USintToBeTranslatedToBinary = unsign;
				}
			}
		}
	}
return temp;
}
