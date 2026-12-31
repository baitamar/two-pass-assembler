#include "general.h"
#include "firstPass.h"

codeLine* firstPass(char fileBase[], char **input[], codeLine data[], codeLine code[], int *numSpaceSegments, int *numCSVsegments, int *numStrSegments, int *ICF, int *DCF, reserved *headFixed, reserved *headNonFixed, int *error)
{
/* Declarations */
int processBreak = FALSE, loopBreak = FALSE, IC = 0, DC = 0, lineCount = 0, relevantSegment, memAllocIC = CODLINE_SIZE_JUMPS, memAllocDC = CODLINE_SIZE_JUMPS, firstPassError, lineLen, i;
char AmFileName[FILE_NAME_LEN], line[MAXLINE];
FILE *fPtrAm;
reserved *tempFixed = NULL, *label;
short  regNum = DUMMY;
/* Open the .AM file for read the code input */
strcpy(AmFileName, fileBase);
strcat(AmFileName, DOT_AM);
fPtrAm = fopen(AmFileName,READ_MODE);
/** Processing input code lines **/
/* General processing */
while (fgets(line,MAXLINE,fPtrAm) != NULL)	
	{
	firstPassError = FALSE;
	if(IC >= memAllocIC - MAX_CODE_LINES_PER_INPUT_LINE)
		code = arrayMemoryAllocation(&memAllocIC, code, &firstPassError);
	if(DC >= memAllocDC - MAX_DATA_LINES_PER_INPUT_LINE)
		data = arrayMemoryAllocation(&memAllocDC, data, &firstPassError);
	lineCount++;
	lineLen = strlen(line);
	processBreak = isLineACommentLine(line);	/* comment line line should be ignored, other for line counting */
	if(firstPassError == FALSE && processBreak == FALSE)
		processBreak = isInputLineEmpty(line);		/* empty line line should be ignored, other for line counting */
	if(firstPassError == FALSE && processBreak == FALSE)
		{
		firstPassError = islineTooLong(line, lineLen);
		if(firstPassError == TRUE)
			printf(ERROR_7,lineCount);
		}
	if(firstPassError == FALSE && processBreak == FALSE)
		firstPassError = lineParsing(input, line, lineCount, numSpaceSegments, numCSVsegments, numStrSegments, headFixed, &relevantSegment, TRUE);
	if((relevantSegment == SECOND_SEGMENT) && (firstPassError == FALSE) && (processBreak == FALSE))	/* if there is a label, process it. If an error will be 													raised in the course of processing, the label will not be 														stored */
		{		
		headNonFixed = labelHandling(relevantSegment, input, headFixed, headNonFixed, LABEL, lineCount, &firstPassError);
		label = headNonFixed;
		loopBreak = FALSE;					
		while(loopBreak == FALSE && label != NULL)
			{
			if(strcmp(label->name, input[FIRST_SEGMENT][FIRST_SEGMENT]) == 0)
				loopBreak = TRUE;
			if(loopBreak == FALSE)
				label = label->next;	/* if there where no errors in processing the label, loopBreak == TRUE && variable label points to the 								label in nonFixed list. However, if the label was not processed, variable label points to the last object 								in nonFixed list, and loopBreak == FALSE */
			}
		}
	if(firstPassError == FALSE && processBreak == FALSE)
		tempFixed = fetchCommandOrGuidance(headFixed, relevantSegment, input);	/* returns a fixed object which its name is space[relevantSegment] or NULL 												if non fount in fixed list */
	if(loopBreak == TRUE && tempFixed == NULL)	/* only if processing label succeded, if the inputted command or guidance 								(input[FIRST_SEGMENT][relevantSegment]) was not found in fixed list, raise an error */
		{
		printf(ERROR_9, lineCount);
		firstPassError = TRUE;		
		}	
	if((tempFixed != NULL) && (tempFixed->type == COMMAND) && (firstPassError == FALSE) && (processBreak == FALSE))	/* command was found */
		firstPassError = processCommand(&IC, relevantSegment, label, tempFixed, headFixed, code, numCSVsegments, lineCount, &regNum, input, 			line);		
	else if((tempFixed != NULL) && (tempFixed->type == GUIDANCE) && (firstPassError == FALSE) && (processBreak == FALSE)) /* line was identified as guidance */
		firstPassError = processGuidance(tempFixed, headNonFixed, label, relevantSegment, input, numCSVsegments, numStrSegments, &DC, data, lineCount);
	numSegmentsCleaner(numSpaceSegments, numCSVsegments, numStrSegments, input);
	if(*error == FALSE && firstPassError == TRUE)	/* if any error was found, raise errorFlag (in main). However, locally in firstPass, error variable will be 								reset to FALSE, to allow processing of further line inputs */
		*error = TRUE;
	}
/* Merge two codeLines array into one, into code, so data's codeLines will come after it */
memAllocIC = memAllocIC + memAllocDC;
code = arrayMemoryAllocation(&memAllocIC, code, &firstPassError);	 /*allocete memory to code array in the combined size of both data and code arrays */
for(i = 0; i < DC; i++)
	codeLineCopier(data[i], code, IC+i);
free(data);
/* wrapping up first pass */
*ICF = IC;
*DCF = DC;
fclose(fPtrAm);
return code;
}


