#include "general.h"
#include "initiating.h"

/*** The aim of this section is to create or initiate various varibales and data structures which will be needed in the course of the program run ***/
void initiating(int argc, reserved *headNonFixed, reserved *headFixed, char **input[], char *CSVinput[], char *spaceInput[], char *stringHolder[], char string[], char firstSpaceSegment[], char secondSpaceSegment[], char thirdSpaceSegment[], char forthSpaceSegment[], char firstCSVSegment[], char secondCSVSegment[], char thirdCSVSegment[], char forthCSVSegment[], char fifthCSVSegment[], char sixthCSVSegment[], char seventhCSVSegment[], char eighthCSVSegment[], char ninthCSVSegment[], char tenthCSVSegment[], char eleventhCSVSegment[], char twelfthCSVSegment[], char thirteenthCSVSegment[], char fourteenthCSVSegment[], char fifthteenthCSVSegment[], char sixteenthCSVSegment[], char seventeenthCSVSegment[], char eighteenthCSVSegment[], char nineteenthCSVSegment[], char twentiethCSVSegment[],  char twentyFirstCSVSegment[], char twentySecondCSVSegment[], char twentyThirdCSVSegment[], char twentyFourthCSVSegment[], char twentyFifthCSVSegment[], char twentySixthCSVSegment[], char twentySeventhCSVSegment[], char twentyEighthCSVSegment[], char twentyNinthCSVSegment[], char thirtiethCSVSegment[], char thirtiethFirstCSVSegment[], char thirtiethSecondCSVSegment[], char thirtiethThirdCSVSegment[], char thirtiethFourthCSVSegment[], char thirtiethFifthCSVSegment[], char thirtiethSixthCSVSegment[], char thirtiethSeventhCSVSegment[], int powerOfTwo[], codeLine data[], codeLine code[])
{
initiating_input_array(input, CSVinput, spaceInput, stringHolder, string, firstSpaceSegment, secondSpaceSegment, thirdSpaceSegment, forthSpaceSegment, firstCSVSegment, secondCSVSegment, thirdCSVSegment, forthCSVSegment, fifthCSVSegment, sixthCSVSegment, seventhCSVSegment, eighthCSVSegment, ninthCSVSegment, tenthCSVSegment, eleventhCSVSegment, twelfthCSVSegment, thirteenthCSVSegment, fourteenthCSVSegment, fifthteenthCSVSegment, sixteenthCSVSegment, seventeenthCSVSegment, eighteenthCSVSegment, nineteenthCSVSegment, twentiethCSVSegment, twentyFirstCSVSegment, twentySecondCSVSegment, twentyThirdCSVSegment, twentyFourthCSVSegment, twentyFifthCSVSegment, twentySixthCSVSegment, twentySeventhCSVSegment, twentyEighthCSVSegment, twentyNinthCSVSegment, thirtiethCSVSegment, thirtiethFirstCSVSegment, thirtiethSecondCSVSegment, thirtiethThirdCSVSegment, thirtiethFourthCSVSegment, thirtiethFifthCSVSegment, thirtiethSixthCSVSegment, thirtiethSeventhCSVSegment);
initiating_reserved_fixed_words_list(headFixed);
initiating_reserved_non_fixed_words_list(headNonFixed);
powerOfTwoArray(powerOfTwo);
initiatingCodeLineArrays(data, code, FIRST_SEGMENT, CODLINE_SIZE_JUMPS);
return;
}


