#include "general.h"

static int lineParsingCommaDeliminated(char *CSVinput[], char shortLine[], int CSVinputSegment, int *numCSVsegments);
static int fixStringSegments(char **input[], int *numSpaceSegments, int *numCSVsegments, char line[], int lineCount);
static void lineParsingSpaceInputAndCSVInputEquilibrating(int relevantSegment, char *spaceInput[], char *CSVinput[], int *numSpaceSegments, int *numCSVsegments);
static int lineParsingSpaceDeliminated(char *spaceInput[], char line[], char shortLine[],int *numSpaceSegments);
static void reserved_list_swap(reserved *a, reserved *b);


/* a function which initializing char arrays with '\0' (NULL char) all along */
void char_arrays_initializing(char array[], int len)
{
int i;
for (i = 0; i<len; i++)
	array[i] = ASCII_VALUE_OF_NULL_CHAR;
}


/* A function which copies the end of a string char based on a given point to another char */
void shortenStrings(char line[], char shortLine[], int startingPoint, int endPoint)
{
int i = startingPoint;
while (line[i] != ASCII_VALUE_OF_NULL_CHAR && line[i] != ASCII_VALUE_OF_NEW_LINE && i < endPoint)
	{
	shortLine[i-startingPoint] = line[i];
	i++;
	}
}


/* A function which compares a name, given by relevantSegment, to names of reserved objects names */
reserved * isRelevantSpaceSegmentReserved(char relevantSegment[], reserved *head)
{
int breakFlag = FALSE, endOfListFlag = FALSE;
reserved *temp;
temp = head;
while(breakFlag == FALSE && endOfListFlag == FALSE && temp != NULL)
	{
	if(strcmp(temp->name, relevantSegment) == 0)
		breakFlag = TRUE;
	if(breakFlag == FALSE && temp->next != NULL)
		temp = temp->next;
	else
		endOfListFlag = TRUE;
	}
if (breakFlag == FALSE)
	return NULL;
return temp;
}


/* A function which checks if the first word in a command line (= input[0][0]) is a label. It returns TRUE if it is, or FALSE otherwise */
int isFirstSpaceDeliminatedSegmentALabel(char **input[])
{
int labelFlag = FALSE, firstSpaceDeliminatedSegmentLen;
char c;
firstSpaceDeliminatedSegmentLen = strlen(input[FIRST_SEGMENT][FIRST_SEGMENT]);
c = input[FIRST_SEGMENT][FIRST_SEGMENT][firstSpaceDeliminatedSegmentLen];	/* jump to the end of word in input[0][0] */
while(c == ASCII_VALUE_OF_NEW_LINE || (isspace(c) != 0) || c == ASCII_VALUE_OF_NULL_CHAR)	/* if last char is a whitespace, go back one char */
	{
	firstSpaceDeliminatedSegmentLen--;
	c = input[FIRST_SEGMENT][FIRST_SEGMENT][firstSpaceDeliminatedSegmentLen];
	}
if(c ==	ASCII_VALUE_OF_COLON)	/* if the last non-whitespace char is colon, mark as label */
	labelFlag = TRUE;
return labelFlag;
}