/* A static function which allocates additional memory to a codeLine array when current allocation is too low. The function returns a pointer to the reallocated array, where callee function should reassign array to the array returned by this function */
static codeLine* arrayMemoryAllocation(int *memCounter, codeLine array[], int *error)
{
int newStart;
codeLine *temp = NULL;
newStart = *memCounter + 1;
*memCounter += CODLINE_SIZE_JUMPS;
temp = realloc(array, *memCounter * sizeof(codeLine));
if(temp == NULL)
	{
	free(array);                
	*error = TRUE;
	printf(ERROR_20);
	exit(EXIT_FAILURE);
	}
else
	{
	initializeCodeLineArray(temp, newStart, *memCounter);	
	array = temp;	
	}
return array;
}


/* A static function which process code lines which were identified as commands. If code line has label, its completing the label's details, then it starts creating a binary representation for the code line */
static int processCommand(int *IC, short relevantSegment, reserved *label, reserved *tempFixed, reserved *headFixed, codeLine code[], int *numCSVsegments, int lineCount, short *regNum, char **input[], char line[])
{
int commandProcessError = FALSE;
if(relevantSegment == SECOND_SEGMENT)	/* if inputted line has a label, complete label's details in nonFixed list accordingly */
	codeLabelCompletion(label, IC);
codeCommandMaskAndAREhandling(*IC, tempFixed, code, lineCount, line);
commandProcessError = argumentsNumErrorIdentifier(tempFixed->operands, *numCSVsegments, lineCount);	/* checks for error in case number of given arguments is 														different than the required number */
if(commandProcessError == FALSE)
	{
	commandProcessError = codeBinaryCompletion(tempFixed, headFixed, IC, code, input, regNum, lineCount);
	++*IC;
	}
return commandProcessError;
}


/* A static function which handls labels, if there are any. Firstly, it uses another function, labelValidity, to check if the string is used as a label indeed follows the rules for label names. If it checks, it creates a nonFixed object for it, then sorting the list. It returns the newly sorted head */
static reserved * labelHandling(short relevantSegment, char **input[], reserved *headFixed, reserved *headNonFixed, short type, int lineCount, int *error)
{
int len = strlen(input[FIRST_SEGMENT][FIRST_SEGMENT]) - 1;
reserved *temp = NULL;
*error = labelValidity(input[FIRST_SEGMENT][FIRST_SEGMENT], headFixed, lineCount); /* checks label's validity */
if(*error == FALSE)
	{
	*error = isInputLineEmpty(input[FIRST_SEGMENT][SECOND_SEGMENT]);	/* checks the edge case where a label is defined in front of a non-command/guidance 											(or a whole empty), which raises an error */
	if(*error == TRUE)
		printf(ERROR_27, lineCount);
	}
if(*error == FALSE)	/* if valid, store it in nonFixed list. temp is pointing to the list object */
	{
	input[FIRST_SEGMENT][FIRST_SEGMENT][len] = ASCII_VALUE_OF_NULL_CHAR;	/* removing the colon from the end of the label's name, to get the net label */
	temp = addingReservedObjectToList(headNonFixed, LABEL, input[FIRST_SEGMENT][FIRST_SEGMENT]);
	temp->isExtern = FALSE;	
	headNonFixed = alphbetically_orgenize_reserved_list(temp, headNonFixed, error, lineCount);
	}
return headNonFixed;
}


