.set noat      /* allow manual use of $at */
.set noreorder /* don't insert nops after branches */

nonmatching func_titlescreen_and_loading_800739E0, 0x284

glabel func_titlescreen_and_loading_800739E0
    /* 2977C 800739E0 D0FFBD27 */  addiu      $sp, $sp, -0x30
    /* 29780 800739E4 2800B4AF */  sw         $s4, 0x28($sp)
    /* 29784 800739E8 21A08000 */  addu       $s4, $a0, $zero
    /* 29788 800739EC 1800B0AF */  sw         $s0, 0x18($sp)
    /* 2978C 800739F0 21808002 */  addu       $s0, $s4, $zero
    /* 29790 800739F4 2C00BFAF */  sw         $ra, 0x2C($sp)
    /* 29794 800739F8 2400B3AF */  sw         $s3, 0x24($sp)
    /* 29798 800739FC 2000B2AF */  sw         $s2, 0x20($sp)
    /* 2979C 80073A00 1C00B1AF */  sw         $s1, 0x1C($sp)
    /* 297A0 80073A04 0000028E */  lw         $v0, 0x0($s0)
    /* 297A4 80073A08 04001026 */  addiu      $s0, $s0, 0x4
    /* 297A8 80073A0C 40100200 */  sll        $v0, $v0, 1
    /* 297AC 80073A10 0780013C */  lui        $at, %hi(D_80068C54)
    /* 297B0 80073A14 548C22AC */  sw         $v0, %lo(D_80068C54)($at)
    /* 297B4 80073A18 0000038E */  lw         $v1, 0x0($s0)
    /* 297B8 80073A1C 04001026 */  addiu      $s0, $s0, 0x4
    /* 297BC 80073A20 0780013C */  lui        $at, %hi(D_80068C58)
    /* 297C0 80073A24 588C23AC */  sw         $v1, %lo(D_80068C58)($at)
    /* 297C4 80073A28 0000028E */  lw         $v0, 0x0($s0)
    /* 297C8 80073A2C 04001026 */  addiu      $s0, $s0, 0x4
    /* 297CC 80073A30 80180300 */  sll        $v1, $v1, 2
    /* 297D0 80073A34 0780013C */  lui        $at, %hi(D_80068C64)
    /* 297D4 80073A38 648C22AC */  sw         $v0, %lo(D_80068C64)($at)
    /* 297D8 80073A3C 0000078E */  lw         $a3, 0x0($s0)
    /* 297DC 80073A40 04001026 */  addiu      $s0, $s0, 0x4
    /* 297E0 80073A44 0780013C */  lui        $at, %hi(D_80068C68)
    /* 297E4 80073A48 688C27AC */  sw         $a3, %lo(D_80068C68)($at)
    /* 297E8 80073A4C 0000048E */  lw         $a0, 0x0($s0)
    /* 297EC 80073A50 04001026 */  addiu      $s0, $s0, 0x4
    /* 297F0 80073A54 0780013C */  lui        $at, %hi(D_80068C5C)
    /* 297F4 80073A58 5C8C30AC */  sw         $s0, %lo(D_80068C5C)($at)
    /* 297F8 80073A5C 21800302 */  addu       $s0, $s0, $v1
    /* 297FC 80073A60 0780013C */  lui        $at, %hi(D_80068C60)
    /* 29800 80073A64 608C30AC */  sw         $s0, %lo(D_80068C60)($at)
    /* 29804 80073A68 21108702 */  addu       $v0, $s4, $a3
    /* 29808 80073A6C 0780013C */  lui        $at, %hi(D_80068C70)
    /* 2980C 80073A70 708C22AC */  sw         $v0, %lo(D_80068C70)($at)
    /* 29810 80073A74 21104400 */  addu       $v0, $v0, $a0
    /* 29814 80073A78 0780013C */  lui        $at, %hi(D_80068C6C)
    /* 29818 80073A7C 6C8C24AC */  sw         $a0, %lo(D_80068C6C)($at)
    /* 2981C 80073A80 0780013C */  lui        $at, %hi(D_80068C74)
    /* 29820 80073A84 748C22AC */  sw         $v0, %lo(D_80068C74)($at)
    /* 29824 80073A88 1100A010 */  beqz       $a1, .Ltitlescreen_and_loading_80073AD0
    /* 29828 80073A8C 21800302 */   addu      $s0, $s0, $v1
    /* 2982C 80073A90 00088526 */  addiu      $a1, $s4, 0x800
    /* 29830 80073A94 0780023C */  lui        $v0, %hi(D_80068C60)
    /* 29834 80073A98 608C428C */  lw         $v0, %lo(D_80068C60)($v0)
    /* 29838 80073A9C 0780043C */  lui        $a0, %hi(D_800682D8)
    /* 2983C 80073AA0 D882848C */  lw         $a0, %lo(D_800682D8)($a0)
    /* 29840 80073AA4 0000468C */  lw         $a2, 0x0($v0)
    /* 29844 80073AA8 0780023C */  lui        $v0, %hi(D_80068C3C)
    /* 29848 80073AAC 3C8C428C */  lw         $v0, %lo(D_80068C3C)($v0)
    /* 2984C 80073AB0 2130E600 */  addu       $a2, $a3, $a2
    /* 29850 80073AB4 C0100200 */  sll        $v0, $v0, 3
    /* 29854 80073AB8 0680013C */  lui        $at, %hi(wadHeader + 0x300)
    /* 29858 80073ABC 21082200 */  addu       $at, $at, $v0
    /* 2985C 80073AC0 D879278C */  lw         $a3, %lo(wadHeader + 0x300)($at)
    /* 29860 80073AC4 00F8C624 */  addiu      $a2, $a2, -0x800
    /* 29864 80073AC8 044E000C */  jal        func_80013810
    /* 29868 80073ACC 0008E724 */   addiu     $a3, $a3, 0x800
  .Ltitlescreen_and_loading_80073AD0:
    /* 2986C 80073AD0 0000028E */  lw         $v0, 0x0($s0)
    /* 29870 80073AD4 04001026 */  addiu      $s0, $s0, 0x4
    /* 29874 80073AD8 0780133C */  lui        $s3, %hi(D_80068C94)
    /* 29878 80073ADC 948C7326 */  addiu      $s3, $s3, %lo(D_80068C94)
    /* 2987C 80073AE0 0780043C */  lui        $a0, %hi(D_80068C68)
    /* 29880 80073AE4 688C848C */  lw         $a0, %lo(D_80068C68)($a0)
    /* 29884 80073AE8 0780063C */  lui        $a2, %hi(D_80068C64)
    /* 29888 80073AEC 648CC68C */  lw         $a2, %lo(D_80068C64)($a2)
    /* 2988C 80073AF0 21208402 */  addu       $a0, $s4, $a0
    /* 29890 80073AF4 80300600 */  sll        $a2, $a2, 2
    /* 29894 80073AF8 23208600 */  subu       $a0, $a0, $a2
    /* 29898 80073AFC 21108202 */  addu       $v0, $s4, $v0
    /* 2989C 80073B00 0680013C */  lui        $at, %hi(D_80066F14)
    /* 298A0 80073B04 146F22AC */  sw         $v0, %lo(D_80066F14)($at)
    /* 298A4 80073B08 0780013C */  lui        $at, %hi(D_80068C78)
    /* 298A8 80073B0C 788C24AC */  sw         $a0, %lo(D_80068C78)($at)
    /* 298AC 80073B10 036D000C */  jal        func_8001B40C
    /* 298B0 80073B14 21286002 */   addu      $a1, $s3, $zero
    /* 298B4 80073B18 0780023C */  lui        $v0, %hi(D_80068C64)
    /* 298B8 80073B1C 648C428C */  lw         $v0, %lo(D_80068C64)($v0)
    /* 298BC 80073B20 00000000 */  nop
    /* 298C0 80073B24 39004018 */  blez       $v0, .Ltitlescreen_and_loading_80073C0C
    /* 298C4 80073B28 21900000 */   addu      $s2, $zero, $zero
    /* 298C8 80073B2C 21880000 */  addu       $s1, $zero, $zero
  .Ltitlescreen_and_loading_80073B30:
    /* 298CC 80073B30 0000028E */  lw         $v0, 0x0($s0)
    /* 298D0 80073B34 00000000 */  nop
    /* 298D4 80073B38 21208202 */  addu       $a0, $s4, $v0
    /* 298D8 80073B3C 000064AE */  sw         $a0, 0x0($s3)
    /* 298DC 80073B40 0000828C */  lw         $v0, 0x0($a0)
    /* 298E0 80073B44 00000000 */  nop
    /* 298E4 80073B48 06004104 */  bgez       $v0, .Ltitlescreen_and_loading_80073B64
    /* 298E8 80073B4C 04001026 */   addiu     $s0, $s0, 0x4
    /* 298EC 80073B50 21284002 */  addu       $a1, $s2, $zero
    /* 298F0 80073B54 06C0010C */  jal        func_titlescreen_and_loading_80070018
    /* 298F4 80073B58 8080063C */   lui       $a2, (0x80800000 >> 16)
    /* 298F8 80073B5C E6CE0108 */  j          .Ltitlescreen_and_loading_80073B98
    /* 298FC 80073B60 21280000 */   addu      $a1, $zero, $zero
  .Ltitlescreen_and_loading_80073B64:
    /* 29900 80073B64 3400828C */  lw         $v0, 0x34($a0)
    /* 29904 80073B68 00000000 */  nop
    /* 29908 80073B6C 02004010 */  beqz       $v0, .Ltitlescreen_and_loading_80073B78
    /* 2990C 80073B70 21108200 */   addu      $v0, $a0, $v0
    /* 29910 80073B74 340082AC */  sw         $v0, 0x34($a0)
  .Ltitlescreen_and_loading_80073B78:
    /* 29914 80073B78 0000638E */  lw         $v1, 0x0($s3)
    /* 29918 80073B7C 00000000 */  nop
    /* 2991C 80073B80 3800628C */  lw         $v0, 0x38($v1)
    /* 29920 80073B84 00000000 */  nop
    /* 29924 80073B88 02004010 */  beqz       $v0, .Ltitlescreen_and_loading_80073B94
    /* 29928 80073B8C 21106200 */   addu      $v0, $v1, $v0
    /* 2992C 80073B90 380062AC */  sw         $v0, 0x38($v1)
  .Ltitlescreen_and_loading_80073B94:
    /* 29930 80073B94 21280000 */  addu       $a1, $zero, $zero
  .Ltitlescreen_and_loading_80073B98:
    /* 29934 80073B98 0680043C */  lui        $a0, %hi(D_80066F14)
    /* 29938 80073B9C 146F848C */  lw         $a0, %lo(D_80066F14)($a0)
    /* 2993C 80073BA0 58000624 */  addiu      $a2, $zero, 0x58
    /* 29940 80073BA4 F26C000C */  jal        func_8001B3C8
    /* 29944 80073BA8 21209100 */   addu      $a0, $a0, $s1
    /* 29948 80073BAC 20000224 */  addiu      $v0, $zero, 0x20
    /* 2994C 80073BB0 0680033C */  lui        $v1, %hi(D_80066F14)
    /* 29950 80073BB4 146F638C */  lw         $v1, %lo(D_80066F14)($v1)
    /* 29954 80073BB8 04007326 */  addiu      $s3, $s3, 0x4
    /* 29958 80073BBC 21182302 */  addu       $v1, $s1, $v1
    /* 2995C 80073BC0 4C0062A0 */  sb         $v0, 0x4C($v1)
    /* 29960 80073BC4 0680043C */  lui        $a0, %hi(D_80066F14)
    /* 29964 80073BC8 146F848C */  lw         $a0, %lo(D_80066F14)($a0)
    /* 29968 80073BCC 40000224 */  addiu      $v0, $zero, 0x40
    /* 2996C 80073BD0 360072A4 */  sh         $s2, 0x36($v1)
    /* 29970 80073BD4 01005226 */  addiu      $s2, $s2, 0x1
    /* 29974 80073BD8 21202402 */  addu       $a0, $s1, $a0
    /* 29978 80073BDC 4E0082A0 */  sb         $v0, 0x4E($a0)
    /* 2997C 80073BE0 0680033C */  lui        $v1, %hi(D_80066F14)
    /* 29980 80073BE4 146F638C */  lw         $v1, %lo(D_80066F14)($v1)
    /* 29984 80073BE8 FF000224 */  addiu      $v0, $zero, 0xFF
    /* 29988 80073BEC 21182302 */  addu       $v1, $s1, $v1
    /* 2998C 80073BF0 520062A0 */  sb         $v0, 0x52($v1)
    /* 29990 80073BF4 0780023C */  lui        $v0, %hi(D_80068C64)
    /* 29994 80073BF8 648C428C */  lw         $v0, %lo(D_80068C64)($v0)
    /* 29998 80073BFC 00000000 */  nop
    /* 2999C 80073C00 2A104202 */  slt        $v0, $s2, $v0
    /* 299A0 80073C04 CAFF4014 */  bnez       $v0, .Ltitlescreen_and_loading_80073B30
    /* 299A4 80073C08 58003126 */   addiu     $s1, $s1, 0x58
  .Ltitlescreen_and_loading_80073C0C:
    /* 299A8 80073C0C 0780033C */  lui        $v1, %hi(D_80068C64)
    /* 299AC 80073C10 648C638C */  lw         $v1, %lo(D_80068C64)($v1)
    /* 299B0 80073C14 00000000 */  nop
    /* 299B4 80073C18 40100300 */  sll        $v0, $v1, 1
    /* 299B8 80073C1C 21104300 */  addu       $v0, $v0, $v1
    /* 299BC 80073C20 80100200 */  sll        $v0, $v0, 2
    /* 299C0 80073C24 23104300 */  subu       $v0, $v0, $v1
    /* 299C4 80073C28 0680033C */  lui        $v1, %hi(D_80066F14)
    /* 299C8 80073C2C 146F638C */  lw         $v1, %lo(D_80066F14)($v1)
    /* 299CC 80073C30 C0100200 */  sll        $v0, $v0, 3
    /* 299D0 80073C34 21104300 */  addu       $v0, $v0, $v1
    /* 299D4 80073C38 FF000324 */  addiu      $v1, $zero, 0xFF
    /* 299D8 80073C3C 480043A0 */  sb         $v1, 0x48($v0)
    /* 299DC 80073C40 2C00BF8F */  lw         $ra, 0x2C($sp)
    /* 299E0 80073C44 2800B48F */  lw         $s4, 0x28($sp)
    /* 299E4 80073C48 2400B38F */  lw         $s3, 0x24($sp)
    /* 299E8 80073C4C 2000B28F */  lw         $s2, 0x20($sp)
    /* 299EC 80073C50 1C00B18F */  lw         $s1, 0x1C($sp)
    /* 299F0 80073C54 1800B08F */  lw         $s0, 0x18($sp)
    /* 299F4 80073C58 3000BD27 */  addiu      $sp, $sp, 0x30
    /* 299F8 80073C5C 0800E003 */  jr         $ra
    /* 299FC 80073C60 00000000 */   nop
endlabel func_titlescreen_and_loading_800739E0