/* A function which breaks up char arrays into words, either deliminated by spaces, or deliminated by commas. The function uses other functions defined above: lineParsingSpaceDeliminated, isRelevantSpaceSegmentReserved, lineParsingSpaceInputAndCSVInputEquilibrating, and lineParsingCommaDeliminated */
int lineParsing(char **input[], char line[], int lineCount, int *numSpaceSegments, int *numCSVsegments, int *numStrSegments, reserved * headFixed, int *relevantSegment, int runStrFix)
{
char shortLine[MAXLINE];
int errorFlag = FALSE, consecutiveCommasError = FALSE, strSyntexError = FALSE, commaFlag = FALSE, lessThanTwoOperandsCommandFlag = FALSE, dataFlag = FALSE;
*numSpaceSegments = 0;
*numCSVsegments = 0;
*numStrSegments = 0;
lineParsingSpaceDeliminated(input[FIRST_SEGMENT], line, shortLine, numSpaceSegments);
if(isFirstSpaceDeliminatedSegmentALabel(input) == FALSE)	 /* if first segment is a label, examine the second segment */
	*relevantSegment = FIRST_SEGMENT;
else
	*relevantSegment = SECOND_SEGMENT;
if(strpbrk(line, DELIMINATOR_COMMA) != NULL)
	commaFlag = TRUE;
if(((isRelevantSpaceSegmentReserved(input[FIRST_SEGMENT][*relevantSegment], headFixed) != NULL) && (isRelevantSpaceSegmentReserved(input[FIRST_SEGMENT][*relevantSegment], headFixed)->type == COMMAND) && (isRelevantSpaceSegmentReserved(input[FIRST_SEGMENT][*relevantSegment], headFixed)->operands != 2)))
	lessThanTwoOperandsCommandFlag = TRUE;
if((isRelevantSpaceSegmentReserved(input[FIRST_SEGMENT][*relevantSegment], headFixed) != NULL) && (isRelevantSpaceSegmentReserved(input[FIRST_SEGMENT][*relevantSegment], headFixed)->type == GUIDANCE) && strcmp(isRelevantSpaceSegmentReserved(input[FIRST_SEGMENT][*relevantSegment], headFixed)->name,".data") == 0)
	dataFlag = TRUE;
/* Only when either there is an occurrence of a comma in line, or when the command is not a 2-operands-command (which means it might have- possibly wrongly- a single, non-comma deliminated segment), or where the input line is of type .data (and it had only a single argument, otherwise first criteria would have picked it up in anyhow), run the function to equilibrate Space and CSV input arrays. The function has ability to check if equilibirating is actually needed */
if(commaFlag == TRUE || lessThanTwoOperandsCommandFlag == TRUE || dataFlag == TRUE)
	lineParsingSpaceInputAndCSVInputEquilibrating(*relevantSegment, input[FIRST_SEGMENT], input[SECOND_SEGMENT], numSpaceSegments, numCSVsegments);
consecutiveCommasError = lineParsingCommaDeliminated(input[SECOND_SEGMENT], shortLine, SECOND_SEGMENT, numCSVsegments);
if (consecutiveCommasError == TRUE)
	printf(ERROR_3,lineCount);
if((runStrFix == TRUE) && (isRelevantSpaceSegmentReserved(input[FIRST_SEGMENT][*relevantSegment], headFixed) != NULL) && ((isRelevantSpaceSegmentReserved(input[FIRST_SEGMENT][*relevantSegment], headFixed)->type == GUIDANCE) && (strcmp(isRelevantSpaceSegmentReserved(input[FIRST_SEGMENT][*relevantSegment], headFixed)->name, ".string") == 0)))	/* Only when run-this-section-operand is TRUE and 															the input line is of .string, run it, in order to 															re-parse string input. If by coincidence the string 															contains consecutive commas, it's not an error. 														reset segments counters */
	{
	strSyntexError = fixStringSegments(input, numSpaceSegments, numCSVsegments, line, lineCount);
	consecutiveCommasError = FALSE;
	*numStrSegments = 1;
	}
if(consecutiveCommasError == TRUE || strSyntexError == TRUE)
	errorFlag = TRUE;
return errorFlag;
}


/* A function which breaks up chars arrays to words, if they are deliminated by spaces. The different words are stored in spaceInput Array (that is, in input[0]) */
static int lineParsingSpaceDeliminated(char *spaceInput[], char line[], char shortLine[],int *numSpaceSegments)
{
int segmentCounter = -1, lineCharCounter = 0, deliminatorFlag = FALSE;
char c = line[lineCharCounter];
while((c != ASCII_VALUE_OF_NULL_CHAR) && (c != ASCII_VALUE_OF_COMMA))
	{
	if ((deliminatorFlag == FALSE) && (isspace(c) != 0))	/* new space deliminator encountered */
		{
		deliminatorFlag = TRUE;
		lineCharCounter++;
		c = line[lineCharCounter];
		}
	else if((deliminatorFlag == TRUE) && (isspace(c) != 0)) 	/* space deliminator area continues */
		{
		lineCharCounter++;
		c = line[lineCharCounter];
		}
	else if(deliminatorFlag == TRUE)	/*first non-deliminator char encountered. Char to be copied to appropriate SpaceInput[spaceInputCounter] */
		{
		deliminatorFlag = FALSE;
		++*numSpaceSegments;
		segmentCounter = 0;
		spaceInput[*numSpaceSegments][segmentCounter] = c;
		lineCharCounter++;
		c = line[lineCharCounter];
		}
	else if(deliminatorFlag == FALSE)	/* string to copy continues */
		{
		segmentCounter++;
		spaceInput[*numSpaceSegments][segmentCounter] = c;
		lineCharCounter++;
		c = line[lineCharCounter];
		}
	}
char_arrays_initializing(shortLine, MAXLINE);
shortenStrings(line, shortLine, lineCharCounter, strlen(line));
++*numSpaceSegments;
return *numSpaceSegments;
}


