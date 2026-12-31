/* in generalfuncs.c */
int lineParsing(char **input[], char line[], int lineCount, int *numSpaceSegments, int *numCSVsegments, int *numStrSegments, reserved * headFixed, int *relevantSegment, int runStrFix);
int lineParsingSpaceDeliminated(char *spaceInput[], char line[], char shortLine[],int *numSpaceSegments);
void char_arrays_initializing(char array[], int len);
void shortenStrings(char line[], char shortLine[], int starting_point, int end_point);
reserved* addingReservedObjectToList(reserved *head, short type, char *name);
void printingIntInBinary(int num, int powerOfTwo[]);
reserved * isRelevantSpaceSegmentReserved(char relevantSegment[], reserved *head);
void getRidOfLeadingChar(char *original, char *destination);
void freeReservedList(reserved *head);
int isFirstSpaceDeliminatedSegmentALabel(char **input[]);
int calculateCommandMask(int opcode, int funct);
void numSegmentsCleaner(int *numSpaceSegments, int *numCSVsegments, int *numStrSegments, char **input[]);
void trim(char string[], char *destination);
reserved* alphbetically_orgenize_reserved_list(reserved *temp, reserved *head, int *error, int lineCount);
int isInputLineEmpty(char line[]);
reserved* reset_reserved_list_head(reserved *temp);
int isLineACommentLine(char line[]);
int islineTooLong(char line[], int len);
/* in initiating.c */
void initiating(int argc, reserved *headNonFixed, reserved *headFixed, char **input[], char *CSVinput[], char *spaceInput[], char *stringHoldr[], char *string, char firstSpaceSegment[], char secondSpaceSegment[], char thirdSpaceSegment[], char forthSpaceSegment[], char firstCSVSegment[], char secondCSVSegment[], char thirdCSVSegment[], char forthCSVSegment[], char fifthCSVSegment[], char sixthCSVSegment[], char seventhCSVSegment[], char eighthCSVSegment[], char ninthCSVSegment[], char tenthCSVSegment[], char eleventhCSVSegment[], char twelfthCSVSegment[], char thirteenthCSVSegment[], char fourteenthCSVSegment[], char fifthteenthCSVSegment[], char sixteenthCSVSegment[], char seventeenthCSVSegment[], char eighteenthCSVSegment[], char nineteenthCSVSegment[], char twentiethCSVSegment[],  char twentyFirstCSVSegment[], char twentySecondCSVSegment[], char twentyThirdCSVSegment[], char twentyFourthCSVSegment[], char twentyFifthCSVSegment[], char twentySixthCSVSegment[], char twentySeventhCSVSegment[], char twentyEighthCSVSegment[], char twentyNinthCSVSegment[], char thirtiethCSVSegment[], char thirtiethFirstCSVSegment[], char thirtiethSecondCSVSegment[], char thirtiethThirdCSVSegment[], char thirtiethFourthCSVSegment[], char thirtiethFifthCSVSegment[], char thirtiethSixthCSVSegment[], char thirtiethSeventhCSVSegment[], int poerOfTwo[], codeLine data[], codeLine code[]);
void initiating_reserved_non_fixed_words_list(reserved *headNonFixed);
void initializeCodeLineArray(codeLine array[], int from, int currentSize);
/* in preprocess.c */
int preprocess(char fileBase[], FILE *fPtrOrig, char suffix[], char **input[], reserved *headNonFixed, reserved *headFixed, int *numSpaceSegments, int *numCSVsegments, int *numStrSegments);
/* in firstPass */
codeLine* firstPass(char fileBase[], char **input[], codeLine data[], codeLine code[], int *numSpaceSegments, int *numCSVsegments, int *numStrSegments, int *ICF, int *DCF, reserved *headFixed, reserved *headNonFixed, int *error);
/* in secondPass */
void secondPass(char fileBase[], char **input[], codeLine code[], int instructionCounter, int dataCounter, reserved *headFixed, reserved *headNonFixed, int *numSpaceSegments, int *numCSVsegments, int *numStrSegments, int *firstPassErrorFlag);

