extern void char_arrays_initializing(char array[], int len);
extern int lineParsing(char **input[],char line[], int lineCount, int *numSpaceSegments, int *numCSVsegments, int *numStrSegments, reserved * headFixed, int *relevantSegment, int runStrFix);
extern reserved* addingReservedObjectToList(reserved *head, short type, char *name);
extern reserved * isRelevantSpaceSegmentReserved(char relevantSegment[], reserved *head);
extern int isFirstSpaceDeliminatedSegmentALabel(char **input[]);
extern void numSegmentsCleaner(int *numSpaceSegments, int *numCSVsegments, int *numStrSegments, char **input[]);
extern reserved* alphbetically_orgenize_reserved_list(reserved *temp, reserved *head, int *error, int lineCount);
extern int isInputLineEmpty(char line[]);
extern int isLineACommentLine(char line[]);
extern int islineTooLong(char line[], int len);

static int isRelevantSegmentMcroOperand(char relevantSegment[]);
static int isEndOfMcro(char segment[]);

#define MACRO "mcro"
#define MCRO_END "mcroend"
#define TINY_RESERVE 2
#define TIMES_TWO 2
#define TIMES_THREE 3