/* A function which breaks up chars arrays to words, if they are deliminated by commas. The different words are stored in CSVinput Array (that is, in input[1]) */
static int lineParsingCommaDeliminated(char *CSVinput[], char shortLine[], int CSVinputSegment, int *numCSVsegments)
{
int lineCharCounter = 0, segmentCounter = -1, deliminatorFlag = FALSE, consecutiveCommasFlag = FALSE;
char c  = shortLine[lineCharCounter];
while((c != ASCII_VALUE_OF_NULL_CHAR))
	{
	if ((deliminatorFlag == FALSE) && (c == ASCII_VALUE_OF_COMMA))	/* new comma deliminator encountered  */
		{
		deliminatorFlag = TRUE;
		lineCharCounter++;
		c = shortLine[lineCharCounter];
		}
	else if((deliminatorFlag == TRUE) && (isspace(c) != 0)) 	/* deliminator area continues with space(s)*/
		{
		lineCharCounter++;
		c = shortLine[lineCharCounter];
		}
	else if((deliminatorFlag == TRUE) && (c == ASCII_VALUE_OF_COMMA)) 	/* a second consecutive comma was hit*/
		{
		lineCharCounter++;
		c = shortLine[lineCharCounter];
		consecutiveCommasFlag = TRUE;
		}
	else if(deliminatorFlag == TRUE)	/* first non-deliminator char encountered. Char to be copied to appropriate CSVinput[numCSVsegments] */
		{
		deliminatorFlag = FALSE;
		++*numCSVsegments;
		segmentCounter = 0;
		CSVinput[*numCSVsegments + ARRAY_ADJUSTMENT][segmentCounter] = c;
		lineCharCounter++;
		c = shortLine[lineCharCounter];
		}
	else if(deliminatorFlag == FALSE)	/* string to copy continues */
		{
		segmentCounter++;
		CSVinput[*numCSVsegments + ARRAY_ADJUSTMENT][segmentCounter] = c;
		lineCharCounter++;
		c = shortLine[lineCharCounter];
		}
	}
return consecutiveCommasFlag;
}


/* A function which equilibrates between spaceInput and CSVinput, by taking the last cell in spaceInput and move it to CSVinput. The rational is that technically, spaceInput stops when it hits the first comma. However, essentially, this first comma is already seperating between the first pair of comma seperated segments */
static void lineParsingSpaceInputAndCSVInputEquilibrating(int relevantSegment, char *spaceInput[], char *CSVinput[], int *numSpaceSegments, int *numCSVsegments)
{
if((strcmp(spaceInput[relevantSegment], ".data") != 0) && (*numSpaceSegments + ARRAY_ADJUSTMENT == relevantSegment))
	return;
strcpy(CSVinput[*numCSVsegments], spaceInput[*numSpaceSegments + ARRAY_ADJUSTMENT]);
char_arrays_initializing(spaceInput[*numSpaceSegments + ARRAY_ADJUSTMENT], SEGMENT_LEN);
--*numSpaceSegments;
++*numCSVsegments;
}


/* A function which trims the end of a char array- as much white-space there is there, plus one non-white-space char */
void trim(char string[], char *destination)
{
int endChar = strlen(string) + ARRAY_ADJUSTMENT;
char c = string[endChar];
while(isspace(c) != 0)
	{
	endChar--;
	c = string[endChar];
	}
shortenStrings(string, destination, FIRST_SEGMENT, endChar);
}


