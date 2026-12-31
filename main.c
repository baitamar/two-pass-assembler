#include "general.h"
#include "generalFuncs.h"

/*
This code is an assignment "The Project" in the course "Systems Coding Laboratory". The assignment is to create an assembler of an imaginary hardware, per a detailed spec, in C language.

The file structure is as follows: there are 3 main parts for the assembler: the preprocess, the first pass and the second pass. On top of those three, I added an initiation phase as a fourth main part. Each of the four stages has its own C file and a H file, both with the same name. In addition, there are the generalFuncs C & H files, which contain functions which are useful in more than one stage. However, the generalFuncs files are only accessible to main, and for another C file to access it, it is defined in their own H file as an external. There is also a "General" H file, which serves all C files.

In terms of "data structures", I created three of those. One is Input (hereafter input). It's not a self-made struct, rather it's an array of char arrays, intendent to hold the parsed input line, using one of the key functions lineParsing. The second is the multipurpose Reserved linked list (hereafter reserved), which is intendent to hold symbols of all kinds. Hence, it has members to allow recording all types of symbols attributions, which also means at for every object, many if the members are irrelevant. There are two instances of reserved list: one is fixed, and the other is nonFixed. fixed list holds all the commands, guidances, and registers which were all given in the assignment specs. Furthermore, when completing processing a file, nonFixed list, that is the symbols which were defined in that file (labels, mcros, entries, externs), are not needed, and in fact will be wrong, to keep for processing another file; while the fixed list is needed to be created only once per running the program, and to be kept along processing different files. Third data structure is the CodeLine (hereafter codeLine) array, which is meant to hold processed input lines, one array entry per one output .ob file line. There are two instances of the codeLine, code & data, which are intendent for the code part & the data part, accordingly. Please note that when returning from firstPass function, the two instances are merged into one.

In terms of dynamic data allocation, for reserved lists, memory is allocated whenever a new object needs to be created. For codeLine, an arbitrary low amount of memory is allocated for both arrays to start with, and it is being increased as much as needed. Similarly, for mcro recording, a small arbitrary amount of memory is being allocated for the char array which holds the mcro's content, and it is being increased as needed.

In terms of documentation, functions' activity, arguments, relations with callee etc. are all being explained in a header comment along with the function, not in H files. Additional comments may be found in the function itself, elaborating its action, or in H files, elaborating why a certain constance was defined was it was.
*/

