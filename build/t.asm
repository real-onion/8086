bits 16 ; 1
mov SI, BX ; 2
mov DH, AL ; 3
mov CL, 12 ; 4
mov CH, -12 ; 5
mov CX, 12 ; 6
mov CX, -12 ; 7
mov DX, 3948 ; 8
mov DX, -3948 ; 9
mov AL, [BX + SI] ; 10
mov BX, [BP + DI] ; 11
mov DX, [BP + 0] ; 12
mov AH, [BX + SI + 4] ; 13
mov AL, [BX + SI + 4999] ; 14
mov [BX + DI], CX ; 15
mov [BP + SI], CL ; 16
mov [BP + 0], CH ; 17
mov AX, [BX + DI-37] ; 18
mov [SI-300], CX ; 19
mov DX, [BX-32] ; 20
mov [BP + DI], BYTE  7 ; 21
mov [DI + 901], WORD  347 ; 22
mov BP, [5] ; 23
mov BX, [3458] ; 24
mov ax, [2555] ; 25
mov ax, [16] ; 26
mov [2554], ax ; 27
mov [15], ax ; 28
push WORD [BP + SI] ; 29
push WORD [3000] ; 30
push WORD [BX + DI - 30] ; 31
push CX ; 32
push AX ; 33
push DX ; 34
push CS ; 35
pop WORD [BP + SI] ; 36
pop WORD [3] ; 37
pop WORD [BX + DI - 3000] ; 38
pop SP ; 39
pop DI ; 40
pop SI ; 41
pop DS ; 42
xchg [BP-1000], AX ; 43
xchg [BX + 50], BP ; 44
xchg ax, AX ; 45
xchg ax, DX ; 46
xchg ax, SP ; 47
xchg ax, SI ; 48
xchg ax, DI ; 49
xchg CX, DX ; 50
xchg SI, CX ; 51
xchg CL, AH ; 52
in al, 200 ; 53
in al, dx ; 54
in ax, dx ; 55
out 44, ax ; 56
out dx, al ; 57
xlat ; 58
lea AX, [BX + DI + 1420] ; 59
lea BX, [BP - 50] ; 60
lea SP, [BP - 1003] ; 61
lea DI, [BX + SI - 7] ; 62
lds AX, [BX + DI + 1420] ; 63
lds BX, [BP - 50] ; 64
lds SP, [BP - 1003] ; 65
lds DI, [BX + SI - 7] ; 66
les AX, [BX + DI + 1420] ; 67
les BX, [BP - 50] ; 68
les SP, [BP - 1003] ; 69
les DI, [BX + SI - 7] ; 70
lahf ; 71
sahf ; 72
pushf ; 73
popf ; 74
add CX, [BP + 0] ; 75
add DX, [BX + SI] ; 76
add [BP + DI + 5000], AH ; 77
add [BX], AL ; 78
add SP, 392 ; 79
add SI, 5 ; 80
add ax, 1000 ; 81
add AH, 30 ; 82
add al, 9 ; 83
add CX, BX ; 84
add CH, AL ; 85
adc CX, [BP + 0] ; 86
adc DX, [BX + SI] ; 87
adc [BP + DI + 5000], AH ; 88
adc [BX], AL ; 89
adc SP, 392 ; 90
adc SI, 5 ; 91
adc ax, 1000 ; 92
adc AH, 30 ; 93
adc al, 9 ; 94
adc CX, BX ; 95
adc CH, AL ; 96
inc AX ; 97
inc CX ; 98
inc DH ; 99
inc AL ; 100
inc AH ; 101
inc SP ; 102
inc DI ; 103
inc BYTE [BP + 1002] ; 104
inc WORD [BX + 39] ; 105
inc BYTE [BX + SI + 5] ; 106
inc WORD [BP + DI - 10044] ; 107
inc WORD [9349] ; 108
inc BYTE [BP + 0] ; 109
aaa ; 110
daa ; 111
sub CX, [BP + 0] ; 112
sub DX, [BX + SI] ; 113
sub [BP + DI + 5000], AH ; 114
sub [BX], AL ; 115
sub SP, 392 ; 116
sub SI, 5 ; 117
sub ax, 1000 ; 118
sub AH, 30 ; 119
sub al, 9 ; 120
sub CX, BX ; 121
sub CH, AL ; 122
sbb CX, [BP + 0] ; 123
sbb DX, [BX + SI] ; 124
sbb [BP + DI + 5000], AH ; 125
sbb [BX], AL ; 126
sbb SP, 392 ; 127
sbb SI, 5 ; 128
sbb ax, 1000 ; 129
sbb AH, 30 ; 130
sbb al, 9 ; 131
sbb CX, BX ; 132
sbb CH, AL ; 133
dec AX ; 134
dec CX ; 135
dec DH ; 136
dec AL ; 137
dec AH ; 138
dec SP ; 139
dec DI ; 140
dec BYTE [BP + 1002] ; 141
dec WORD [BX + 39] ; 142
dec BYTE [BX + SI + 5] ; 143
dec WORD [BP + DI - 10044] ; 144
dec WORD [9349] ; 145
dec BYTE [BP + 0] ; 146
neg AX ; 147
neg CX ; 148
neg DH ; 149
neg AL ; 150
neg AH ; 151
neg SP ; 152
neg DI ; 153
neg BYTE [BP + 1002] ; 154
neg WORD [BX + 39] ; 155
neg BYTE [BX + SI + 5] ; 156
neg WORD [BP + DI - 10044] ; 157
neg WORD [9349] ; 158
neg BYTE [BP + 0] ; 159
cmp BX, CX ; 160
cmp DH, [BP + 390] ; 161
cmp [BP + 2], SI ; 162
cmp BL, 20 ; 163
cmp [BX], BYTE  34 ; 164
cmp ax, 23909 ; 165
aas ; 166
das ; 167
mul AL ; 168
mul CX ; 169
mul WORD [BP + 0] ; 170
mul BYTE [BX + DI + 500] ; 171
imul CH ; 172
imul DX ; 173
imul BYTE [BX] ; 174
imul WORD [9483] ; 175
aam ; 176
div BL ; 177
div SP ; 178
div BYTE [BX + SI + 2990] ; 179
div WORD [BP + DI + 1000] ; 180
idiv AX ; 181
idiv SI ; 182
idiv BYTE [BP + SI] ; 183
idiv WORD [BX + 493] ; 184
aad ; 185
cbw ; 186
cwd ; 187
not AH ; 188
not BL ; 189
not SP ; 190
not SI ; 191
not WORD [BP + 0] ; 192
not BYTE [BP + 9905] ; 193
shl AH, 1 ; 194
shr AX, 1 ; 195
sar BX, 1 ; 196
rol CX, 1 ; 197
ror DH, 1 ; 198
rcl SP, 1 ; 199
rcr BP, 1 ; 200
shl WORD [BP + 5], 1 ; 201
shr BYTE [BX + SI - 199], 1 ; 202
sar BYTE [BX + DI - 300], 1 ; 203
rol WORD [BP + 0], 1 ; 204
ror WORD [4938], 1 ; 205
rcl BYTE [3], 1 ; 206
rcr WORD [BX], 1 ; 207
shl AH, cl ; 208
shr AX, cl ; 209
sar BX, cl ; 210
rol CX, cl ; 211
ror DH, cl ; 212
rcl SP, cl ; 213
rcr BP, cl ; 214
shl WORD [BP + 5], cl ; 215
shr WORD [BX + SI - 199], cl ; 216
sar BYTE [BX + DI - 300], cl ; 217
rol BYTE [BP + 0], cl ; 218
ror BYTE [4938], cl ; 219
rcl BYTE [3], cl ; 220
rcr WORD [BX], cl ; 221
and AL, AH ; 222
and CH, CL ; 223
and BP, SI ; 224
and DI, SP ; 225
and al, 93 ; 226
and ax, 20392 ; 227
and [BP + SI + 10], CH ; 228
and [BX + DI + 1000], DX ; 229
and BX, [BP + 0] ; 230
and CX, [4384] ; 231
and [BP - 39], BYTE  239 ; 232
and [BX + SI - 4332], WORD  10328 ; 233
test BX, CX ; 234
test [BP + 390], DH ; 235
test [BP + 2], SI ; 236
test BL, 20 ; 237
test BYTE [BX], 34 ; 238
test ax, 23909 ; 239
or AL, AH ; 240
or CH, CL ; 241
or BP, SI ; 242
or DI, SP ; 243
or al, 93 ; 244
or ax, 20392 ; 245
or [BP + SI + 10], CH ; 246
or [BX + DI + 1000], DX ; 247
or BX, [BP + 0] ; 248
or CX, [4384] ; 249
or [BP - 39], BYTE  239 ; 250
or [BX + SI - 4332], WORD  10328 ; 251
xor AL, AH ; 252
xor CH, CL ; 253
xor BP, SI ; 254
xor DI, SP ; 255
xor al, 93 ; 256
xor ax, 20392 ; 257
xor [BP + SI + 10], CH ; 258
xor [BX + DI + 1000], DX ; 259
xor BX, [BP + 0] ; 260
xor CX, [4384] ; 261
xor [BP - 39], BYTE  239 ; 262
xor [BX + SI - 4332], WORD  10328 ; 263
rep movsb ; 264
rep cmpsb ; 265
rep scasb ; 266
rep lodsb ; 267
rep movsw ; 268
rep cmpsw ; 269
rep scasw ; 270
rep lodsw ; 271
rep stosb ; 272
rep stosw ; 273
call WORD [39201] ; 274
call WORD [BP - 100] ; 275
call SP ; 276
call AX ; 277
jmp AX ; 278
jmp DI ; 279
jmp WORD [12] ; 280
jmp WORD [4395] ; 281
ret -7 ; 282
ret 500 ; 283
ret ; 284
label1:
je label1 ; 285
jl label1 ; 286
jle label1 ; 287
jb label1 ; 288
jbe label1 ; 289
jp label1 ; 290
jo label1 ; 291
js label1 ; 292
jnz label1 ; 293
jnl label1 ; 294
jnle label1 ; 295
jnb label1 ; 296
jnbe label1 ; 297
jnp label1 ; 298
jno label1 ; 299
jns label1 ; 300
loop label1 ; 301
loopz label1 ; 302
loopnz label1 ; 303
jcxz label1 ; 304
int 13 ; 305
int3 ; 306
into ; 307
iret ; 308
clc ; 309
cmc ; 310
stc ; 311
cld ; 312
std ; 313
cli ; 314
sti ; 315
hlt ; 316
wait ; 317
lock not BYTE [BP + 9905] ; 318
lock xchg [100], AL ; 319
mov AL, CS:[BX + SI] ; 320
mov BX, DS:[BP + DI] ; 321
mov DX, ES:[BP + 0] ; 322
mov AH, SS:[BX + SI + 4] ; 323
and SS:[BP + SI + 10], CH ; 324
or DS:[BX + DI + 1000], DX ; 325
xor BX, ES:[BP + 0] ; 326
cmp CX, ES:[4384] ; 327
test BYTE CS:[BP - 39], 239 ; 328
sbb CS:[BX + SI - 4332], WORD  10328 ; 329
lock not BYTE CS:[BP + 9905] ; 330
call 123:456 ; 331
jmp 789:34 ; 332
mov [BX + SI + 59], ES ; 333
jmp 2620 ; 334
call 11804 ; 335
retf 17556 ; 336
ret 17560 ; 337
retf ; 338
ret ; 339
call WORD [BP + SI - 58] ; 340
call far WORD [BP + SI - 58] ; 341
jmp WORD [DI] ; 342
jmp far WORD [DI] ; 343
jmp 21862:30600 ; 344