/* A function which parse strings in a different logic than other parsing. While the general logic of parsing input lines based on spaces & commas delimination, a string may contain any number of spaces & commas in any order. Therefore, once a .string guidance is identified, parsing of the string is redone- based on the fact that .string syntex includes a single argument- as string between two quations marks. So, the function completely diregard the normal parsing outcome, and instead will again go over input line, copied the full string between quations marks to string (input[2][0]), double-checks the syntex, erase other input segment normal parsing was populating, and reset segment counters */
static int fixStringSegments(char **input[], int *numSpaceSegments, int *numCSVsegments, char line[], int lineCount)
{
int strSyntexError = FALSE, firstQuationMark, lastQuationMark, i;
char newLine[MAXLINE], *ptrFirst = strchr(line, ASCII_VALUE_OF_QUATIOAN_MARKS), *ptrLast;
if(strpbrk(line, DELIMINATOR_QUATION_MARKS) == NULL)	/* there are no quation marks at all. Raise an error */
	{
	printf(ERROR_15, lineCount);
	strSyntexError = TRUE;
	return strSyntexError;
	}
else
	{
	firstQuationMark = ptrFirst - line;	
	shortenStrings(line, newLine, firstQuationMark + 1, strlen(line));	/* cut line prefix all until (and including) first quation marks to newLine*/
	if(strpbrk(newLine, DELIMINATOR_QUATION_MARKS) == NULL)	/* there is no quation marks past the first one. Raise an error */
		{
		printf(ERROR_15, lineCount);
		strSyntexError = TRUE;
		return strSyntexError;
		}
	char_arrays_initializing(line, MAXLINE);
	strcpy(line, newLine);	/* copy shorten newLine to line */
	char_arrays_initializing(newLine, MAXLINE);
	ptrLast = strrchr(line, ASCII_VALUE_OF_QUATIOAN_MARKS);
	lastQuationMark = ptrLast - line;
	shortenStrings(line, newLine, FIRST_SEGMENT, lastQuationMark);	/* cut line sufix all until (and including) last quation marks to newLine*/
	}
if(strpbrk(newLine, DELIMINATOR_QUATION_MARKS) != NULL)	/* there is an additional quation marks in string. Raise an error */
	{
	printf(ERROR_16, lineCount);
	strSyntexError = TRUE;
	return strSyntexError;
	}
char_arrays_initializing(input[THIRD_SEGMENT][FIRST_SEGMENT], MAXLINE);
strcpy(input[THIRD_SEGMENT][FIRST_SEGMENT], newLine);
for(i = 0; i < *numCSVsegments; i++)
	char_arrays_initializing(input[SECOND_SEGMENT][i], SEGMENT_LEN);
*numCSVsegments = 0;
return strSyntexError;
}


/* A function which adds a reserved object to reserve list. the function returns the newly created reserved object */
reserved* addingReservedObjectToList(reserved *head, short type, char *name)
{
int len = strlen(name), i;
char c;
reserved *temp1, *temp2;
temp2 = (reserved *) malloc(sizeof(reserved));
temp1 = head;
while(temp1->next != NULL)
	temp1 = temp1->next;
temp1->next = temp2;
temp2->next = NULL;
temp2->previous = temp1;
temp2->name = (char *) calloc(SEGMENT_LEN,sizeof(char));
for(i=0; i<len; i++)
	{
	c = name[i];	
	temp2->name[i] = c;
	}
temp2->type = type;
temp2->codeOrData = DEFAULT1;
return temp2;
}


