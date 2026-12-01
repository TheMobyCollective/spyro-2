.set noat      /* allow manual use of $at */
.set noreorder /* don't insert nops after branches */

nonmatching func_800328E8, 0x1A8

glabel func_800328E8
    /* 230E8 800328E8 B0FFBD27 */  addiu      $sp, $sp, -0x50
    /* 230EC 800328EC 4800B2AF */  sw         $s2, 0x48($sp)
    /* 230F0 800328F0 21908000 */  addu       $s2, $a0, $zero
    /* 230F4 800328F4 4400B1AF */  sw         $s1, 0x44($sp)
    /* 230F8 800328F8 0780113C */  lui        $s1, %hi((g_Spyro + 0x30))
    /* 230FC 800328FC 20A03126 */  addiu      $s1, $s1, %lo((g_Spyro + 0x30))
    /* 23100 80032900 21202002 */  addu       $a0, $s1, $zero
    /* 23104 80032904 4000B0AF */  sw         $s0, 0x40($sp)
    /* 23108 80032908 3000B027 */  addiu      $s0, $sp, 0x30
    /* 2310C 8003290C 21280002 */  addu       $a1, $s0, $zero
    /* 23110 80032910 21300002 */  addu       $a2, $s0, $zero
    /* 23114 80032914 64000224 */  addiu      $v0, $zero, 0x64
    /* 23118 80032918 3000A2AF */  sw         $v0, 0x30($sp)
    /* 2311C 8003291C 40000224 */  addiu      $v0, $zero, 0x40
    /* 23120 80032920 4C00BFAF */  sw         $ra, 0x4C($sp)
    /* 23124 80032924 3400A0AF */  sw         $zero, 0x34($sp)
    /* 23128 80032928 696E000C */  jal        VecRotateByMatrix
    /* 2312C 8003292C 3800A2AF */   sw        $v0, 0x38($sp)
    /* 23130 80032930 21200002 */  addu       $a0, $s0, $zero
    /* 23134 80032934 21280002 */  addu       $a1, $s0, $zero
    /* 23138 80032938 736F000C */  jal        VecAdd
    /* 2313C 8003293C D0FF2626 */   addiu     $a2, $s1, -0x30
    /* 23140 80032940 21200002 */  addu       $a0, $s0, $zero
    /* 23144 80032944 21284002 */  addu       $a1, $s2, $zero
    /* 23148 80032948 806F000C */  jal        VecSub
    /* 2314C 8003294C 21300002 */   addu      $a2, $s0, $zero
    /* 23150 80032950 1000A427 */  addiu      $a0, $sp, 0x10
    /* 23154 80032954 4B6E000C */  jal        TransposeMatrix
    /* 23158 80032958 21282002 */   addu      $a1, $s1, $zero
    /* 2315C 8003295C 1000A427 */  addiu      $a0, $sp, 0x10
    /* 23160 80032960 21280002 */  addu       $a1, $s0, $zero
    /* 23164 80032964 696E000C */  jal        VecRotateByMatrix
    /* 23168 80032968 21300002 */   addu      $a2, $s0, $zero
    /* 2316C 8003296C 21200002 */  addu       $a0, $s0, $zero
    /* 23170 80032970 886E000C */  jal        VecMagnitude
    /* 23174 80032974 21280000 */   addu      $a1, $zero, $zero
    /* 23178 80032978 21204000 */  addu       $a0, $v0, $zero
    /* 2317C 8003297C 3800A58F */  lw         $a1, 0x38($sp)
    /* 23180 80032980 2E6D000C */  jal        Atan2
    /* 23184 80032984 01000624 */   addiu     $a2, $zero, 0x1
    /* 23188 80032988 FF0F4330 */  andi       $v1, $v0, 0xFFF
    /* 2318C 8003298C 01086228 */  slti       $v0, $v1, 0x801
    /* 23190 80032990 0780013C */  lui        $at, %hi((g_Spyro + 0x188))
    /* 23194 80032994 78A123AC */  sw         $v1, %lo((g_Spyro + 0x188))($at)
    /* 23198 80032998 03004014 */  bnez       $v0, .L800329A8
    /* 2319C 8003299C 00F06224 */   addiu     $v0, $v1, -0x1000
    /* 231A0 800329A0 0780013C */  lui        $at, %hi((g_Spyro + 0x188))
    /* 231A4 800329A4 78A122AC */  sw         $v0, %lo((g_Spyro + 0x188))($at)
  .L800329A8:
    /* 231A8 800329A8 0780023C */  lui        $v0, %hi((g_Spyro + 0x188))
    /* 231AC 800329AC 78A1428C */  lw         $v0, %lo((g_Spyro + 0x188))($v0)
    /* 231B0 800329B0 00000000 */  nop
    /* 231B4 800329B4 80FE4228 */  slti       $v0, $v0, -0x180
    /* 231B8 800329B8 03004010 */  beqz       $v0, .L800329C8
    /* 231BC 800329BC 80FE0224 */   addiu     $v0, $zero, -0x180
    /* 231C0 800329C0 0780013C */  lui        $at, %hi((g_Spyro + 0x188))
    /* 231C4 800329C4 78A122AC */  sw         $v0, %lo((g_Spyro + 0x188))($at)
  .L800329C8:
    /* 231C8 800329C8 0780023C */  lui        $v0, %hi((g_Spyro + 0x188))
    /* 231CC 800329CC 78A1428C */  lw         $v0, %lo((g_Spyro + 0x188))($v0)
    /* 231D0 800329D0 00000000 */  nop
    /* 231D4 800329D4 81014228 */  slti       $v0, $v0, 0x181
    /* 231D8 800329D8 03004014 */  bnez       $v0, .L800329E8
    /* 231DC 800329DC 80010224 */   addiu     $v0, $zero, 0x180
    /* 231E0 800329E0 0780013C */  lui        $at, %hi((g_Spyro + 0x188))
    /* 231E4 800329E4 78A122AC */  sw         $v0, %lo((g_Spyro + 0x188))($at)
  .L800329E8:
    /* 231E8 800329E8 3000A48F */  lw         $a0, 0x30($sp)
    /* 231EC 800329EC 3400A58F */  lw         $a1, 0x34($sp)
    /* 231F0 800329F0 2E6D000C */  jal        Atan2
    /* 231F4 800329F4 01000624 */   addiu     $a2, $zero, 0x1
    /* 231F8 800329F8 FF0F4330 */  andi       $v1, $v0, 0xFFF
    /* 231FC 800329FC 01086228 */  slti       $v0, $v1, 0x801
    /* 23200 80032A00 0780013C */  lui        $at, %hi((g_Spyro + 0x18C))
    /* 23204 80032A04 7CA123AC */  sw         $v1, %lo((g_Spyro + 0x18C))($at)
    /* 23208 80032A08 03004014 */  bnez       $v0, .L80032A18
    /* 2320C 80032A0C 00F06224 */   addiu     $v0, $v1, -0x1000
    /* 23210 80032A10 0780013C */  lui        $at, %hi((g_Spyro + 0x18C))
    /* 23214 80032A14 7CA122AC */  sw         $v0, %lo((g_Spyro + 0x18C))($at)
  .L80032A18:
    /* 23218 80032A18 0780023C */  lui        $v0, %hi((g_Spyro + 0x18C))
    /* 2321C 80032A1C 7CA1428C */  lw         $v0, %lo((g_Spyro + 0x18C))($v0)
    /* 23220 80032A20 00000000 */  nop
    /* 23224 80032A24 00FE4228 */  slti       $v0, $v0, -0x200
    /* 23228 80032A28 03004010 */  beqz       $v0, .L80032A38
    /* 2322C 80032A2C 00FE0224 */   addiu     $v0, $zero, -0x200
    /* 23230 80032A30 0780013C */  lui        $at, %hi((g_Spyro + 0x18C))
    /* 23234 80032A34 7CA122AC */  sw         $v0, %lo((g_Spyro + 0x18C))($at)
  .L80032A38:
    /* 23238 80032A38 0780023C */  lui        $v0, %hi((g_Spyro + 0x18C))
    /* 2323C 80032A3C 7CA1428C */  lw         $v0, %lo((g_Spyro + 0x18C))($v0)
    /* 23240 80032A40 00000000 */  nop
    /* 23244 80032A44 01024228 */  slti       $v0, $v0, 0x201
    /* 23248 80032A48 04004014 */  bnez       $v0, .L80032A5C
    /* 2324C 80032A4C 0010033C */   lui       $v1, (0x10000004 >> 16)
    /* 23250 80032A50 00020224 */  addiu      $v0, $zero, 0x200
    /* 23254 80032A54 0780013C */  lui        $at, %hi((g_Spyro + 0x18C))
    /* 23258 80032A58 7CA122AC */  sw         $v0, %lo((g_Spyro + 0x18C))($at)
  .L80032A5C:
    /* 2325C 80032A5C 0780023C */  lui        $v0, %hi((g_Spyro + 0x20C))
    /* 23260 80032A60 FCA1428C */  lw         $v0, %lo((g_Spyro + 0x20C))($v0)
    /* 23264 80032A64 04006334 */  ori        $v1, $v1, (0x10000004 & 0xFFFF)
    /* 23268 80032A68 25104300 */  or         $v0, $v0, $v1
    /* 2326C 80032A6C 0780013C */  lui        $at, %hi((g_Spyro + 0x20C))
    /* 23270 80032A70 FCA122AC */  sw         $v0, %lo((g_Spyro + 0x20C))($at)
    /* 23274 80032A74 4C00BF8F */  lw         $ra, 0x4C($sp)
    /* 23278 80032A78 4800B28F */  lw         $s2, 0x48($sp)
    /* 2327C 80032A7C 4400B18F */  lw         $s1, 0x44($sp)
    /* 23280 80032A80 4000B08F */  lw         $s0, 0x40($sp)
    /* 23284 80032A84 5000BD27 */  addiu      $sp, $sp, 0x50
    /* 23288 80032A88 0800E003 */  jr         $ra
    /* 2328C 80032A8C 00000000 */   nop
endlabel func_800328E8
