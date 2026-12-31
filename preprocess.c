#include "general.h"
#include "preprocess.h"

/*** The aim of this section is to process input .am file(s) to .as files, where mcros were "translated" ***/
int preprocess(char fileBase[], FILE *fPtrOrig, char suffix[], char **input[], reserved *headNonFixed,  reserved *headFixed, int *numSpaceSegments, int *numCSVsegments, int *numStrSegments)
{
/* Declerations */
char AmFileName[FILE_NAME_LEN], line[MAXLINE], *accomulatingReplacement = NULL, manualOverrideNewLine[MAXLINE + 1], *tempchar = NULL, c;
FILE *fPtrAm;
int lineCount = 0, lineParsingError = FALSE, firstMcroCommandError = FALSE, secondMcroCommandError = FALSE, nameError = FALSE, mcroFlag = FALSE, allocError = FALSE, commentFlag = FALSE, tooLongFlag = FALSE, relevantSegment,  accomulatingReplacementLen = 0, currentMemAlloc = MAXLINE * TIMES_THREE, lineLen, i;
reserved *temp = NULL;
/* Create AM file */
strcpy(AmFileName, fileBase);
strcat(AmFileName, DOT_AM);
fPtrAm = fopen(AmFileName,APPEND_MODE);
/* Processing original code lines for mcros handeling */
accomulatingReplacement = realloc(accomulatingReplacement, currentMemAlloc * sizeof(char));
char_arrays_initializing(accomulatingReplacement, MAXLINE * TIMES_THREE);
while (fgets(line,MAXLINE,fPtrOrig) != NULL)
	{	
	lineCount++;
	commentFlag = FALSE;
	if(isLineACommentLine(line))
		{
		fputs(line, fPtrAm);	/* if comment, copy line as is, and raise commentFlag */
		commentFlag = TRUE;
		}
	if(commentFlag == FALSE && tooLongFlag == FALSE)	/* regarding tooLongFlag, see comment at the end of the while loop, in line 118 */
	{	
		lineParsingError = lineParsing(input, line, lineCount, numSpaceSegments, numCSVsegments, numStrSegments, headFixed, &relevantSegment, FALSE);	
		if (mcroFlag == FALSE && isRelevantSpaceSegmentReserved(input[FIRST_SEGMENT][relevantSegment], headFixed) != NULL)	/* segment to be examine 																		shows in reservedFixed 																		list. Copy line to .AM file 																		*/
			{
			if(strpbrk(NEW_LINE, line) == NULL)	/* If new_line char is not in line, it means line is longer than the allowed 80 chars. An error 								will be raised in first pass. For preprocess, a new_line char will be manually added, so next line 									will be parssed correctly in first pass */
				{
				char_arrays_initializing(manualOverrideNewLine, MAXLINE + 1);
				strcat(manualOverrideNewLine, line);
				strcat(manualOverrideNewLine, NEW_LINE);
				fputs(manualOverrideNewLine, fPtrAm);
				}
			else
				fputs(line, fPtrAm);
			}
		else if (mcroFlag == FALSE && isRelevantSegmentMcroOperand(input[FIRST_SEGMENT][relevantSegment]) == TRUE)	/* hitting mcro command. If no 																	error shows, turn on mcro flag and 																	start process the mcro. erros from 																	having two mcros with the same name 																	will be raise by the function 																alphbetically_orgenize_reserved_list */
			{
			mcroFlag = TRUE;
			if((input[FIRST_SEGMENT][relevantSegment + 2][FIRST_SEGMENT] != ASCII_VALUE_OF_NULL_CHAR) 				||			(input[SECOND_SEGMENT][FIRST_SEGMENT][FIRST_SEGMENT] != ASCII_VALUE_OF_NULL_CHAR))	
			/* if the first char in	SpcaeInput 2 segments after mcro command or the first char in first segment of CSVinput are anything but NULL char, 				then they are junk chars alongwith the mcro command. Flag it as an error, but keep procesing the line as normal. Otherwise, the program 			will fail later on when running a full set of commands */
				{			
				printf(ERROR_4,lineCount);
				firstMcroCommandError = TRUE;
				temp = addingReservedObjectToList(headNonFixed, MCRO, input[FIRST_SEGMENT][relevantSegment + 1]);
				headNonFixed = alphbetically_orgenize_reserved_list(temp, headNonFixed, &nameError, lineCount);
				}
			else	/* start process the mcro by creating a NonFixed object for the mcro*/
				{
				temp = addingReservedObjectToList(headNonFixed, MCRO, input[FIRST_SEGMENT][relevantSegment + 1]);
				headNonFixed = alphbetically_orgenize_reserved_list(temp, headNonFixed, &nameError, lineCount);
				}
			}
		else if(mcroFlag == TRUE && isEndOfMcro(input[FIRST_SEGMENT][relevantSegment]) == FALSE)	/* in mcro recording, but before the end of it. 														Record line to accomulatingReplacement char array. 															If needed, increase the size of 														accomulatingReplacement */
			{
			for(i=0; i<strlen(line); i++)
				{
				c = line[i];
				accomulatingReplacement[accomulatingReplacementLen] = c;
				accomulatingReplacementLen++;
				if(accomulatingReplacementLen + TINY_RESERVE >=  currentMemAlloc)
					{
					tempchar = realloc(accomulatingReplacement, currentMemAlloc * TIMES_TWO * sizeof(char));
					if(tempchar == NULL)
						{            
						allocError = TRUE;
						printf(ERROR_20);
						exit(EXIT_FAILURE);
						}
					else
						{
						currentMemAlloc = currentMemAlloc * TIMES_TWO;
						char_arrays_initializing(&tempchar[accomulatingReplacementLen], currentMemAlloc - 							accomulatingReplacementLen);
						accomulatingReplacement = tempchar;	
						}
					}
				}		
			} 
		else if(mcroFlag == TRUE && isEndOfMcro(input[FIRST_SEGMENT][relevantSegment]) == TRUE)	/* hitting end of mcro. Stop recording and turn off mcro 														flag again */
			{
			mcroFlag = FALSE;
			accomulatingReplacementLen = 0;
			if((input[FIRST_SEGMENT][relevantSegment + 1][FIRST_SEGMENT] != ASCII_VALUE_OF_NULL_CHAR) || (input[SECOND_SEGMENT][FIRST_SEGMENT][FIRST_SEGMENT] 	!= ASCII_VALUE_OF_NULL_CHAR))	/* if the first char in SpcaeInput one segment after mcro command or the first char in first segment of 							CSVinput are anything but null char, then there are junk chars alongwith the mcro command */
				{			
				printf(ERROR_4,lineCount);
				secondMcroCommandError = TRUE;
				}
			else
				{
				temp->replacement = (char *) calloc(strlen(accomulatingReplacement), sizeof(char));
				strcpy(temp->replacement, accomulatingReplacement);
				}
			char_arrays_initializing(accomulatingReplacement, MAXLINE * TIMES_THREE);
			} 
		else if(mcroFlag == FALSE && isRelevantSpaceSegmentReserved(input[FIRST_SEGMENT][relevantSegment], headNonFixed) != NULL)
		/* Hitting mcro name, which needs to be deployed, unless an earlier error was detacted */	
			{
			temp = isRelevantSpaceSegmentReserved(input[FIRST_SEGMENT][relevantSegment], headNonFixed);
			if(temp->type == MCRO)	 /*segment to be examine shows in nonFixed list AND of type mcro. Therefore, it needs to be deployed */
				{
				if(firstMcroCommandError != TRUE && secondMcroCommandError != TRUE && nameError != TRUE)
					fputs(temp->replacement, fPtrAm);
				}
			else	/* at preprocess there aren't suppose to be any other types of objects in NonFixed list (other than a dummy), but as a precaution, 					if there is such do to a mistake, it should be handled the same as other segments which shows in reservedFixed list, that is to 				copy line to .AM file */
				fputs(line, fPtrAm);
			}
		else
			fputs(line, fPtrAm);	/* all other options- copy line as it to .am file. other possible errors will be identified during first pass */
		numSegmentsCleaner(numSpaceSegments, numCSVsegments, numStrSegments, input);
		}
	lineLen = strlen(line);
	if(tooLongFlag == FALSE)	/* if line excedes the allowed length, in order to disregard the remaining of the line, at the end of proccesing the line, 						check if ot is too long, and if it is, flag it. That way, it will be possible to disregard it, as tooLongFlag is a cretiria 						for processing a line. Also, lineCount is being reduced by one, as the remining part of the line will increase it by one no 						matter what, so to keep the count correct, this adjusment is needed */
		tooLongFlag = islineTooLong(line, lineLen);
	else
		{
		tooLongFlag = FALSE;
		lineCount--;
		}
	}
fclose(fPtrAm);
if (lineParsingError == TRUE || firstMcroCommandError == TRUE || secondMcroCommandError == TRUE || nameError == TRUE || allocError == TRUE)
/* if at least one of the possible errors is TRUE, delete the .AM file created and return TRUE, which signals an error */
	{
	remove(AmFileName);
	return TRUE;
	}
return FALSE;
}


/* A function which checks if the first code argument past the label (if there is one) is a mcro. If it is, it returns TRUE, otherwise FALSE */
static int isRelevantSegmentMcroOperand(char relevantSegment[])
{
int mcroFlag = FALSE;
if(strcmp(relevantSegment,MACRO) == 0)
	mcroFlag = TRUE;
return mcroFlag;
}


/* A function which checks, once a mcro was detacted, if the original code line indicates termination of the said mcro. If it is, it returns TRUE, otherwise FALSE  */
static int isEndOfMcro(char segment[])
{
int mcroEndFlag = FALSE;
if(strcmp(segment,MCRO_END) == 0)
	mcroEndFlag = TRUE;
return mcroEndFlag;
}
