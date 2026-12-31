#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define ADDRESSING_SYSTEM_NUM 4

struct reserevedList
{
struct reserevedList *next;
struct reserevedList *previous;
short type;
char *name;
/* command's members */
short operands;
int add_sys_dest[ADDRESSING_SYSTEM_NUM];
int add_sys_src[ADDRESSING_SYSTEM_NUM];
unsigned int commandsMask;
/* mcro's members */
char *replacement;
/* label's members */
int address;
short codeOrData;
/* register's members */
short regNum;
/* extern's members */
short isExtern;
};

typedef struct reserevedList reserved;

enum {COMMAND, LABEL, MCRO, REGISTER, GUIDANCE, EXTERN, ENTRY, DUMMY_TYPE};	/* reserved types */
enum {DEFAULT1, CODE, DATA};	/* for reserved's codeOrData member */
struct assemblyCodeLine
{
char *line;
unsigned int USintToBeTranslatedToBinary;
signed int SintToBeTranslatedToBinary;
short signedOrUnsigned;
short isCompletedOnFirstPass;
int lineCount;
};

typedef struct assemblyCodeLine codeLine;

enum {DEFAULT2, SIGNED, UNSIGNED};	/* for codeLine's signedOrUnsigned member */

/* *** ERRORS LIST *** */
#define ERROR_1 "No command line argument was passed\n"
#define ERROR_2 "An error occourd with the specified file: %s. It either not a file name, or the file doesn't exist\n"
#define ERROR_3 "An error occourd: two consecutive commas in line %d of the original code\n"
#define ERROR_4 "An error occourd: junk chars alongwith mcro command in line %d of the original code\n"
#define ERROR_5 "An error occourd: mcro being recorded has a name already in use in line %d of the original code\n"
#define ERROR_6 "An error occourd: a reference was made in line %d to a non-exsisted register\n"
#define ERROR_7 "An error occourd: input line %d is longer than allowed\n"
#define ERROR_8 "An error occourd: illegal label in line %d\n"
#define ERROR_9 "An error occourd: unrecognized command passed in line %d\n"
#define ERROR_10 "An error occourd: too few arguments were passed in line %d\n"
#define ERROR_11 "An error occourd: too many arguments were passed in line %d\n"
#define ERROR_12 "An error occourd: label used as an operand in line %d was never defined\n"
#define ERROR_13 "An error occourd: a number provided in line %d is supposed to be an integer, but it ain't\n"
#define ERROR_14 "An error occourd: a data entry provided in line %d is supposed to be an integer, but it ain't\n"
#define ERROR_15 "An error occourd: string syntex is faulty. Quation marks are missing in line %d\n"
#define ERROR_16 "An error occourd: string syntex is faulty. Extra quation marks or redundant text past quatation marks in line %d\n"
#define ERROR_17 "An error occourd: addresing system of operand is illegal for command in line %d\n"
#define ERROR_18 "A label before an entry or extern guidance, as the one in line %d, is not allowed and will be ignored\n"
#define ERROR_19 "An error occourd: two labels are using the same symbol. Second instance is in line %d\n"
#define ERROR_20 "An error occourd: failure to reallocate memory"
#define ERROR_21 "An error occourd: in line %d a relative addresing system was used, but with referance to a non-code label, which is not allowed\n"
#define ERROR_22 "An error occourd: an immediate operand in line %d excedes allowed size (1048575 - (-1048576))\n"
#define ERROR_23 "An error occourd: a relative address operand in line %d excedes allowed distance (1048575 - (-1048576))\n"
#define ERROR_24 "An error occourd: a direct address label in line %d was defined in an illegal address\n"
#define ERROR_25 "An error occourd: in line %d a direct addresing system was used, but with referance to a non-data label, which is not allowed\n"
#define ERROR_26 "An error occourd: both extern and entry are reffering to the same label, which is not allowed. Second instance is in line %d\n"
#define ERROR_27 "An error occourd: a label was define in line %d without a command or guidance symbol afterward\n"
#define ERROR_28 "An error occourd: a data entry provided in line %d excedes allowed size (8388607 - (-8388608))\n"