/* A static function which locating a string as a fixed object name. The fixed object is returned, if non was located, a NULL object will be returned. Later on, the returned fixed object will used by other functions either to raise an error, or to identify the object as command or guidance, which has a different set of tasks for processing */
static reserved * fetchCommandOrGuidance(reserved *headFixed, short relevantSegment, char **input[])
{
int whileLoopBreak = FALSE;
reserved *temp;
temp = headFixed;
while(temp != NULL && whileLoopBreak == FALSE)	 
	{
	if(strcmp(temp->name, input[FIRST_SEGMENT][relevantSegment]) == 0)
		whileLoopBreak = TRUE;
	if(whileLoopBreak == FALSE)
		temp = temp->next;
	}
return temp;
}


/* A static function which compliments few details for a label's nonFixed object past the label was identified as code or data. This function is being called by the more particular functions codeLabelCompletion or dataLabelCompletion */
static void labelCompletion(reserved *label, int *counter, short codeOrData)
{
label->address = *counter;
if(codeOrData == CODE)
	label->codeOrData = CODE;
else
	label->codeOrData = DATA;
}


/* A static function which compliments few details for a label's nonFixed object past the label was identified as code */
static void codeLabelCompletion(reserved *label, int *IC)
{
labelCompletion(label, IC, CODE);
}


/* A static function which compliments few details for a label's nonFixed object past the label was identified as data */
static void dataLabelCompletion(reserved *label, int *DC)
{
labelCompletion(label, DC, DATA);
}


/* A static function which handls input lines which were identified as guidance (so, either .entry, .extern, .string, or .data). For .entry & .extern, the functions adds it to nonFixed list. For .string & .data, function process it- by using processString & processData functions, accordingly. the function returns TRUE if by it course an error was raised or FALSE otherwise */
static int processGuidance(reserved *tempFixed, reserved *headNonFixed, reserved *label, short relevantSegment, char **input[], int *numCSVsegments, int *numStrSegments, int *DC, codeLine data[], int lineCount)
{
int guidanceProcessingError = FALSE;
reserved *temp;
if(strcmp(tempFixed->name, ".entry") == 0 || strcmp(tempFixed->name, ".extern") == 0) /* if .entry or .external, add to NonFixed list */
	{
	if(relevantSegment == SECOND_SEGMENT)	/* if inputted line has a label, ignore it and print an error comment- which will not be 										registered as an error preventing output files from being delivered */
		printf(ERROR_18,lineCount);
	if(strcmp(tempFixed->name, ".entry") == 0)
		{
		temp = addingReservedObjectToList(headNonFixed, ENTRY, input[FIRST_SEGMENT][relevantSegment + 1]); /* name of the nonFixed object is the 														 label .entry is refering to */				
		headNonFixed = alphbetically_orgenize_reserved_list(temp, headNonFixed, &guidanceProcessingError, lineCount);
		temp->isExtern = FALSE;
		temp->address = DUMMY_ADDRESS;
		}
	else	/* extern */
		{
		temp = addingReservedObjectToList(headNonFixed, EXTERN, input[FIRST_SEGMENT][relevantSegment + 1]);
		headNonFixed = alphbetically_orgenize_reserved_list(temp, headNonFixed, &guidanceProcessingError, lineCount);	/* name of the nonFixed object is 																	the label .extern is refering to */
		temp->isExtern = TRUE;
		temp->address = DUMMY_ADDRESS;
		}
	}
else /* .string or .data */
	{
	if(relevantSegment == SECOND_SEGMENT)	/* if inputted line has a label, compliment its record */
		dataLabelCompletion(label, DC);		
	if(strcmp(tempFixed->name, ".data") == 0)
		guidanceProcessingError = processData(input, numCSVsegments, DC, data, lineCount);
	else	/* tempFixed->name = ".string") */ 
		processString(input, numStrSegments, DC, data);
	++DC;
	}
return guidanceProcessingError;
}


/* A static function which contributes to the final binary code word the part of opcode, funct and ARE. In addition, some general codeLine members are being filled */
static void codeCommandMaskAndAREhandling(int IC, reserved *tempFixed, codeLine code[], int lineCount, char line[])
{
code[IC].signedOrUnsigned = UNSIGNED;
code[IC].USintToBeTranslatedToBinary = code[IC].USintToBeTranslatedToBinary | tempFixed->commandsMask;	/* Adding to the binary code the command mask */ 		
code[IC].USintToBeTranslatedToBinary = code[IC].USintToBeTranslatedToBinary | ARE_A;   /* Adding the binary code the ARE value (always A) */
code[IC].lineCount = lineCount;
strcpy(code[IC].line,line);
}