/* A function which creates and initialize reserved list for Fixed. That is, to hold the details of commands, guidances, and regiters, which are all needed all along the program is running, and not for processing a specific file */
static void initiating_reserved_fixed_words_list(reserved *headFixed)
{
/** Declarations **/
char *reservedWords[] = {"add","cmp","lea","mov","sub","bne","clr","dec","inc","jmp","jsr","not","prn","red","rts","stop",".string",".data",".entry",".extern","r0","r1","r2","r3","r4","r5","r6","r7"};
int i = 0, j, *legalAddSysDest[ADDRESSING_SYSTEM_NUM], *legalAddSysSrc[ADDRESSING_SYSTEM_NUM];
int opcodes[] = {ADD_OPCODE, CMP_OPCODE, LEA_OPCODE, MOV_OPCODE, SUB_OPCODE, BNE_OPCODE, CLR_OPCODE, DEC_OPCODE, INC_OPCODE, JMP_OPCODE, JSR_OPCODE, NOT_OPCODE, PRN_OPCODE, RED_OPCODE, RTS_OPCODE, STOP_OPCODE}; 
int functs[] = {ADD_FUNCT, CMP_FUNCT, LEA_FUNCT, MOV_FUNCT, SUB_FUNCT, BNE_FUNCT, CLR_FUNCT, DEC_FUNCT, INC_FUNCT, JMP_FUNCT, JSR_FUNCT, NOT_FUNCT, PRN_FUNCT, RED_FUNCT, RTS_FUNCT, STOP_FUNCT};
/* Mapping each command's legal addressing systems */
int firstAddSysDest[] = {ADD_FIRST_ADD_SYS_DEST, CMP_FIRST_ADD_SYS_DEST, LEA_FIRST_ADD_SYS_DEST, MOV_FIRST_ADD_SYS_DEST, SUB_FIRST_ADD_SYS_DEST, BNE_FIRST_ADD_SYS_DEST, CLR_FIRST_ADD_SYS_DEST, DEC_FIRST_ADD_SYS_DEST, INC_FIRST_ADD_SYS_DEST, JMP_FIRST_ADD_SYS_DEST, JSR_FIRST_ADD_SYS_DEST, NOT_FIRST_ADD_SYS_DEST, PRN_FIRST_ADD_SYS_DEST, RED_FIRST_ADD_SYS_DEST, RTS_FIRST_ADD_SYS_DEST, STOP_FIRST_ADD_SYS_DEST};
int secondAddSysDest[] = {ADD_SECOND_ADD_SYS_DEST, CMP_SECOND_ADD_SYS_DEST, LEA_SECOND_ADD_SYS_DEST, MOV_SECOND_ADD_SYS_DEST, SUB_SECOND_ADD_SYS_DEST, BNE_SECOND_ADD_SYS_DEST, CLR_SECOND_ADD_SYS_DEST, DEC_SECOND_ADD_SYS_DEST, INC_SECOND_ADD_SYS_DEST, JMP_SECOND_ADD_SYS_DEST, JSR_SECOND_ADD_SYS_DEST, NOT_SECOND_ADD_SYS_DEST, PRN_SECOND_ADD_SYS_DEST, RED_SECOND_ADD_SYS_DEST, RTS_SECOND_ADD_SYS_DEST, STOP_SECOND_ADD_SYS_DEST};
int thirdAddSysDest[] = {ADD_THIRD_ADD_SYS_DEST, CMP_THIRD_ADD_SYS_DEST, LEA_THIRD_ADD_SYS_DEST, MOV_THIRD_ADD_SYS_DEST, SUB_THIRD_ADD_SYS_DEST, BNE_THIRD_ADD_SYS_DEST, CLR_THIRD_ADD_SYS_DEST, DEC_THIRD_ADD_SYS_DEST, INC_THIRD_ADD_SYS_DEST, JMP_THIRD_ADD_SYS_DEST, JSR_THIRD_ADD_SYS_DEST, NOT_THIRD_ADD_SYS_DEST, PRN_THIRD_ADD_SYS_DEST, RED_THIRD_ADD_SYS_DEST, RTS_THIRD_ADD_SYS_DEST, STOP_THIRD_ADD_SYS_DEST};
int fourthAddSysDest[] = {ADD_FOURTH_ADD_SYS_DEST, CMP_FOURTH_ADD_SYS_DEST, LEA_FOURTH_ADD_SYS_DEST, MOV_FOURTH_ADD_SYS_DEST, SUB_FOURTH_ADD_SYS_DEST, BNE_FOURTH_ADD_SYS_DEST, CLR_FOURTH_ADD_SYS_DEST, DEC_FOURTH_ADD_SYS_DEST, INC_FOURTH_ADD_SYS_DEST, JMP_FOURTH_ADD_SYS_DEST, JSR_FOURTH_ADD_SYS_DEST, NOT_FOURTH_ADD_SYS_DEST, PRN_FOURTH_ADD_SYS_DEST, RED_FOURTH_ADD_SYS_DEST, RTS_FOURTH_ADD_SYS_DEST, STOP_FOURTH_ADD_SYS_DEST};
int firstAddSysSrc[] = {ADD_FIRST_ADD_SYS_SRC, CMP_FIRST_ADD_SYS_SRC, LEA_FIRST_ADD_SYS_SRC, MOV_FIRST_ADD_SYS_SRC, SUB_FIRST_ADD_SYS_SRC, BNE_FIRST_ADD_SYS_SRC, CLR_FIRST_ADD_SYS_SRC, DEC_FIRST_ADD_SYS_SRC, INC_FIRST_ADD_SYS_SRC, JMP_FIRST_ADD_SYS_SRC, JSR_FIRST_ADD_SYS_SRC, NOT_FIRST_ADD_SYS_SRC, PRN_FIRST_ADD_SYS_SRC, RED_FIRST_ADD_SYS_SRC, RTS_FIRST_ADD_SYS_SRC, STOP_FIRST_ADD_SYS_SRC};
int secondAddSysSrc[] = {ADD_SECOND_ADD_SYS_SRC, CMP_SECOND_ADD_SYS_SRC, LEA_SECOND_ADD_SYS_SRC, MOV_SECOND_ADD_SYS_SRC, SUB_SECOND_ADD_SYS_SRC, BNE_SECOND_ADD_SYS_SRC, CLR_SECOND_ADD_SYS_SRC, DEC_SECOND_ADD_SYS_SRC, INC_SECOND_ADD_SYS_SRC, JMP_SECOND_ADD_SYS_SRC, JSR_SECOND_ADD_SYS_SRC, NOT_SECOND_ADD_SYS_SRC, PRN_SECOND_ADD_SYS_SRC, RED_SECOND_ADD_SYS_SRC, RTS_SECOND_ADD_SYS_SRC, STOP_SECOND_ADD_SYS_SRC};
int thirdAddSysSrc[] = {ADD_THIRD_ADD_SYS_SRC, CMP_THIRD_ADD_SYS_SRC, LEA_THIRD_ADD_SYS_SRC, MOV_THIRD_ADD_SYS_SRC, SUB_THIRD_ADD_SYS_SRC, BNE_THIRD_ADD_SYS_SRC, CLR_THIRD_ADD_SYS_SRC, DEC_THIRD_ADD_SYS_SRC, INC_THIRD_ADD_SYS_SRC, JMP_THIRD_ADD_SYS_SRC, JSR_THIRD_ADD_SYS_SRC, NOT_THIRD_ADD_SYS_SRC, PRN_THIRD_ADD_SYS_SRC, RED_THIRD_ADD_SYS_SRC, RTS_THIRD_ADD_SYS_SRC, STOP_THIRD_ADD_SYS_SRC};
int fourthAddSysSrc[] = {ADD_FOURTH_ADD_SYS_SRC, CMP_FOURTH_ADD_SYS_SRC, LEA_FOURTH_ADD_SYS_SRC, MOV_FOURTH_ADD_SYS_SRC, SUB_FOURTH_ADD_SYS_SRC, BNE_FOURTH_ADD_SYS_SRC, CLR_FOURTH_ADD_SYS_SRC, DEC_FOURTH_ADD_SYS_SRC, INC_FOURTH_ADD_SYS_SRC, JMP_FOURTH_ADD_SYS_SRC, JSR_FOURTH_ADD_SYS_SRC, NOT_FOURTH_ADD_SYS_SRC, PRN_FOURTH_ADD_SYS_SRC, RED_FOURTH_ADD_SYS_SRC, RTS_FOURTH_ADD_SYS_SRC, STOP_FOURTH_ADD_SYS_SRC};
reserved *temp;
/* initiate legal address system arrays */
legalAddSysDest[0] = firstAddSysDest;
legalAddSysDest[1] = secondAddSysDest;
legalAddSysDest[2] = thirdAddSysDest;
legalAddSysDest[3] = fourthAddSysDest;
legalAddSysSrc[0] = firstAddSysSrc;
legalAddSysSrc[1] = secondAddSysSrc;
legalAddSysSrc[2] = thirdAddSysSrc;
legalAddSysSrc[3] = fourthAddSysSrc;
/* Populating headFixed with content: */
headFixed->next = NULL;
headFixed->previous = NULL;
headFixed->name = reservedWords[i];
headFixed->operands = 2;
headFixed-> type = COMMAND;
headFixed->commandsMask = calculateCommandMask(opcodes[i], functs[i]);
for(j = 0; j < ADDRESSING_SYSTEM_NUM; j++)
	{
	headFixed->add_sys_dest[j] = legalAddSysDest[j][i];
	headFixed->add_sys_src[j] = legalAddSysSrc[j][i];
	}
i++;
/* Go over commands with two operands */
for (; i < TWO_OPERANDS_COMMANDS_NUM; i++)	
	{ 
	temp = addingReservedObjectToList(headFixed, COMMAND, reservedWords[i]);
	temp->operands = 2;
	temp->commandsMask = calculateCommandMask(opcodes[i], functs[i]);
	for(j = 0; j < ADDRESSING_SYSTEM_NUM; j++)
		{
		temp->add_sys_dest[j] = legalAddSysDest[j][i];
		temp->add_sys_src[j] = legalAddSysSrc[j][i];
		}
	}
/* Go over commands with one operand */
for (; i<TWO_OPERANDS_COMMANDS_NUM + ONE_OPERAND_COMMANDS_NUM; i++)	
	{ 	
	temp = addingReservedObjectToList(headFixed, COMMAND, reservedWords[i]);
	temp->operands = 1;
	temp->commandsMask = calculateCommandMask(opcodes[i], functs[i]);
	for(j = 0; j < ADDRESSING_SYSTEM_NUM; j++)
		{
		temp->add_sys_dest[j] = legalAddSysDest[j][i];
		temp->add_sys_src[j] = legalAddSysSrc[j][i];
		}
	}
/* Go over commands with zero operands */
for (; i<COMMANDS_NUM; i++)
	{ 
	temp = addingReservedObjectToList(headFixed, COMMAND, reservedWords[i]);
	temp->operands = 0;
	temp->commandsMask = calculateCommandMask(opcodes[i], functs[i]);
	for(j = 0; j < ADDRESSING_SYSTEM_NUM; j++)
		{
		temp->add_sys_dest[j] = legalAddSysDest[j][i];
		temp->add_sys_src[j] = legalAddSysSrc[j][i];
		}
	}
/* Go over guidances */
for(;i<COMMANDS_NUM + GUIDANCES_NUM; i++)	
	temp = addingReservedObjectToList(headFixed, GUIDANCE, reservedWords[i]);
/* Go over registers */
j = 0;
for(;i<COMMANDS_NUM + GUIDANCES_NUM + REGISTERS_NUM; i++)
	{
	temp = addingReservedObjectToList(headFixed, REGISTER, reservedWords[i]);
	temp->regNum = j;
	j++;
	}
}


