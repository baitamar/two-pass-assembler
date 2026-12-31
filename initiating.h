
extern void char_arrays_initializing(char array[], int len);
extern reserved* addingReservedObjectToList(reserved *head, short type, char *name);
extern int calculateCommandMask(int opcode, int funct);
extern void initiating_reserved_non_fixed_words_list(reserved *headNonFixed);
extern void initializeCodeLineArray(codeLine array[], int from, int currentSize);

static void initiating_reserved_fixed_words_list(reserved *headFixed);
static void initiating_input_array(char **input[], char *CSVinput[], char *spaceInput[], char *stringHolder[], char string[], char firstSpaceSegment[], char secondSpaceSegment[], char thirdSpaceSegment[], char forthSpaceSegment[], char firstCSVSegment[], char secondCSVSegment[], char thirdCSVSegment[], char forthCSVSegment[], char fifthCSVSegment[], char sixthCSVSegment[], char seventhCSVSegment[], char eighthCSVSegment[], char ninthCSVSegment[], char tenthCSVSegment[], char eleventhCSVSegment[], char twelfthCSVSegment[], char thirteenthCSVSegment[], char fourteenthCSVSegment[], char fifthteenthCSVSegment[], char sixteenthCSVSegment[], char seventeenthCSVSegment[], char eighteenthCSVSegment[], char nineteenthCSVSegment[], char twentiethCSVSegment[],  char twentyFirstCSVSegment[], char twentySecondCSVSegment[], char twentyThirdCSVSegment[], char twentyFourthCSVSegment[], char twentyFifthCSVSegment[], char twentySixthCSVSegment[], char twentySeventhCSVSegment[], char twentyEighthCSVSegment[], char twentyNinthCSVSegment[], char thirtiethCSVSegment[], char thirtiethFirstCSVSegment[], char thirtiethSecondCSVSegment[], char thirtiethThirdCSVSegment[], char thirtiethFourthCSVSegment[], char thirtiethFifthCSVSegment[], char thirtiethSixthCSVSegment[], char thirtiethSeventhCSVSegment[]);

static void powerOfTwoArray(int *powerOfTwo);
static void initiatingCodeLineArrays(codeLine data[], codeLine code[], int from, int currentSize);


/* *** COMMAND'S OPCODE & FUNCT *** */
#define ADD_OPCODE 2
#define CMP_OPCODE 1
#define LEA_OPCODE 4
#define MOV_OPCODE 0
#define SUB_OPCODE 2
#define BNE_OPCODE 9
#define CLR_OPCODE 5
#define DEC_OPCODE 5
#define INC_OPCODE 5
#define JMP_OPCODE 9
#define JSR_OPCODE 9
#define NOT_OPCODE 5
#define PRN_OPCODE 13
#define RED_OPCODE 12
#define RTS_OPCODE 14
#define STOP_OPCODE 15
#define ADD_FUNCT 1
#define CMP_FUNCT 0
#define LEA_FUNCT 0
#define MOV_FUNCT 0
#define SUB_FUNCT 2
#define BNE_FUNCT 2
#define CLR_FUNCT 1
#define DEC_FUNCT 4
#define INC_FUNCT 3
#define JMP_FUNCT 1
#define JSR_FUNCT 3
#define NOT_FUNCT 2
#define PRN_FUNCT 0
#define RED_FUNCT 0
#define RTS_FUNCT 0
#define STOP_FUNCT 0

/* *** LEGAL ADDRESSING SYSTEMS *** */
#define ADD_FIRST_ADD_SYS_DEST FALSE
#define CMP_FIRST_ADD_SYS_DEST TRUE
#define LEA_FIRST_ADD_SYS_DEST FALSE
#define MOV_FIRST_ADD_SYS_DEST FALSE
#define SUB_FIRST_ADD_SYS_DEST FALSE
#define BNE_FIRST_ADD_SYS_DEST FALSE
#define CLR_FIRST_ADD_SYS_DEST FALSE
#define DEC_FIRST_ADD_SYS_DEST FALSE
#define INC_FIRST_ADD_SYS_DEST FALSE
#define JMP_FIRST_ADD_SYS_DEST FALSE
#define JSR_FIRST_ADD_SYS_DEST FALSE
#define NOT_FIRST_ADD_SYS_DEST FALSE
#define PRN_FIRST_ADD_SYS_DEST TRUE
#define RED_FIRST_ADD_SYS_DEST FALSE
#define RTS_FIRST_ADD_SYS_DEST FALSE
#define STOP_FIRST_ADD_SYS_DEST FALSE