/* A static function which handls processing the rest of the input line binary representation (= other than opcode, funct, and ARE which are dealt by another function). The function returns FALSE if an error was raised during the process */
static int codeBinaryCompletion(reserved *tempFixed, reserved *headFixed, int *IC, codeLine code[], char **input[], short *regNum, int lineCount)
{
int codeCompletionError = FALSE, tempIC = *IC;
short operandNum = FIRST_SEGMENT, addSys;
if(tempFixed->operands == 0)
	;	 /* for zero-operands-commands, writing the code in binary is done */
else if(tempFixed->operands == 1)
	{
	addSys = identifyAddSys(input, operandNum, headFixed, regNum, &codeCompletionError, lineCount);
	if(codeCompletionError == FALSE)
		codeCompletionError = destOperandHandling(input[SECOND_SEGMENT][operandNum], IC, tempIC, addSys, lineCount, tempFixed, code, *regNum);
	}
else	/* two-operands-commands */
	{
	/* process source operand */
	addSys = identifyAddSys(input, operandNum, headFixed, regNum, &codeCompletionError, lineCount);
	if(codeCompletionError == FALSE)
		codeCompletionError = srcOperandHandling(input[SECOND_SEGMENT][operandNum], IC, tempIC, addSys, lineCount, tempFixed, code, *regNum);
	/* process destination operand */
	if(codeCompletionError == FALSE)
		{
		++operandNum;
		addSys = identifyAddSys(input, operandNum, headFixed, regNum, &codeCompletionError, lineCount);
		if(codeCompletionError == FALSE)
			codeCompletionError = destOperandHandling(input[SECOND_SEGMENT][operandNum], IC, tempIC, addSys, lineCount, tempFixed, code, *regNum);
		}
	}
code[tempIC].isCompletedOnFirstPass = TRUE;	/* main binary code line (in contrast to its operands) is done at that stage */
return codeCompletionError;
}


/* A function which check if a string is a valid label in sense of it: 1) start with a letter 2) being not longer than 31 chars net (without ending colon) 3) hadn't yet been used for any other label or other fixed elements (registers, commands, mcros). The function returns FALSE if the string is a valid label, or TRUE otherwise */
static int labelValidity(char label[], reserved *headFixed, int lineCount)
{
int labelValidityError = FALSE;
char c, newLabel[LABEL_MAX_LEN];
char_arrays_initializing(newLabel, LABEL_MAX_LEN);
c = label[FIRST_SEGMENT];
if(isalpha(c) == 0)	/* first char of label is not a letter */
	labelValidityError = TRUE;
if(labelValidityError == FALSE)
	{
	trim(label, newLabel);
	if(strlen(newLabel) > LABEL_MAX_LEN) /* the label is longer than allowed */
		labelValidityError = TRUE;
	}
if(labelValidityError == TRUE)
	printf(ERROR_8, lineCount);
return labelValidityError;
}


/* A function which identifys which addressing system an operand is using. It return a short with the code of the addressing system */
static short identifyAddSys(char **input[], short operandNum, reserved *headFixed, short *regNum, int *error, int lineCount)
{
int whileLoopBreak;
short addSys;
reserved *tempFixed;
char c;
c = input[SECOND_SEGMENT][operandNum][FIRST_SEGMENT];
if(c == ASCII_VALUE_OF_HASHTAG)
	addSys = IMMEDIATE_ADD_SYS;
else if(c == ASCII_VALUE_OF_AMPERSAND)
	addSys = RELATIVE_ADD_SYS;
else
	{
	tempFixed = headFixed;
	whileLoopBreak = FALSE;
	while(tempFixed != NULL && whileLoopBreak == FALSE)
		{
		if(strcmp(tempFixed->name, input[SECOND_SEGMENT][operandNum]) == 0)
			whileLoopBreak = TRUE;
		if(whileLoopBreak == FALSE)
			tempFixed = tempFixed->next;
		}
	if(tempFixed == NULL)	/* supposed to be a label which is not yet met */
		{
		addSys = DIRECT_ADD_SYS;
		if(isAFormOfARegister(input[SECOND_SEGMENT][operandNum]))	/* an edge case of a wrongly numbered registered (i.e. r8). Since it's wrongly 											numbered, it won't be identified as a register, hence will be identified as a 											not-yet-met-label */
			{
			printf(ERROR_6,lineCount);
			*error = TRUE;
			}
		}
	else if(tempFixed->type == REGISTER)
		{
		addSys = DIRECT_REG_ADD_SYS;
		*regNum = tempFixed-> regNum;
		}
	else if(tempFixed->type == LABEL)	/* a label which was already met */
		addSys = DIRECT_ADD_SYS;
	}
return addSys;
}

