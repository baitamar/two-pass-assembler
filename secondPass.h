/*
extern void printingIntInBinary(int num, int powerOfTwo[]);
extern void shortenStrings(char line[], char shortLine[], int starting_point);

*/
extern void char_arrays_initializing(char array[], int len);
extern int lineParsing(char **input[],char line[], int lineCount, int *numSpaceSegments, int *numCSVsegments, int *numStrSegments, reserved * headFixed, int *relevantSegment, int runStrFix);
extern reserved * isRelevantSpaceSegmentReserved(char relevantSegment[], reserved *head);
extern void getRidOfLeadingChar(char *original, char *destination);
extern void freeReservedList(reserved *head);
extern reserved* addingReservedObjectToList(reserved *head, short type, char *name);
extern void numSegmentsCleaner(int *numSpaceSegments, int *numCSVsegments, int *numStrSegments, char **input[]);
extern reserved* alphbetically_orgenize_reserved_list(reserved *temp, reserved *head, int *error, int lineCount);
extern reserved* reset_reserved_list_head(reserved *temp);
extern void shortenStrings(char line[], char shortLine[], int startingPoint, int endPoint);

static void printIntInHexadecimal(int num, FILE *fPtrOb);
static void fileLinePrinting(int lineNum, FILE *fPtr);
static char * zerosCalculating(int lineNum, char zeros[]);
static void createEntFile(reserved *headNonFixed, int *entryFlag, char entFileName[]);
static reserved * fixIncompleteCodeLines(codeLine array[], int arrayIndex, char *CSVinput[], reserved *headNonFixed, reserved *headFixed, int *error, int *externFlag, int *entryFlag);
static void leadingZerosForPrintingHexadecimal(int num, char zeros[]);


/* *** LEADING ZEROS FOR PRINTING & RELATING CONSTATNS *** */
#define ONE_ZERO "0"
#define TWO_ZEROS "00"
#define THREE_ZEROS "000"
#define FOUR_ZEROS "0000"
#define FIVE_ZEROS "00000"
#define FOUR_DIGITS 1000
#define FIVE_DIGITS 10000
#define SIX_DIGITS 100000
#define SEVEN_DIGITS 1000000
#define HEXA0x10 16
#define HEXA0x100 256
#define HEXA0x1000 4096
#define HEXA0x10000 65536
#define HEXA0x100000 1048576

/* GENERAL */
#define MAX_PRINT_TO_EXT_FILE 39 /* 31 chars max for label's name, 1 char for space, and max 7 chars for line number*/
#define HEXA_NUM_LEN 7
#define MIN_STR_FOR_NEG_NUM_HEXA 9
