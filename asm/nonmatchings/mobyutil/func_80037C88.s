.set noat      /* allow manual use of $at */
.set noreorder /* don't insert nops after branches */

nonmatching func_80037C88, 0x120

glabel func_80037C88
    /* 28488 80037C88 D8FFBD27 */  addiu      $sp, $sp, -0x28
    /* 2848C 80037C8C 1400B1AF */  sw         $s1, 0x14($sp)
    /* 28490 80037C90 21888000 */  addu       $s1, $a0, $zero
    /* 28494 80037C94 1000B0AF */  sw         $s0, 0x10($sp)
    /* 28498 80037C98 2180A000 */  addu       $s0, $a1, $zero
    /* 2849C 80037C9C 1C00B3AF */  sw         $s3, 0x1C($sp)
    /* 284A0 80037CA0 2198C000 */  addu       $s3, $a2, $zero
    /* 284A4 80037CA4 2000B4AF */  sw         $s4, 0x20($sp)
    /* 284A8 80037CA8 21A0E000 */  addu       $s4, $a3, $zero
    /* 284AC 80037CAC 0780033C */  lui        $v1, %hi(g_Spyro)
    /* 284B0 80037CB0 F09F638C */  lw         $v1, %lo(g_Spyro)($v1)
    /* 284B4 80037CB4 21300000 */  addu       $a2, $zero, $zero
    /* 284B8 80037CB8 2400BFAF */  sw         $ra, 0x24($sp)
    /* 284BC 80037CBC 1800B2AF */  sw         $s2, 0x18($sp)
    /* 284C0 80037CC0 0C00248E */  lw         $a0, 0xC($s1)
    /* 284C4 80037CC4 0780023C */  lui        $v0, %hi((g_Spyro + 0x4))
    /* 284C8 80037CC8 F49F428C */  lw         $v0, %lo((g_Spyro + 0x4))($v0)
    /* 284CC 80037CCC 1000258E */  lw         $a1, 0x10($s1)
    /* 284D0 80037CD0 23206400 */  subu       $a0, $v1, $a0
    /* 284D4 80037CD4 2E6D000C */  jal        Atan2
    /* 284D8 80037CD8 23284500 */   subu      $a1, $v0, $a1
    /* 284DC 80037CDC 21904000 */  addu       $s2, $v0, $zero
    /* 284E0 80037CE0 46002592 */  lbu        $a1, 0x46($s1)
    /* 284E4 80037CE4 A76F000C */  jal        AngleDistance
    /* 284E8 80037CE8 21204002 */   addu      $a0, $s2, $zero
    /* 284EC 80037CEC 21204000 */  addu       $a0, $v0, $zero
    /* 284F0 80037CF0 0680033C */  lui        $v1, %hi(D_80067018)
    /* 284F4 80037CF4 1870638C */  lw         $v1, %lo(D_80067018)($v1)
    /* 284F8 80037CF8 03000224 */  addiu      $v0, $zero, 0x3
    /* 284FC 80037CFC 04006214 */  bne        $v1, $v0, .L80037D10
    /* 28500 80037D00 04000224 */   addiu     $v0, $zero, 0x4
    /* 28504 80037D04 43101000 */  sra        $v0, $s0, 1
    /* 28508 80037D08 47DF0008 */  j          .L80037D1C
    /* 2850C 80037D0C 21800202 */   addu      $s0, $s0, $v0
  .L80037D10:
    /* 28510 80037D10 03006214 */  bne        $v1, $v0, .L80037D20
    /* 28514 80037D14 2A109000 */   slt       $v0, $a0, $s0
    /* 28518 80037D18 40801000 */  sll        $s0, $s0, 1
  .L80037D1C:
    /* 2851C 80037D1C 2A109000 */  slt        $v0, $a0, $s0
  .L80037D20:
    /* 28520 80037D20 02004010 */  beqz       $v0, .L80037D2C
    /* 28524 80037D24 00000000 */   nop
    /* 28528 80037D28 21808000 */  addu       $s0, $a0, $zero
  .L80037D2C:
    /* 2852C 80037D2C 46002592 */  lbu        $a1, 0x46($s1)
    /* 28530 80037D30 A76F000C */  jal        AngleDistance
    /* 28534 80037D34 21204002 */   addu      $a0, $s2, $zero
    /* 28538 80037D38 2A106202 */  slt        $v0, $s3, $v0
    /* 2853C 80037D3C 09004010 */  beqz       $v0, .L80037D64
    /* 28540 80037D40 21204002 */   addu      $a0, $s2, $zero
    /* 28544 80037D44 21300002 */  addu       $a2, $s0, $zero
    /* 28548 80037D48 43380600 */  sra        $a3, $a2, 1
    /* 2854C 80037D4C 46002592 */  lbu        $a1, 0x46($s1)
    /* 28550 80037D50 C96F000C */  jal        AngleStepTowardsTarget
    /* 28554 80037D54 0100E724 */   addiu     $a3, $a3, 0x1
    /* 28558 80037D58 460022A2 */  sb         $v0, 0x46($s1)
    /* 2855C 80037D5C 61DF0008 */  j          .L80037D84
    /* 28560 80037D60 21100000 */   addu      $v0, $zero, $zero
  .L80037D64:
    /* 28564 80037D64 06008012 */  beqz       $s4, .L80037D80
    /* 28568 80037D68 21300002 */   addu      $a2, $s0, $zero
    /* 2856C 80037D6C 43380600 */  sra        $a3, $a2, 1
    /* 28570 80037D70 46002592 */  lbu        $a1, 0x46($s1)
    /* 28574 80037D74 C96F000C */  jal        AngleStepTowardsTarget
    /* 28578 80037D78 0100E724 */   addiu     $a3, $a3, 0x1
    /* 2857C 80037D7C 460022A2 */  sb         $v0, 0x46($s1)
  .L80037D80:
    /* 28580 80037D80 01000224 */  addiu      $v0, $zero, 0x1
  .L80037D84:
    /* 28584 80037D84 2400BF8F */  lw         $ra, 0x24($sp)
    /* 28588 80037D88 2000B48F */  lw         $s4, 0x20($sp)
    /* 2858C 80037D8C 1C00B38F */  lw         $s3, 0x1C($sp)
    /* 28590 80037D90 1800B28F */  lw         $s2, 0x18($sp)
    /* 28594 80037D94 1400B18F */  lw         $s1, 0x14($sp)
    /* 28598 80037D98 1000B08F */  lw         $s0, 0x10($sp)
    /* 2859C 80037D9C 2800BD27 */  addiu      $sp, $sp, 0x28
    /* 285A0 80037DA0 0800E003 */  jr         $ra
    /* 285A4 80037DA4 00000000 */   nop
endlabel func_80037C88