/* A function which identifies if the number of operands (stored in CSVinput) for a command is alligned with the number of operands the command requires */
static int argumentsNumErrorIdentifier(int requiredOperands, int inputOperands, int lineCount)
{
int argumentsNumError = FALSE;
if(requiredOperands < inputOperands)
	{
	printf(ERROR_11, lineCount);
	argumentsNumError = TRUE;
	}
else if(requiredOperands > inputOperands)
	{
	printf(ERROR_10, lineCount);
	argumentsNumError = TRUE;			
	}
return argumentsNumError;
}


static int operandHandling(char operand[], int *IC, int tempIC, short addSys, int lineCount, reserved *tempFixed, codeLine code[], short regNum, short type)
{
int addSysError = FALSE, intError = FALSE, operandHandlingError = FALSE, addSysBinCode;
if(type == DESTINATION && tempFixed->add_sys_dest[addSys] == FALSE)	/* is addressing system legal for that type of command for dest operand*/
	{
	printf(ERROR_17, lineCount);
	addSysError = TRUE;
	}
else if(type == SOURCE && tempFixed->add_sys_src[addSys] == FALSE)	/* is addressing system legal for that type of command for src operand */
	{
	printf(ERROR_17, lineCount);
	addSysError = TRUE;
	}
else if(type == DESTINATION)
	{
	addSysBinCode = addSys << SHIFTING_DEST_ADD_SYS_TO_POSITION;
	code[tempIC].USintToBeTranslatedToBinary = code[tempIC].USintToBeTranslatedToBinary | addSysBinCode;
	if(addSys == DIRECT_REG_ADD_SYS)
		{
		processDestRegDirectOperand(regNum, code, tempIC);
		return operandHandlingError;
		}
	}
else	/* type == SOURCE */
	{
	addSysBinCode = addSys << SHIFTING_SRC_ADD_SYS_TO_POSITION;
	code[tempIC].USintToBeTranslatedToBinary = code[tempIC].USintToBeTranslatedToBinary | addSysBinCode;
	if(addSys == DIRECT_REG_ADD_SYS)
		{	
		processSrcRegDirectOperand(regNum, code, tempIC);
		return operandHandlingError;
		}
	}
++*IC;	/* in all addressing systems other than DIRECT_REG_ADD_SYS, which was just been handled, an additional code line is needed */
if(addSys == DIRECT_ADD_SYS || addSys == RELATIVE_ADD_SYS)	/* will be handeled in secondPass. For now, complete as much as possible details */
	{
	code[*IC].isCompletedOnFirstPass = FALSE;	
	strcpy(code[*IC].line, code[tempIC].line);
	code[*IC].lineCount = code[tempIC].lineCount;
	if(addSys == DIRECT_ADD_SYS)
		code[*IC].signedOrUnsigned = UNSIGNED;
	else
		code[*IC].signedOrUnsigned = SIGNED;
	}
else	/* IMMEDIATE_ADD_SYS */
	intError = processImmediateOperand(operand, lineCount, code, *IC);
if(addSysError == TRUE || intError == TRUE)
	operandHandlingError = TRUE;
return operandHandlingError;
}


/* A function which checks the validity of a destination operand in terms of the addressing system it's using against the allowed addressing system for the command. The function returns FALSE if the operand's addressing system is not matching the allowed ones */
static int destOperandHandling(char operand[], int *IC, int tempIC, short addSys, int lineCount, reserved *tempFixed, codeLine code[], short regNum)
{
int operandHandlingError = FALSE;
operandHandlingError = operandHandling(operand, IC, tempIC, addSys, lineCount, tempFixed, code, regNum, DESTINATION);
return operandHandlingError;
}