/* A function which creates and initialize input array and it's sub-parts. Input array is used to store a parsed code line. Input array holds two arrays: spaceInput and CSVinput, each is intended to store (accordingly) the space or the comma deliminated segments of the code line. Then, each of the two arrays is storing a set of char arrays, each of which intended to hold a single segment */
static void initiating_input_array(char **input[], char *CSVinput[], char *spaceInput[], char *stringHolder[], char string[], char firstSpaceSegment[], char secondSpaceSegment[], char thirdSpaceSegment[], char forthSpaceSegment[], char firstCSVSegment[], char secondCSVSegment[], char thirdCSVSegment[], char forthCSVSegment[], char fifthCSVSegment[], char sixthCSVSegment[], char seventhCSVSegment[], char eighthCSVSegment[], char ninthCSVSegment[], char tenthCSVSegment[], char eleventhCSVSegment[], char twelfthCSVSegment[], char thirteenthCSVSegment[], char fourteenthCSVSegment[], char fifthteenthCSVSegment[], char sixteenthCSVSegment[], char seventeenthCSVSegment[], char eighteenthCSVSegment[], char nineteenthCSVSegment[], char twentiethCSVSegment[],  char twentyFirstCSVSegment[], char twentySecondCSVSegment[], char twentyThirdCSVSegment[], char twentyFourthCSVSegment[], char twentyFifthCSVSegment[], char twentySixthCSVSegment[], char twentySeventhCSVSegment[], char twentyEighthCSVSegment[], char twentyNinthCSVSegment[], char thirtiethCSVSegment[], char thirtiethFirstCSVSegment[], char thirtiethSecondCSVSegment[], char thirtiethThirdCSVSegment[], char thirtiethFourthCSVSegment[], char thirtiethFifthCSVSegment[], char thirtiethSixthCSVSegment[], char thirtiethSeventhCSVSegment[])
{
input[FIRST_SEGMENT] = spaceInput;
input[SECOND_SEGMENT] = CSVinput;
input[THIRD_SEGMENT] = stringHolder;
char_arrays_initializing(firstSpaceSegment,SEGMENT_LEN);
char_arrays_initializing(secondSpaceSegment,SEGMENT_LEN);
char_arrays_initializing(thirdSpaceSegment,SEGMENT_LEN);
char_arrays_initializing(forthSpaceSegment,SEGMENT_LEN);		
char_arrays_initializing(firstCSVSegment,SEGMENT_LEN);
char_arrays_initializing(secondCSVSegment,SEGMENT_LEN);
char_arrays_initializing(thirdCSVSegment,SEGMENT_LEN);
char_arrays_initializing(forthCSVSegment,SEGMENT_LEN);
char_arrays_initializing(fifthCSVSegment,SEGMENT_LEN);
char_arrays_initializing(sixthCSVSegment,SEGMENT_LEN);
char_arrays_initializing(seventhCSVSegment,SEGMENT_LEN);
char_arrays_initializing(eighthCSVSegment,SEGMENT_LEN);
char_arrays_initializing(ninthCSVSegment,SEGMENT_LEN);
char_arrays_initializing(tenthCSVSegment,SEGMENT_LEN);
char_arrays_initializing(eleventhCSVSegment,SEGMENT_LEN);
char_arrays_initializing(twelfthCSVSegment,SEGMENT_LEN);
char_arrays_initializing(thirteenthCSVSegment,SEGMENT_LEN);
char_arrays_initializing(fourteenthCSVSegment,SEGMENT_LEN);
char_arrays_initializing(fifthteenthCSVSegment,SEGMENT_LEN);
char_arrays_initializing(sixteenthCSVSegment,SEGMENT_LEN);
char_arrays_initializing(seventeenthCSVSegment,SEGMENT_LEN);
char_arrays_initializing(eighteenthCSVSegment,SEGMENT_LEN);
char_arrays_initializing(nineteenthCSVSegment,SEGMENT_LEN);
char_arrays_initializing(twentiethCSVSegment,SEGMENT_LEN);
char_arrays_initializing(twentyFirstCSVSegment,SEGMENT_LEN);
char_arrays_initializing(twentySecondCSVSegment,SEGMENT_LEN);
char_arrays_initializing(twentyThirdCSVSegment,SEGMENT_LEN);
char_arrays_initializing(twentyFourthCSVSegment,SEGMENT_LEN);
char_arrays_initializing(twentyFifthCSVSegment,SEGMENT_LEN);
char_arrays_initializing(twentySixthCSVSegment,SEGMENT_LEN);
char_arrays_initializing(twentySeventhCSVSegment,SEGMENT_LEN);
char_arrays_initializing(twentyEighthCSVSegment,SEGMENT_LEN);
char_arrays_initializing(twentyNinthCSVSegment,SEGMENT_LEN);
char_arrays_initializing(thirtiethCSVSegment,SEGMENT_LEN);
char_arrays_initializing(thirtiethFirstCSVSegment,SEGMENT_LEN);
char_arrays_initializing(thirtiethSecondCSVSegment,SEGMENT_LEN);
char_arrays_initializing(thirtiethThirdCSVSegment,SEGMENT_LEN);
char_arrays_initializing(thirtiethFourthCSVSegment,SEGMENT_LEN);
char_arrays_initializing(thirtiethFifthCSVSegment,SEGMENT_LEN);
char_arrays_initializing(thirtiethSixthCSVSegment,SEGMENT_LEN);
char_arrays_initializing(thirtiethSeventhCSVSegment,SEGMENT_LEN);
spaceInput[0] = firstSpaceSegment;
spaceInput[1] = secondSpaceSegment;
spaceInput[2] = thirdSpaceSegment;
spaceInput[3] = forthSpaceSegment;
CSVinput[0] = firstCSVSegment;
CSVinput[1] = secondCSVSegment;
CSVinput[2] = thirdCSVSegment;
CSVinput[3] = forthCSVSegment;
CSVinput[4] = fifthCSVSegment;
CSVinput[5] = sixthCSVSegment;
CSVinput[6] = seventhCSVSegment;
CSVinput[7] = eighthCSVSegment;
CSVinput[8] = ninthCSVSegment;
CSVinput[9] = tenthCSVSegment;
CSVinput[10] = eleventhCSVSegment;
CSVinput[11] = twelfthCSVSegment;
CSVinput[12] = thirteenthCSVSegment;
CSVinput[13] = fourteenthCSVSegment;
CSVinput[14] = fifthteenthCSVSegment;
CSVinput[15] = sixteenthCSVSegment;
CSVinput[16] = seventeenthCSVSegment;
CSVinput[17] = eighteenthCSVSegment;
CSVinput[18] = nineteenthCSVSegment;
CSVinput[19] = twentiethCSVSegment;
CSVinput[20] = twentyFirstCSVSegment;
CSVinput[21] = twentySecondCSVSegment;
CSVinput[22] = twentyThirdCSVSegment;
CSVinput[23] = twentyFourthCSVSegment;
CSVinput[24] = twentyFifthCSVSegment;
CSVinput[25] = twentySixthCSVSegment;
CSVinput[26] = twentySeventhCSVSegment;
CSVinput[27] = twentyEighthCSVSegment;
CSVinput[28] = twentyNinthCSVSegment;
CSVinput[29] = thirtiethCSVSegment;
CSVinput[30] = thirtiethFirstCSVSegment;
CSVinput[31] = thirtiethSecondCSVSegment;
CSVinput[32] = thirtiethThirdCSVSegment;
CSVinput[33] = thirtiethFourthCSVSegment;
CSVinput[34] = thirtiethFifthCSVSegment;
CSVinput[35] = thirtiethSixthCSVSegment;
CSVinput[36] = thirtiethSeventhCSVSegment;
stringHolder[0] = string;
}

/* A function which populates the array powerOfTwo with powerOfTwo from 0-23, where 2^0 is in position 23, 2^1 is in position 22, and so forth until 2^23 in position 0. This will later be used in another function, translatingNumToBinary, to transform an integer to a printed binary representation of it */
static void powerOfTwoArray(int *powerOfTwo)
{
int i = WORD_LEN - 1;
powerOfTwo[i] = 1;
i--;
for (;i >= 0; i--)
	{
	powerOfTwo[i] = 2 * powerOfTwo[i + 1];
	}
}


/* A function which initialize the two codeLine arrays, by calling to yet another function, initializeCodeLineArray */
static void initiatingCodeLineArrays(codeLine data[], codeLine code[], int from, int currentSize)
{
initializeCodeLineArray(data, from, currentSize);
initializeCodeLineArray(code, from, currentSize);
return;
}