/* *** FILES SUFFIXES LIST *** */
#define DOT_AS ".as"
#define DOT_AM ".am"
#define DOT_OB ".ob"
#define DOT_ENT ".ent"
#define DOT_EXT ".ext"

/* *** FILES' ACCESS MODES LIST *** */
#define READ_MODE "r"
#define APPEND_MODE "w"

/* *** ASCII VALUES LIST  *** */
#define ASCII_VALUE_OF_COLON 58
#define ASCII_VALUE_OF_SPACE 32
#define ASCII_VALUE_OF_COMMA 44
#define ASCII_VALUE_OF_POINT 46
#define ASCII_VALUE_OF_PLUS 43
#define ASCII_VALUE_OF_MINUS 45
#define ASCII_VALUE_OF_NEW_LINE 10
#define ASCII_VALUE_OF_NULL_CHAR 0
#define ASCII_VALUE_OF_QUATIOAN_MARKS 34
#define ASCII_VALUE_OF_AMPERSAND 38
#define ASCII_VALUE_OF_HASHTAG 35
#define ASCII_VALUE_OF_SEMICOLON 59
#define ASCII_VALUE_OF_0 48
#define ASCII_VALUE_OF_r 114


/* *** INPUT LINE SEGMENTS HOLDERS  *** */
#define NUM_SEGMENTS_TYPES 3 /* space spereted segments, comma sepereted segments, and string*/
#define SEGMENT_LEN 33	/* max allowed len for label is 31 chars. to allow colon and one additional char- to enable recognizing too long labels, segment len is set 				to 33  */
#define SPACE_SEPERETED_SEGMENTS_NUM 4
#define CSV_SEGMENTS_NUM 37
#define STR_NUM 1
#define FIRST_SEGMENT 0
#define SECOND_SEGMENT 1
#define THIRD_SEGMENT 2

/* *** OB FILE *** */
#define LINE_COUNTING_STARTING_POINT 100
#define OUTPUT_FILE_4_LEADING_ZEROS "0000"
#define OUTPUT_FILE_3_LEADING_ZEROS "000"
#define OUTPUT_FILE_2_LEADING_ZEROS "00"
#define OUTPUT_FILE_1_LEADING_ZEROS "0"
#define MAX_PRINT_TO_OB_FILE 9
#define MAX_LEADING_ZEROS_NUM 4

/* *** CODE LINE MASKING AND OTHERWISE MANIPULATING *** */
#define ARE_A 4
#define ARE_R 2
#define ARE_E 1
#define NUM_ARE_BITS 3
#define SHIFTING_OPCODE_TO_POSITION 18
#define SHIFTING_SRC_ADD_SYS_TO_POSITION 16
#define SHIFTING_SRC_REG_TO_POSITION 13
#define SHIFTING_DEST_ADD_SYS_TO_POSITION 11
#define SHIFTING_DEST_REG_TO_POSITION 8

/* *** GENERAL *** */

enum {FALSE,TRUE};
#define FILE_NAME_LEN 255 /* Linux's file name length limit */
#define MAXLINE 81
#define DELIMINATOR_SPACE " "
#define DELIMINATOR_COMMA ","
#define DELIMINATOR_QUATION_MARKS "\""
#define WORD_LEN 24
#define CODLINE_SIZE_JUMPS 100
#define LABEL_MAX_LEN 31
#define ARRAY_ADJUSTMENT -1
#define NEW_LINE "\n"
#define DUMMY_ADDRESS 99
#define DUMMY -1
#define MAX_OPERANDS 2
#define MAX_INT_FOR_UNSIGNED_21_BITS 2097151
#define MAX_INT_FOR_SIGNED_21_BITS 1048575
#define MIN_INT_FOR_SIGNED_21_BITS -1048576
#define MAX_INT_FOR_SIGNED_24_BITS 8388607
#define MIN_INT_FOR_SIGNED_24_BITS -8388608
