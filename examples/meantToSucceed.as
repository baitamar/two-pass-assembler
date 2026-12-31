;general stuff, just to start with
mcro start
HELLO: .data 1,2,3
aaa: .data 17
BYE: .string "123"
fff: add #1, r0
mcroend
start
;label before an entry or an extern will print an error message, but will not raise an error (which will end up in deleting output files).
;labels will not be stored in labels table, so reusing it will not raise an error
labelBeforeAnEntry: .entry fff
labelBeforeAnExtern: .extern grr
;labelBeforeAnEntry: .string "abc"
;80 chars long input string
.string "abcdefghijklmnopqrstuvwxyz0123456789ABCDEFGHIJKLMNOPQSTUVWXYZ01234567"
;37 long data entry
.data 0,1,2,3,4,5,6,7,8,9,0,1,2,3,4,5,6,7,8,9,0,1,2,3,4,5,6,7,8,9,0,1,2,3,4,5,6
;16 commands, each with an appropriate number of arguments, with all variation of allowed addresing system.
;jump commands using both internal and external refferences
;2-operands-commands
mov #1, aaa
mov HELLO,	aaa
mov r0,  aaa
mov #1, r1
mov grr, r1
mov r0,r1
cmp #1,#2
cmp HELLO, #2
cmp r0,#2
cmp #1,aaa
cmp HELLO,aaa
cmp r0,aaa
cmp #1,r3
cmp HELLO,r3
cmp r0,r3
add #1,aaa
add HELLO,aaa
add r0,aaa
add #1,r4
add HELLO,r4
add r0,r4
sub #1,aaa
sub HELLO,aaa
sub r0,aaa
sub #1,r5
sub HELLO,r5
sub r0,r5
lea HELLO,aaa
lea HELLO,r6
;1-operand-commands
clr aaa
clr r0
not aaa
not r1
inc aaa
inc r2
dec aaa
dec r3
jmp &fff
;jmp &grr
jmp aaa
bne &fff
; bne &grr
bne aaa
;jsr &fff
;jsr &grr
jsr aaa
red aaa
red r4
prn #5
prn aaa
prn r5
;0-operands-commands
stop
rts
