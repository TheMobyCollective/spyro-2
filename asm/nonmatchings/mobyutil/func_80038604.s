.set noat      /* allow manual use of $at */
.set noreorder /* don't insert nops after branches */

nonmatching func_80038604, 0x98

glabel func_80038604
    /* 28E04 80038604 E0FFBD27 */  addiu      $sp, $sp, -0x20
    /* 28E08 80038608 1000B0AF */  sw         $s0, 0x10($sp)
    /* 28E0C 8003860C 0780103C */  lui        $s0, %hi(collData + 0x18)
    /* 28E10 80038610 88AB1026 */  addiu      $s0, $s0, %lo(collData + 0x18)
    /* 28E14 80038614 1800BFAF */  sw         $ra, 0x18($sp)
    /* 28E18 80038618 1400B1AF */  sw         $s1, 0x14($sp)
    /* 28E1C 8003861C 0000028E */  lw         $v0, 0x0($s0)
    /* 28E20 80038620 00000000 */  nop
    /* 28E24 80038624 18004200 */  mult       $v0, $v0
    /* 28E28 80038628 12180000 */  mflo       $v1
    /* 28E2C 8003862C 0780023C */  lui        $v0, %hi(collData + 0x20)
    /* 28E30 80038630 90AB428C */  lw         $v0, %lo(collData + 0x20)($v0)
    /* 28E34 80038634 00000000 */  nop
    /* 28E38 80038638 18004200 */  mult       $v0, $v0
    /* 28E3C 8003863C 21888000 */  addu       $s1, $a0, $zero
    /* 28E40 80038640 12400000 */  mflo       $t0
    /* 28E44 80038644 F06F000C */  jal        SquareRoot0
    /* 28E48 80038648 21206800 */   addu      $a0, $v1, $t0
    /* 28E4C 8003864C 21204000 */  addu       $a0, $v0, $zero
    /* 28E50 80038650 0780053C */  lui        $a1, %hi(collData + 0x1C)
    /* 28E54 80038654 8CABA58C */  lw         $a1, %lo(collData + 0x1C)($a1)
    /* 28E58 80038658 2E6D000C */  jal        Atan2
    /* 28E5C 8003865C 21300000 */   addu      $a2, $zero, $zero
    /* 28E60 80038660 23100200 */  negu       $v0, $v0
    /* 28E64 80038664 000022A2 */  sb         $v0, 0x0($s1)
    /* 28E68 80038668 0780043C */  lui        $a0, %hi(collData + 0x20)
    /* 28E6C 8003866C 90AB848C */  lw         $a0, %lo(collData + 0x20)($a0)
    /* 28E70 80038670 0000058E */  lw         $a1, 0x0($s0)
    /* 28E74 80038674 2E6D000C */  jal        Atan2
    /* 28E78 80038678 21300000 */   addu      $a2, $zero, $zero
    /* 28E7C 8003867C 23100200 */  negu       $v0, $v0
    /* 28E80 80038680 010022A2 */  sb         $v0, 0x1($s1)
    /* 28E84 80038684 1800BF8F */  lw         $ra, 0x18($sp)
    /* 28E88 80038688 1400B18F */  lw         $s1, 0x14($sp)
    /* 28E8C 8003868C 1000B08F */  lw         $s0, 0x10($sp)
    /* 28E90 80038690 2000BD27 */  addiu      $sp, $sp, 0x20
    /* 28E94 80038694 0800E003 */  jr         $ra
    /* 28E98 80038698 00000000 */   nop
endlabel func_80038604