#define ADD_SECOND_ADD_SYS_DEST TRUE
#define CMP_SECOND_ADD_SYS_DEST TRUE
#define LEA_SECOND_ADD_SYS_DEST TRUE
#define MOV_SECOND_ADD_SYS_DEST TRUE
#define SUB_SECOND_ADD_SYS_DEST TRUE
#define BNE_SECOND_ADD_SYS_DEST TRUE
#define CLR_SECOND_ADD_SYS_DEST TRUE
#define DEC_SECOND_ADD_SYS_DEST TRUE
#define INC_SECOND_ADD_SYS_DEST TRUE
#define JMP_SECOND_ADD_SYS_DEST TRUE
#define JSR_SECOND_ADD_SYS_DEST TRUE
#define NOT_SECOND_ADD_SYS_DEST TRUE
#define PRN_SECOND_ADD_SYS_DEST TRUE
#define RED_SECOND_ADD_SYS_DEST TRUE
#define RTS_SECOND_ADD_SYS_DEST FALSE
#define STOP_SECOND_ADD_SYS_DEST FALSE

#define ADD_THIRD_ADD_SYS_DEST FALSE
#define CMP_THIRD_ADD_SYS_DEST FALSE 
#define LEA_THIRD_ADD_SYS_DEST FALSE
#define MOV_THIRD_ADD_SYS_DEST FALSE
#define SUB_THIRD_ADD_SYS_DEST FALSE
#define BNE_THIRD_ADD_SYS_DEST TRUE
#define CLR_THIRD_ADD_SYS_DEST FALSE
#define DEC_THIRD_ADD_SYS_DEST FALSE
#define INC_THIRD_ADD_SYS_DEST FALSE
#define JMP_THIRD_ADD_SYS_DEST TRUE
#define JSR_THIRD_ADD_SYS_DEST TRUE
#define NOT_THIRD_ADD_SYS_DEST FALSE
#define PRN_THIRD_ADD_SYS_DEST FALSE
#define RED_THIRD_ADD_SYS_DEST FALSE
#define RTS_THIRD_ADD_SYS_DEST FALSE
#define STOP_THIRD_ADD_SYS_DEST FALSE

#define ADD_FOURTH_ADD_SYS_DEST TRUE
#define CMP_FOURTH_ADD_SYS_DEST TRUE 
#define LEA_FOURTH_ADD_SYS_DEST TRUE
#define MOV_FOURTH_ADD_SYS_DEST TRUE
#define SUB_FOURTH_ADD_SYS_DEST TRUE
#define BNE_FOURTH_ADD_SYS_DEST FALSE
#define CLR_FOURTH_ADD_SYS_DEST TRUE
#define DEC_FOURTH_ADD_SYS_DEST TRUE
#define INC_FOURTH_ADD_SYS_DEST TRUE
#define JMP_FOURTH_ADD_SYS_DEST FALSE
#define JSR_FOURTH_ADD_SYS_DEST FALSE
#define NOT_FOURTH_ADD_SYS_DEST TRUE
#define PRN_FOURTH_ADD_SYS_DEST TRUE
#define RED_FOURTH_ADD_SYS_DEST TRUE
#define RTS_FOURTH_ADD_SYS_DEST FALSE
#define STOP_FOURTH_ADD_SYS_DEST FALSE