/* A function which checks the validity of a source operand in terms of the addressing system it's using against the allowed addressing system for the command. The function returns FALSE if the operand's addressing system is not matching the allowed ones */
static int srcOperandHandling(char operand[], int *IC, int tempIC, short addSys, int lineCount, reserved *tempFixed, codeLine code[], short regNum)
{
int operandHandlingError = FALSE;
operandHandlingError = operandHandling(operand, IC, tempIC, addSys, lineCount, tempFixed, code, regNum, SOURCE);
return operandHandlingError;
}


/* A function which recives a char which supposed to hold an integer representation, and checks the validity of the char as such. It returns FALSE if char does not correctly represent an integer */
static int intValidity(char operand[], int lineCount)
{
int intError = FALSE, pointFlag = FALSE, len = strlen(operand), i = 0;
char c;
/* if there are white-space chars at the end, it ignored */
c = operand[len - 1];
while(isspace(c) != 0)
	{
	len--;
	c = operand[len - 1];
	}
c = operand[i];
/* if there are white-space chars at the beggining, it ignored */
while(isspace(c) != 0)
	{
	i++;
	c = operand[i];
	}
while(c != ASCII_VALUE_OF_NULL_CHAR && c != ASCII_VALUE_OF_NEW_LINE && pointFlag == FALSE && intError == FALSE && i < len)
	{
	if(isdigit(c) != 0)
		i++;
	else if(c == ASCII_VALUE_OF_POINT)
		pointFlag = TRUE;
	else
		{
		intError = TRUE;
		return intError;
		}
	c = operand[i];	
	}
if(pointFlag == TRUE && i < len -1)	/* if a period was identified in char, it can still be a legal number, but only if there is nothing after the period, or 						there is nothing after the period other than zeros. So, both of those options are acceptible- and atoi() will translate it 						to the correct number. Any other option will triger an error */
	{
	i++;
	c = operand[i];
	while(c != ASCII_VALUE_OF_NULL_CHAR && intError == FALSE)
		{
		if(c != ASCII_VALUE_OF_0)	
			intError = TRUE;
		i++;
		c = operand[i];
		}
if(intError == TRUE)
	printf(ERROR_13, lineCount);		
	}
return intError;
}


/* A function which process an immediate operand, in terms of creating the additional code line for it. An immediate operand additional code line should 1) be a signed int 2) include ARE_A in the first 3 bits 3) include the given int, which is reperesented in a char, with a leading #, as an integer in the bits following */
static int processImmediateOperand(char operand[], int lineCount, codeLine code[], int IC)
{
char newOperand[SEGMENT_LEN];
int immediateOperand, intError = FALSE;
char_arrays_initializing(newOperand, SEGMENT_LEN);
getRidOfLeadingChar(operand, newOperand);	/* cut leading #, leave only the net number */
intError = intValidity(newOperand, lineCount);
if(intError == FALSE)
	immediateOperand = atoi(newOperand);
if(immediateOperand > MAX_INT_FOR_SIGNED_21_BITS || immediateOperand < MIN_INT_FOR_SIGNED_21_BITS)
	{
	printf(ERROR_22, lineCount);
	intError = TRUE;	
	}
if(intError == FALSE)
	{
	immediateOperand = immediateOperand << NUM_ARE_BITS;
	code[IC].SintToBeTranslatedToBinary = code[IC].SintToBeTranslatedToBinary | immediateOperand;
	code[IC].SintToBeTranslatedToBinary = code[IC].SintToBeTranslatedToBinary | ARE_A;
	code[IC].isCompletedOnFirstPass = TRUE;
	code[IC].signedOrUnsigned = SIGNED;
	}
return intError;
}


/* A function which process a destination register direct operand. Processing it means to update the main code line with the register number in the correct position of the binary code. The function calls a more generic version of it, processRegDirectOperand to achive this goal */
static void processDestRegDirectOperand(short regNum, codeLine code[], int tempIC)
{
processRegDirectOperand(regNum, code, tempIC, DESTINATION);
}


/* A function which process a source register direct operand. Processing it means to update the main code line with the register number in the correct position of the binary code. The function calls a more generic version of it, processRegDirectOperand to achive this goal */
static void processSrcRegDirectOperand(short regNum, codeLine code[], int tempIC)
{
processRegDirectOperand(regNum, code, tempIC, SOURCE);
}