/* A function which prints a given integer in binaric format of 24 bits */
void printingIntInBinary(int num, int powerOfTwo[])
{
short i;
int binaryTranslation[WORD_LEN];
for(i = 0; i < WORD_LEN; i++) 
	{
	if(num >= powerOfTwo[i])
		{
		binaryTranslation[i] = TRUE;
		num -= powerOfTwo[i];
		}
	else
		binaryTranslation[i] = FALSE;
	}
printf("%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d", binaryTranslation[0], binaryTranslation[1], binaryTranslation[2], binaryTranslation[3], binaryTranslation[4], binaryTranslation[5], binaryTranslation[6], binaryTranslation[7], binaryTranslation[8], binaryTranslation[9], binaryTranslation[10], binaryTranslation[11], binaryTranslation[12], binaryTranslation[13], binaryTranslation[14], binaryTranslation[15], binaryTranslation[16], binaryTranslation[17], binaryTranslation[18], binaryTranslation[19], binaryTranslation[20], binaryTranslation[21], binaryTranslation[22], binaryTranslation[23]);
}


/* A function which recieves a string and cut from it the first char. It is useful for elements in the original code, which sintex determins it will be followed by a prefix char */
void getRidOfLeadingChar(char *original, char *destination)
{
int i = 1;
shortenStrings(original, destination, i, strlen(original));
}


/* A function which recieves a head of a reserved list and frees all the memory for all the list's reserved objects */
void freeReservedList(reserved *head)
{
reserved *temp;
while(head != NULL)
	{
	temp = head;
	head = head->next;
	free(temp);
	}
}


unsigned int calculateCommandMask(int opcode, int funct)
{
unsigned int mask = 0;
opcode = opcode << SHIFTING_OPCODE_TO_POSITION;
mask = mask | opcode;
funct = funct << NUM_ARE_BITS;	/* jump to position across the ARE bits */
mask = mask | funct;
return mask;
}


/* A function which iterates over the 3 input segments (space, csv, & stringHolder). In each of those arrays, it iterates over it per the number of populated segments, and send it to be cleaned with the help of yet another function, char_arrays_initializing */
void numSegmentsCleaner(int *numSpaceSegments, int *numCSVsegments, int *numStrSegments, char **input[])
{
int i;
	for(i = 0; i<SPACE_SEPERETED_SEGMENTS_NUM; i++)
		char_arrays_initializing(input[FIRST_SEGMENT][i],SEGMENT_LEN);
	for(i = 0; i<CSV_SEGMENTS_NUM; i++)
		char_arrays_initializing(input[SECOND_SEGMENT][i],SEGMENT_LEN);
	for(i = 0; i<STR_NUM; i++)
		char_arrays_initializing(input[THIRD_SEGMENT][i],MAXLINE);
*numSpaceSegments = 0;
*numCSVsegments = 0;
*numStrSegments = 0;
}


/* A function which reset the head of a reserved list by calling any object from the list. It will return the correct head, and callee function needs to re-assign head to the returning value. the function alphbetically_orgenize_reserved_list is using this function */
reserved* reset_reserved_list_head(reserved *temp)
{
while(temp->previous != NULL)
	temp = temp->previous;
return temp;
}


/* A function which receives a reserved object pointer, which is supposed to be the last one added to the list, and a pointer to the head of the list, and pushs the added reserved to its correct place alphbetically- assuming the list was sorted before. Then, the function corrects, if needed, the pointer to the head. The function returns a reserved object, which is the head, and calee function should assigned returnd head to the head it's using. The function is using another static function, reserved_list_swap, for accomplish the sorting. In addtion, the function will raise an error if a reserved object will meet already existing identical reserved object */
reserved* alphbetically_orgenize_reserved_list(reserved *temp, reserved *head, int *error, int lineCount)
{
int swapBreak = FALSE;
while (temp->previous != NULL && swapBreak == FALSE)
	{	
	if (strcmp(temp->name, temp->previous->name) < 0)
		reserved_list_swap(temp->previous, temp);
	else if	((strcmp(temp->name, temp->previous->name) == 0) && (temp->type < temp->previous->type))      /* if objects names are identical, sort it by type */
		{
		if((temp->type == EXTERN && temp->previous->type == ENTRY) || (temp->type == ENTRY && temp->previous->type == EXTERN))	/* It's not allowed to use 																		the same label for both 																	entries and externs. If 																	this is the case (before 																		or after the swap), raise 																		an error*/
			{
			*error = TRUE;
			printf(ERROR_26,lineCount);
			swapBreak = TRUE;
			}
		if(swapBreak == FALSE)
			reserved_list_swap(temp->previous, temp);
		}
	else if ((strcmp(temp->name, temp->previous->name) == 0) && (temp->type == temp->previous->type))	/* if type is also identical, then:*/
		{
		if(temp->type == MCRO)	/* two mcros can't have the same name. if there are two mcros with the same name, raise an error */
			{
			*error = TRUE;
			printf(ERROR_5,lineCount);
			swapBreak = TRUE;
			}
 		else if(temp->type == LABEL)	/* two labels can't have the same name. if there are two labels with the same name, raise an error */
			{
			*error = TRUE;
			printf(ERROR_19,lineCount);
			swapBreak = TRUE;
			}
 		else if(temp->type == ENTRY)	/* two entries with the same name. It doesn't have a negative impact (or any impact), so ignore */
			{
			continue;
			}		
		else if((temp->type == EXTERN) && (temp->address < temp->previous->address))	/* for externs, sort by addresses */
			reserved_list_swap(temp->previous, temp);
		}
	else
		swapBreak = TRUE;
	}
head = reset_reserved_list_head(head);
return head;
}

