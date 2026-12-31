extern void printingIntInBinary(int num, int powerOfTwo[]);
extern int lineParsing(char **input[],char line[], int lineCount, int *numSpaceSegments, int *numCSVsegments, int *numStrSegments, reserved * headFixed, int *relevantSegment, int runStrFix);
extern void shortenStrings(char line[], char shortLine[], int startingPoint, int endPoint);
extern void numSegmentsCleaner(int *numSpaceSegments, int *numCSVsegments, int *numStrSegments, char **input[]);
extern reserved* addingReservedObjectToList(reserved *head, short type, char *name);
extern void trim(char string[], char *destination);
extern void getRidOfLeadingChar(char *original, char *destination);
extern void char_arrays_initializing(char array[], int len);
extern reserved* alphbetically_orgenize_reserved_list(reserved *temp, reserved *head, int *error, int lineCount);
extern int isInputLineEmpty(char line[]);
extern void initializeCodeLineArray(codeLine array[], int from, int currentSize);
extern int isLineACommentLine(char line[]);
extern int islineTooLong(char line[], int len);

static int labelValidity(char label[], reserved *headFixed, int lineCount);
static short identifyAddSys(char **input[], short operandNum, reserved *headFixed, short *regNum, int *error, int lineCount);
static int argumentsNumErrorIdentifier(int requiredOperands, int inputOperands, int lineCount);
static int intValidity(char operand[], int lineCount);
static int processImmediateOperand(char operand[], int lineCount, codeLine code[], int IC);
static void processRegDirectOperand(short regNum, codeLine code[], int tempIC, short type);
static void processDestRegDirectOperand(short regNum, codeLine code[], int tempIC);
static void processSrcRegDirectOperand(short regNum, codeLine code[], int tempIC);
static int operandHandling(char operand[], int *IC, int tempIC, short addSys, int lineCount, reserved *tempFixed, codeLine code[], short regNum, short type);
static int destOperandHandling(char operand[], int *IC, int tempIC, short addSys, int lineCount, reserved *tempFixed, codeLine code[], short regNum);
static int srcOperandHandling(char operand[], int *IC, int tempIC, short addSys, int lineCount, reserved *tempFixed, codeLine code[], short regNum);
static int processData(char **input[], int *numCSVsegments, int *DC, codeLine data[], int lineCount);
static void processString(char **input[], int *numStrSegments, int *DC, codeLine data[]);
static reserved * labelHandling(short relevantSegment, char **input[], reserved *headFixed, reserved *headNonFixed, short type, int lineCount, int *error);
static reserved * fetchCommandOrGuidance(reserved *headFixed, short relevantSegment, char **input[]);
static int processCommand(int *IC, short relevantSegment, reserved *label, reserved *tempFixed, reserved *headFixed, codeLine code[], int *numCSVsegments, int lineCount, short *regNum, char **input[], char line[]);
static void codeLabelCompletion(reserved *label, int *IC);
static void dataLabelCompletion(reserved *label, int *DC);
static void codeCommandMaskAndAREhandling(int IC, reserved *tempFixed, codeLine code[], int lineCount, char line[]);
static int codeBinaryCompletion(reserved *tempFixed, reserved *headFixed, int *IC, codeLine code[], char **input[], short *regNum, int lineCount);
static int isAFormOfARegister(char operand[]);
static int processGuidance(reserved *tempFixed, reserved *headNonFixed, reserved *label, short relevantSegment, char **input[], int *numCSVsegments, int *numStrSegments, int *DC, codeLine data[], int lineCount);
static codeLine* arrayMemoryAllocation(int *memCounter, codeLine array[], int *error);
static void codeLineCopier(codeLine src, codeLine dest[], int destIndex);

enum{IMMEDIATE_ADD_SYS, DIRECT_ADD_SYS, RELATIVE_ADD_SYS, DIRECT_REG_ADD_SYS};	/* 4 types of operands' addressing systems */
enum{DESTINATION, SOURCE};

#define MAX_CODE_LINES_PER_INPUT_LINE 3
#define MAX_DATA_LINES_PER_INPUT_LINE 72 /* full 81 chars line with a string with no label and no extra white-space */