/* A function which process a source register direct operand. Processing it means to update the main code line with the register number in the correct position of the binary code. The function is being called by two particular versions for it, one designated for source operands, while the other is designated to destonation operands */
static void processRegDirectOperand(short regNum, codeLine code[], int tempIC, short type)
{
unsigned int RegBinCode;
if(type == SOURCE)
	RegBinCode = regNum << SHIFTING_SRC_REG_TO_POSITION;
else
	RegBinCode = regNum << SHIFTING_DEST_REG_TO_POSITION;
code[tempIC].USintToBeTranslatedToBinary = code[tempIC].USintToBeTranslatedToBinary | RegBinCode;
code[tempIC].isCompletedOnFirstPass = TRUE;
}


static int processData(char **input[], int *numCSVsegments, int *DC, codeLine data[], int lineCount)
{
int dataError = FALSE, i;
signed int num;
for(i = 0; i < *numCSVsegments; i++)
	{
	dataError = intValidity(input[SECOND_SEGMENT][i], lineCount);
	if(dataError == FALSE)
		num = atoi(input[SECOND_SEGMENT][i]);
	else
		printf(ERROR_14, lineCount);
	if((dataError == FALSE) && ((num > MAX_INT_FOR_SIGNED_24_BITS) || (num < MIN_INT_FOR_SIGNED_24_BITS)))	/* number excedes 24 bits (for sign number) */
		{
		dataError = TRUE;
		printf(ERROR_28, lineCount);
		}
	if(dataError == FALSE)
		{
		data[*DC].SintToBeTranslatedToBinary = num;
		data[*DC].signedOrUnsigned = SIGNED;
		data[*DC].isCompletedOnFirstPass = TRUE;
		}
	++*DC;		
	}
return dataError;
}

static void processString(char **input[], int *numStrSegments, int *DC, codeLine data[])
{
int len = strlen(input[THIRD_SEGMENT][FIRST_SEGMENT]), i;
char c;
for(i = 0; i < len; i++)
	{
	c = input[THIRD_SEGMENT][FIRST_SEGMENT][i];
	data[*DC].USintToBeTranslatedToBinary = c;
	data[*DC].signedOrUnsigned = UNSIGNED;
	data[*DC].isCompletedOnFirstPass = TRUE;
	++*DC;
	}
data[*DC].USintToBeTranslatedToBinary = ASCII_VALUE_OF_NULL_CHAR;
data[*DC].signedOrUnsigned = UNSIGNED;
data[*DC].isCompletedOnFirstPass = TRUE;
++*DC;
}

/* A static functoin which aims to identify if a given string is in a form of a register (i.e. r8), and returns TRUE of FALSE accordingly. the function is being used during the run of the identifyAddSys function, and supposed to identify a certain edge case */
static int isAFormOfARegister(char operand[])
{
char newOperand[SEGMENT_LEN], c;
int len, nonDigitFlag = FALSE, i;
c = operand[FIRST_SEGMENT];
if(c == ASCII_VALUE_OF_r)
	{
	getRidOfLeadingChar(operand, newOperand);	/* cut leading r */
	len = strlen(newOperand);
	for(i = SECOND_SEGMENT; i < len; i++)
		{
		c = operand[i];
		if(c == ASCII_VALUE_OF_NULL_CHAR || c < 0)
			continue;
		else if(isspace(c) != 0)
			continue;
		else if(isdigit(c) == 0)
			nonDigitFlag = TRUE;
		}
	return !nonDigitFlag;
	}
else
	return FALSE;
}


/* A statatic function which copies one codeLine entry to another, by accessing the destination codeLine array */
static void codeLineCopier(codeLine src, codeLine dest[], int destIndex)
{
if(src.line != NULL)
	{
	dest[destIndex].line = (char *) malloc(MAXLINE * sizeof(char));
	strcpy(dest[destIndex].line, src.line);
	}
dest[destIndex].USintToBeTranslatedToBinary = src.USintToBeTranslatedToBinary;
dest[destIndex].SintToBeTranslatedToBinary = src.SintToBeTranslatedToBinary;
dest[destIndex].signedOrUnsigned = src.signedOrUnsigned;
dest[destIndex].isCompletedOnFirstPass = src.isCompletedOnFirstPass;
dest[destIndex].lineCount = src.lineCount;
}