/* A function which receives two adjacent reserved object, where object a was before b. The function swaps the order of the two, so after swapping, a will be after b */
static void reserved_list_swap(reserved *a, reserved *b)
{
reserved *temp;
if(b->next != NULL)
	{
	temp = b->next;
	temp->previous = a;
	}
temp = a->previous;
if(temp != NULL)
	temp->next = b;
a->next = b->next;
a->previous = b;
b->previous = temp;
b->next = a;
}


/* A function which checks if a given string is an empty one- meaning it contains nothing at all or nothing but white-spaces. It returns TRUE if string is empty and FALSE otherwise*/
int isInputLineEmpty(char line[])
{
int i = 0, isNotEmpty = FALSE;
char c = line[i];
while(c != ASCII_VALUE_OF_NULL_CHAR && isNotEmpty == FALSE)
	{
	if(isspace(c) == 0)
		isNotEmpty = TRUE;
	i++;
	c = line[i];
	}
return !isNotEmpty;
}


/* A function which checks if a given line is a comment line, which means it starts with a semicolon. The function returns TRUE if it is a comment line or FALSE otherwise */
int isLineACommentLine(char line[])
{
int whileLoopBreak1 = FALSE;
	if(line[FIRST_SEGMENT] == ASCII_VALUE_OF_SEMICOLON)			
		whileLoopBreak1 = TRUE;
return whileLoopBreak1;
}


/* A function which initialize a codeLine array */
void initializeCodeLineArray(codeLine array[], int from, int currentSize)
{
int i;
for(i = from; i < currentSize; i++)
	{
	
	array[i].USintToBeTranslatedToBinary = 0;
	array[i].SintToBeTranslatedToBinary = 0;
	array[i].signedOrUnsigned = DEFAULT2;
	array[i].isCompletedOnFirstPass = FALSE;
	array[i].line = (char *) malloc(MAXLINE * sizeof(char));
	char_arrays_initializing(array[i].line, MAXLINE);
	}
}


/* A function which creates and initialize reserved list for nonFixed. That is, to hold mcros and labels which only lives during processing a specific file */
void initiating_reserved_non_fixed_words_list(reserved *headNonFixed)
{
/* Populating dummy headNonFixed with content: */
headNonFixed->next = NULL;
headNonFixed->previous = NULL;
headNonFixed->name = "__dummy";
headNonFixed->operands = -1;
headNonFixed-> type = DUMMY_TYPE;
}


/* A function which checks if a given line is too long, which means it's longer than the allowed 81 chars. Since the length of the char array line is defined as 81 chars, this functions in practice checks if in those 81 chars there is the new-line char. If there isn't , it means the line hadn't ended in those 81 chars, which makes it an error */
int islineTooLong(char line[], int len)
{
int error = FALSE;
	if((len >= MAXLINE -1) && (strpbrk(NEW_LINE, line) == NULL))	/* If new_line char is not in line, it means line is longer than the allowed 80 chars */
		error = TRUE;
return error;
}