int main(int argc, char *argv[])
{
/** Declarations **/
int numSpaceSegments, numCSVsegments, numStrSegments, errorFlag, powerOfTwo[WORD_LEN], ICF = 0, DCF = 0, i;
/* file/s name/s */
char fileBase[FILE_NAME_LEN], currentFile[FILE_NAME_LEN];
/* input line segments holders*/
char **input[NUM_SEGMENTS_TYPES], *CSVinput[CSV_SEGMENTS_NUM], *spaceInput[SPACE_SEPERETED_SEGMENTS_NUM], *stringHolder[STR_NUM], string[MAXLINE], firstSpaceSegment[SEGMENT_LEN], secondSpaceSegment[SEGMENT_LEN], thirdSpaceSegment[SEGMENT_LEN], forthSpaceSegment[SEGMENT_LEN],firstCSVSegment[SEGMENT_LEN], secondCSVSegment[SEGMENT_LEN], thirdCSVSegment[SEGMENT_LEN], forthCSVSegment[SEGMENT_LEN], fifthCSVSegment[SEGMENT_LEN], sixthCSVSegment[SEGMENT_LEN], seventhCSVSegment[SEGMENT_LEN], eighthCSVSegment[SEGMENT_LEN], ninthCSVSegment[SEGMENT_LEN], tenthCSVSegment[SEGMENT_LEN], eleventhCSVSegment[SEGMENT_LEN], twelfthCSVSegment[SEGMENT_LEN], thirteenthCSVSegment[SEGMENT_LEN], fourteenthCSVSegment[SEGMENT_LEN], fifthteenthCSVSegment[SEGMENT_LEN], sixteenthCSVSegment[SEGMENT_LEN], seventeenthCSVSegment[SEGMENT_LEN], eighteenthCSVSegment[SEGMENT_LEN], nineteenthCSVSegment[SEGMENT_LEN], twentiethCSVSegment[SEGMENT_LEN], twentyFirstCSVSegment[SEGMENT_LEN], twentySecondCSVSegment[SEGMENT_LEN], twentyThirdCSVSegment[SEGMENT_LEN], twentyFourthCSVSegment[SEGMENT_LEN], twentyFifthCSVSegment[SEGMENT_LEN], twentySixthCSVSegment[SEGMENT_LEN], twentySeventhCSVSegment[SEGMENT_LEN], twentyEighthCSVSegment[SEGMENT_LEN], twentyNinthCSVSegment[SEGMENT_LEN], thirtiethCSVSegment[SEGMENT_LEN], thirtiethFirstCSVSegment[SEGMENT_LEN], thirtiethSecondCSVSegment[SEGMENT_LEN], thirtiethThirdCSVSegment[SEGMENT_LEN], thirtiethFourthCSVSegment[SEGMENT_LEN], thirtiethFifthCSVSegment[SEGMENT_LEN], thirtiethSixthCSVSegment[SEGMENT_LEN], thirtiethSeventhCSVSegment[SEGMENT_LEN];
FILE *fPtr;
reserved *headFixed = NULL, *headNonFixed = NULL;
codeLine *data, *code;
/** substantial code **/
/* Allocate memory to reserved objects */
headNonFixed = (reserved *) malloc(sizeof(reserved));
headFixed = (reserved *) malloc(sizeof(reserved));
/* Allocate memory to codeLine arrays */
data = malloc(CODLINE_SIZE_JUMPS * sizeof(codeLine));
code = malloc(CODLINE_SIZE_JUMPS * sizeof(codeLine));
/* Handle possible edge case error- no file name was given as an argument */
if(argc == 1)
	{
	printf(ERROR_1);
	return DUMMY;	/* end the program */
	}
/* Initiating */
initiating(argc, headNonFixed, headFixed, input, CSVinput, spaceInput, stringHolder, string, firstSpaceSegment, secondSpaceSegment, thirdSpaceSegment, forthSpaceSegment, firstCSVSegment, secondCSVSegment, thirdCSVSegment, forthCSVSegment, fifthCSVSegment, sixthCSVSegment, seventhCSVSegment, eighthCSVSegment, ninthCSVSegment, tenthCSVSegment, eleventhCSVSegment, twelfthCSVSegment, thirteenthCSVSegment, fourteenthCSVSegment, fifthteenthCSVSegment, sixteenthCSVSegment, seventeenthCSVSegment, eighteenthCSVSegment, nineteenthCSVSegment, twentiethCSVSegment, twentyFirstCSVSegment, twentySecondCSVSegment, twentyThirdCSVSegment, twentyFourthCSVSegment, twentyFifthCSVSegment, twentySixthCSVSegment, twentySeventhCSVSegment, twentyEighthCSVSegment, twentyNinthCSVSegment, thirtiethCSVSegment, thirtiethFirstCSVSegment, thirtiethSecondCSVSegment, thirtiethThirdCSVSegment, thirtiethFourthCSVSegment, thirtiethFifthCSVSegment, thirtiethSixthCSVSegment, thirtiethSeventhCSVSegment, powerOfTwo, code, data);
/* Process each given file seperatly */
for(i = 1; i < argc; i++)
	{
	/* Store file name and create an .as version of it */
	strcpy(fileBase, argv[i]);
	strcpy(currentFile, argv[i]);
	strcat(currentFile,DOT_AS);
	/* Handle possible edge case error- a given file name is fault */
	if(fopen(currentFile,READ_MODE) == NULL)
		printf(ERROR_2,argv[i]);
	else	/*Past the possible edge cases above, run a squance of the main processes for each file: preprocess, firstPass, secondPass as long as no error have 			raised */
		{
		errorFlag = FALSE;
		fPtr = fopen(currentFile,READ_MODE);
		errorFlag = preprocess(fileBase, fPtr, DOT_AM, input, headNonFixed, headFixed, &numSpaceSegments, &numCSVsegments, &numStrSegments);
		if(errorFlag == FALSE)
			{
			code = firstPass(fileBase, input, data, code, &numSpaceSegments, &numCSVsegments, &numStrSegments, &ICF, &DCF, headFixed, 				headNonFixed, &errorFlag);
			secondPass(fileBase, input, code, ICF, DCF, headFixed, headNonFixed, &numSpaceSegments, &numCSVsegments, &numStrSegments, &errorFlag);
			}		
		fclose(fPtr);
		}
	/* Free the reserved list nonFixed and code array, which are no longer needed */
	freeReservedList(headNonFixed);
	free(code);
	/* recreate an initiaized nonFixed list, ahead of processing another file */
	if(i < argc - 1)
		{
		headNonFixed = (reserved *) malloc(sizeof(reserved));
		initiating_reserved_non_fixed_words_list(headNonFixed);
		data = malloc(CODLINE_SIZE_JUMPS * sizeof(codeLine));
		initializeCodeLineArray(data, FIRST_SEGMENT, CODLINE_SIZE_JUMPS);
		code = malloc(CODLINE_SIZE_JUMPS * sizeof(codeLine));
		initializeCodeLineArray(code, FIRST_SEGMENT, CODLINE_SIZE_JUMPS);
		}
	}
/* Free the reserved list fixed, which is no longer needed */
freeReservedList(headFixed);
return DUMMY;
}