#define ADD_FIRST_ADD_SYS_SRC TRUE
#define CMP_FIRST_ADD_SYS_SRC TRUE
#define LEA_FIRST_ADD_SYS_SRC FALSE
#define MOV_FIRST_ADD_SYS_SRC TRUE
#define SUB_FIRST_ADD_SYS_SRC TRUE
#define BNE_FIRST_ADD_SYS_SRC FALSE
#define CLR_FIRST_ADD_SYS_SRC FALSE
#define DEC_FIRST_ADD_SYS_SRC FALSE
#define INC_FIRST_ADD_SYS_SRC FALSE
#define JMP_FIRST_ADD_SYS_SRC FALSE
#define JSR_FIRST_ADD_SYS_SRC FALSE
#define NOT_FIRST_ADD_SYS_SRC FALSE
#define PRN_FIRST_ADD_SYS_SRC FALSE
#define RED_FIRST_ADD_SYS_SRC FALSE
#define RTS_FIRST_ADD_SYS_SRC FALSE
#define STOP_FIRST_ADD_SYS_SRC FALSE

#define ADD_SECOND_ADD_SYS_SRC TRUE
#define CMP_SECOND_ADD_SYS_SRC TRUE
#define LEA_SECOND_ADD_SYS_SRC TRUE
#define MOV_SECOND_ADD_SYS_SRC TRUE
#define SUB_SECOND_ADD_SYS_SRC TRUE
#define BNE_SECOND_ADD_SYS_SRC FALSE
#define CLR_SECOND_ADD_SYS_SRC FALSE
#define DEC_SECOND_ADD_SYS_SRC FALSE
#define INC_SECOND_ADD_SYS_SRC FALSE
#define JMP_SECOND_ADD_SYS_SRC FALSE
#define JSR_SECOND_ADD_SYS_SRC FALSE
#define NOT_SECOND_ADD_SYS_SRC FALSE
#define PRN_SECOND_ADD_SYS_SRC FALSE
#define RED_SECOND_ADD_SYS_SRC FALSE
#define RTS_SECOND_ADD_SYS_SRC FALSE
#define STOP_SECOND_ADD_SYS_SRC FALSE

#define ADD_THIRD_ADD_SYS_SRC FALSE
#define CMP_THIRD_ADD_SYS_SRC FALSE 
#define LEA_THIRD_ADD_SYS_SRC FALSE
#define MOV_THIRD_ADD_SYS_SRC FALSE
#define SUB_THIRD_ADD_SYS_SRC FALSE 
#define BNE_THIRD_ADD_SYS_SRC FALSE
#define CLR_THIRD_ADD_SYS_SRC FALSE
#define DEC_THIRD_ADD_SYS_SRC FALSE
#define INC_THIRD_ADD_SYS_SRC FALSE
#define JMP_THIRD_ADD_SYS_SRC FALSE
#define JSR_THIRD_ADD_SYS_SRC FALSE
#define NOT_THIRD_ADD_SYS_SRC FALSE
#define PRN_THIRD_ADD_SYS_SRC FALSE
#define RED_THIRD_ADD_SYS_SRC FALSE
#define RTS_THIRD_ADD_SYS_SRC FALSE
#define STOP_THIRD_ADD_SYS_SRC FALSE

#define ADD_FOURTH_ADD_SYS_SRC TRUE
#define CMP_FOURTH_ADD_SYS_SRC TRUE 
#define LEA_FOURTH_ADD_SYS_SRC FALSE
#define MOV_FOURTH_ADD_SYS_SRC TRUE
#define SUB_FOURTH_ADD_SYS_SRC TRUE 
#define BNE_FOURTH_ADD_SYS_SRC FALSE
#define CLR_FOURTH_ADD_SYS_SRC FALSE
#define DEC_FOURTH_ADD_SYS_SRC FALSE
#define INC_FOURTH_ADD_SYS_SRC FALSE
#define JMP_FOURTH_ADD_SYS_SRC FALSE
#define JSR_FOURTH_ADD_SYS_SRC FALSE
#define NOT_FOURTH_ADD_SYS_SRC FALSE
#define PRN_FOURTH_ADD_SYS_SRC FALSE
#define RED_FOURTH_ADD_SYS_SRC FALSE
#define RTS_FOURTH_ADD_SYS_SRC FALSE
#define STOP_FOURTH_ADD_SYS_SRC FALSE

/* *** LENGTH *** */
#define COMMANDS_NUM 16
#define TWO_OPERANDS_COMMANDS_NUM 5
#define ONE_OPERAND_COMMANDS_NUM 9
#define ZERO_OPERANDS_COMMANDS_NUM 2
#define REGISTERS_NUM 8
#define GUIDANCES_NUM 4



