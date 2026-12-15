.set noat      /* allow manual use of $at */
.set noreorder /* don't insert nops after branches */

nonmatching func_80032AB4, 0xE0

glabel func_80032AB4
    /* 232B4 80032AB4 C8FFBD27 */  addiu      $sp, $sp, -0x38
    /* 232B8 80032AB8 1800A427 */  addiu      $a0, $sp, 0x18
    /* 232BC 80032ABC 0780053C */  lui        $a1, %hi(g_Spyro)
    /* 232C0 80032AC0 F09FA524 */  addiu      $a1, $a1, %lo(g_Spyro)
    /* 232C4 80032AC4 3000BFAF */  sw         $ra, 0x30($sp)
    /* 232C8 80032AC8 2C00B1AF */  sw         $s1, 0x2C($sp)
    /* 232CC 80032ACC 6C6F000C */  jal        VecCopy
    /* 232D0 80032AD0 2800B0AF */   sw        $s0, 0x28($sp)
    /* 232D4 80032AD4 1800A427 */  addiu      $a0, $sp, 0x18
    /* 232D8 80032AD8 80000524 */  addiu      $a1, $zero, 0x80
    /* 232DC 80032ADC 01000624 */  addiu      $a2, $zero, 0x1
    /* 232E0 80032AE0 21380000 */  addu       $a3, $zero, $zero
    /* 232E4 80032AE4 2000A28F */  lw         $v0, 0x20($sp)
    /* 232E8 80032AE8 0780033C */  lui        $v1, %hi((g_Spyro + 0x270))
    /* 232EC 80032AEC 60A2638C */  lw         $v1, %lo((g_Spyro + 0x270))($v1)
    /* 232F0 80032AF0 0800113C */  lui        $s1, (0x80000 >> 16)
    /* 232F4 80032AF4 23104300 */  subu       $v0, $v0, $v1
    /* 232F8 80032AF8 2000A2AF */  sw         $v0, 0x20($sp)
    /* 232FC 80032AFC 1000B1AF */  sw         $s1, 0x10($sp)
    /* 23300 80032B00 5701010C */  jal        func_8004055C
    /* 23304 80032B04 1400A0AF */   sw        $zero, 0x14($sp)
    /* 23308 80032B08 1800A427 */  addiu      $a0, $sp, 0x18
    /* 2330C 80032B0C 80000524 */  addiu      $a1, $zero, 0x80
    /* 23310 80032B10 01000624 */  addiu      $a2, $zero, 0x1
    /* 23314 80032B14 21380000 */  addu       $a3, $zero, $zero
    /* 23318 80032B18 1000B1AF */  sw         $s1, 0x10($sp)
    /* 2331C 80032B1C 19F7000C */  jal        func_8003DC64
    /* 23320 80032B20 1400A0AF */   sw        $zero, 0x14($sp)
    /* 23324 80032B24 15004010 */  beqz       $v0, .L80032B7C
    /* 23328 80032B28 00000000 */   nop
    /* 2332C 80032B2C 0780103C */  lui        $s0, %hi(collData + 0x24)
    /* 23330 80032B30 94AB1026 */  addiu      $s0, $s0, %lo(collData + 0x24)
    /* 23334 80032B34 0000048E */  lw         $a0, 0x0($s0)
    /* 23338 80032B38 1EAC000C */  jal        func_8002B078
    /* 2333C 80032B3C 00000000 */   nop
    /* 23340 80032B40 03000324 */  addiu      $v1, $zero, 0x3
    /* 23344 80032B44 0D004314 */  bne        $v0, $v1, .L80032B7C
    /* 23348 80032B48 00000000 */   nop
    /* 2334C 80032B4C 0000028E */  lw         $v0, 0x0($s0)
    /* 23350 80032B50 0680033C */  lui        $v1, %hi(g_Environment+0x14)
    /* 23354 80032B54 E873638C */  lw         $v1, %lo(g_Environment+0x14)($v1)
    /* 23358 80032B58 3F004230 */  andi       $v0, $v0, 0x3F
    /* 2335C 80032B5C 80100200 */  sll        $v0, $v0, 2
    /* 23360 80032B60 21104300 */  addu       $v0, $v0, $v1
    /* 23364 80032B64 0000438C */  lw         $v1, 0x0($v0)
    /* 23368 80032B68 00000000 */  nop
    /* 2336C 80032B6C 0400628C */  lw         $v0, 0x4($v1)
    /* 23370 80032B70 00000000 */  nop
    /* 23374 80032B74 25105100 */  or         $v0, $v0, $s1
    /* 23378 80032B78 040062AC */  sw         $v0, 0x4($v1)
  .L80032B7C:
    /* 2337C 80032B7C 3000BF8F */  lw         $ra, 0x30($sp)
    /* 23380 80032B80 2C00B18F */  lw         $s1, 0x2C($sp)
    /* 23384 80032B84 2800B08F */  lw         $s0, 0x28($sp)
    /* 23388 80032B88 3800BD27 */  addiu      $sp, $sp, 0x38
    /* 2338C 80032B8C 0800E003 */  jr         $ra
    /* 23390 80032B90 00000000 */   nop
endlabel func_80032AB4
