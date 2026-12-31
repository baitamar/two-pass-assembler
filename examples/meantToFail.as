;general stuff, just to start with
mcro start
HELLO: .data 1,2,3
BYE: .string "123"
fff: add #1, r0
.entry fff
mcroend
start
;mcros failures marked as comments, so it will not run as, as it will terminate the program before the more vast options of errors of first and second pass
;two mcros with the same name
;mcro start
;sub #2, r2
;mcroend
;mcro with a name of a command, register, or guidance
;mcro add
;sub #2, r2
;mcroend
;mcro .string
;sub #2, r2
;mcroend
;two consecutive commas (idetifies on preprocess)
;add #1,, r2
;2-operand-commands with incorrect number of operands
mov r1,r2,r3
cmp r1,r2,r3
add r1,r2,r3
sub r1,r2,r3
lea HELLO,r2,r3
mov r1
cmp r1
add r1
sub r1
lea HELLO
;1-operand-commands with incorrect number of operands
clr r4,r5
not r4,r5
inc r4,r5
dec r4,r5
jmp HELLO,BYE
bne HELLO,BYE
jsr HELLO,BYE
red r4,r5
prn r4,r5
clr
not
inc
dec
jmp
bne
jsr
red
prn
;0-operands-commands with incorrect number of operands
rts r6
stop HELLO
; commands with all variations of illegal addressing system of operands
mov &HELLO, r6
mov #1, #2
mov #3, &HELLO
cmp &HELLO, #2
cmp #2, &HELLO
add &HELLO, r7
add #4, #5
add #6, &HELLO
sub &HELLO, r7
sub #4, #5
sub #6, &HELLO
lea #1, HELLO
lea &HELLO, r7
lea r7, r6
lea HELLO, #7
lea BYE, &HELLO
clr #3
clr &BYE
not #3
not &BYE
inc #3
inc &BYE
dec #3
dec &BYE
jmp #1
jmp r1
bne #1
bne r1
jsr #1
jsr r1
red #2
red &BYE
prn &BYE
; too long input line
.string "abcdefghijklmnopqrstuvwxyz0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ012345678"
;lacking of quatation marks
.string abc
;.string "abc 
.string abc"
;additional text past quatation marks
;.string "abc"d
.string "abc"d"
;too long label
;abcdefghijklmnopqrstuvwxyz0123456789: add #1, r2
;label starts with anything but a letter
#label: add #1, r2
1label: add #1, r2
;two identical labels
HELLO: add #1, r2
; using label as an operand, which was never defined
add #1, NEVER_DEFINED
;using a data label as an operand of relative addressing system
;jmp HELLO
;using a code label as an operand of direct addressing system
sub #1, fff
;a label infront of an empty line, or without a command/ guidance
label:
grr: #1,r0
;both an extern and an entry reffer to the same label
;.entry fff
;.extern fff
;an immediate operand excedes allowed size (sign integer using 21 bits)
add #1048576, r3
add #-1048577, r4
;immidiate addresing system with anything other than an integer
;add #one, r2
;add #HELLO, r2
add #1.1, r2 
;.data entry with anything other than an integer
.data one 
.data HELLO 
.data 1.1 
; commas: lack of, abundant of
;add #1,r2,
add #1 r2
;reference to a non-existing register
add #1, r8
add #1, r888888
;unrecognized command
;blah #1, r1
;relative addressing system operand using a data label
jmp &BYE
