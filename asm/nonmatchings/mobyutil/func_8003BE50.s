.set noat      /* allow manual use of $at */
.set noreorder /* don't insert nops after branches */

nonmatching func_8003BE50, 0x4C0

glabel func_8003BE50
    /* 2C650 8003BE50 90FFBD27 */  addiu      $sp, $sp, -0x70
    /* 2C654 8003BE54 6000B6AF */  sw         $s6, 0x60($sp)
    /* 2C658 8003BE58 21B00000 */  addu       $s6, $zero, $zero
    /* 2C65C 8003BE5C 6C00BFAF */  sw         $ra, 0x6C($sp)
    /* 2C660 8003BE60 6800BEAF */  sw         $fp, 0x68($sp)
    /* 2C664 8003BE64 6400B7AF */  sw         $s7, 0x64($sp)
    /* 2C668 8003BE68 5C00B5AF */  sw         $s5, 0x5C($sp)
    /* 2C66C 8003BE6C 5800B4AF */  sw         $s4, 0x58($sp)
    /* 2C670 8003BE70 5400B3AF */  sw         $s3, 0x54($sp)
    /* 2C674 8003BE74 5000B2AF */  sw         $s2, 0x50($sp)
    /* 2C678 8003BE78 4C00B1AF */  sw         $s1, 0x4C($sp)
    /* 2C67C 8003BE7C 4800B0AF */  sw         $s0, 0x48($sp)
    /* 2C680 8003BE80 7000A4AF */  sw         $a0, 0x70($sp)
    /* 2C684 8003BE84 1401C010 */  beqz       $a2, .L8003C2D8
    /* 2C688 8003BE88 2800A6AF */   sw        $a2, 0x28($sp)
    /* 2C68C 8003BE8C 2A10C602 */  slt        $v0, $s6, $a2
    /* 2C690 8003BE90 11014010 */  beqz       $v0, .L8003C2D8
    /* 2C694 8003BE94 21F00000 */   addu      $fp, $zero, $zero
    /* 2C698 8003BE98 21B8A000 */  addu       $s7, $a1, $zero
  .L8003BE9C:
    /* 2C69C 8003BE9C 0000F38E */  lw         $s3, 0x0($s7)
    /* 2C6A0 8003BEA0 00000000 */  nop
    /* 2C6A4 8003BEA4 00006292 */  lbu        $v0, 0x0($s3)
    /* 2C6A8 8003BEA8 00000000 */  nop
    /* 2C6AC 8003BEAC 60004014 */  bnez       $v0, .L8003C030
    /* 2C6B0 8003BEB0 21A80000 */   addu      $s5, $zero, $zero
    /* 2C6B4 8003BEB4 7000A48F */  lw         $a0, 0x70($sp)
    /* 2C6B8 8003BEB8 DB6F000C */  jal        OctDistance
    /* 2C6BC 8003BEBC 04006526 */   addiu     $a1, $s3, 0x4
    /* 2C6C0 8003BEC0 02006386 */  lh         $v1, 0x2($s3)
    /* 2C6C4 8003BEC4 00000000 */  nop
    /* 2C6C8 8003BEC8 2A104300 */  slt        $v0, $v0, $v1
    /* 2C6CC 8003BECC FD004010 */  beqz       $v0, .L8003C2C4
    /* 2C6D0 8003BED0 00000000 */   nop
    /* 2C6D4 8003BED4 01006292 */  lbu        $v0, 0x1($s3)
    /* 2C6D8 8003BED8 00000000 */  nop
    /* 2C6DC 8003BEDC 1F004018 */  blez       $v0, .L8003BF5C
    /* 2C6E0 8003BEE0 21880000 */   addu      $s1, $zero, $zero
    /* 2C6E4 8003BEE4 0C000624 */  addiu      $a2, $zero, 0xC
  .L8003BEE8:
    /* 2C6E8 8003BEE8 21206602 */  addu       $a0, $s3, $a2
    /* 2C6EC 8003BEEC 7000A38F */  lw         $v1, 0x70($sp)
    /* 2C6F0 8003BEF0 0800828C */  lw         $v0, 0x8($a0)
    /* 2C6F4 8003BEF4 0000658C */  lw         $a1, 0x0($v1)
    /* 2C6F8 8003BEF8 00000000 */  nop
    /* 2C6FC 8003BEFC 2328A200 */  subu       $a1, $a1, $v0
    /* 2C700 8003BF00 1000A5AF */  sw         $a1, 0x10($sp)
    /* 2C704 8003BF04 0400638C */  lw         $v1, 0x4($v1)
    /* 2C708 8003BF08 0C00828C */  lw         $v0, 0xC($a0)
    /* 2C70C 8003BF0C 00000000 */  nop
    /* 2C710 8003BF10 23186200 */  subu       $v1, $v1, $v0
    /* 2C714 8003BF14 1400A3AF */  sw         $v1, 0x14($sp)
    /* 2C718 8003BF18 0000828C */  lw         $v0, 0x0($a0)
    /* 2C71C 8003BF1C 00000000 */  nop
    /* 2C720 8003BF20 18004300 */  mult       $v0, $v1
    /* 2C724 8003BF24 12180000 */  mflo       $v1
    /* 2C728 8003BF28 0400828C */  lw         $v0, 0x4($a0)
    /* 2C72C 8003BF2C 00000000 */  nop
    /* 2C730 8003BF30 18004500 */  mult       $v0, $a1
    /* 2C734 8003BF34 12380000 */  mflo       $a3
    /* 2C738 8003BF38 23106700 */  subu       $v0, $v1, $a3
    /* 2C73C 8003BF3C 06004004 */  bltz       $v0, .L8003BF58
    /* 2C740 8003BF40 00000000 */   nop
    /* 2C744 8003BF44 01006292 */  lbu        $v0, 0x1($s3)
    /* 2C748 8003BF48 01003126 */  addiu      $s1, $s1, 0x1
    /* 2C74C 8003BF4C 2A102202 */  slt        $v0, $s1, $v0
    /* 2C750 8003BF50 E5FF4014 */  bnez       $v0, .L8003BEE8
    /* 2C754 8003BF54 1C00C624 */   addiu     $a2, $a2, 0x1C
  .L8003BF58:
    /* 2C758 8003BF58 01006292 */  lbu        $v0, 0x1($s3)
  .L8003BF5C:
    /* 2C75C 8003BF5C 00000000 */  nop
    /* 2C760 8003BF60 D8002216 */  bne        $s1, $v0, .L8003C2C4
    /* 2C764 8003BF64 00000000 */   nop
    /* 2C768 8003BF68 9800143C */  lui        $s4, (0x98967F >> 16)
    /* 2C76C 8003BF6C 7F969436 */  ori        $s4, $s4, (0x98967F & 0xFFFF)
    /* 2C770 8003BF70 D4004010 */  beqz       $v0, .L8003C2C4
    /* 2C774 8003BF74 21880000 */   addu      $s1, $zero, $zero
    /* 2C778 8003BF78 0C001224 */  addiu      $s2, $zero, 0xC
  .L8003BF7C:
    /* 2C77C 8003BF7C 21807202 */  addu       $s0, $s3, $s2
    /* 2C780 8003BF80 7000A68F */  lw         $a2, 0x70($sp)
    /* 2C784 8003BF84 1000058E */  lw         $a1, 0x10($s0)
    /* 2C788 8003BF88 0000C48C */  lw         $a0, 0x0($a2)
    /* 2C78C 8003BF8C 00000000 */  nop
    /* 2C790 8003BF90 1800A400 */  mult       $a1, $a0
    /* 2C794 8003BF94 1400038E */  lw         $v1, 0x14($s0)
    /* 2C798 8003BF98 12380000 */  mflo       $a3
    /* 2C79C 8003BF9C 0400C28C */  lw         $v0, 0x4($a2)
    /* 2C7A0 8003BFA0 00000000 */  nop
    /* 2C7A4 8003BFA4 18006200 */  mult       $v1, $v0
    /* 2C7A8 8003BFA8 1800038E */  lw         $v1, 0x18($s0)
    /* 2C7AC 8003BFAC 12480000 */  mflo       $t1
    /* 2C7B0 8003BFB0 2110E900 */  addu       $v0, $a3, $t1
    /* 2C7B4 8003BFB4 21186200 */  addu       $v1, $v1, $v0
    /* 2C7B8 8003BFB8 831A0300 */  sra        $v1, $v1, 10
    /* 2C7BC 8003BFBC 18006500 */  mult       $v1, $a1
    /* 2C7C0 8003BFC0 12380000 */  mflo       $a3
    /* 2C7C4 8003BFC4 83120700 */  sra        $v0, $a3, 10
    /* 2C7C8 8003BFC8 23208200 */  subu       $a0, $a0, $v0
    /* 2C7CC 8003BFCC 1000A4AF */  sw         $a0, 0x10($sp)
    /* 2C7D0 8003BFD0 1400028E */  lw         $v0, 0x14($s0)
    /* 2C7D4 8003BFD4 00000000 */  nop
    /* 2C7D8 8003BFD8 18006200 */  mult       $v1, $v0
    /* 2C7DC 8003BFDC 7000A527 */  addiu      $a1, $sp, 0x70
    /* 2C7E0 8003BFE0 1000A427 */  addiu      $a0, $sp, 0x10
    /* 2C7E4 8003BFE4 0400C28C */  lw         $v0, 0x4($a2)
    /* 2C7E8 8003BFE8 12180000 */  mflo       $v1
    /* 2C7EC 8003BFEC 831A0300 */  sra        $v1, $v1, 10
    /* 2C7F0 8003BFF0 23104300 */  subu       $v0, $v0, $v1
    /* 2C7F4 8003BFF4 DB6F000C */  jal        OctDistance
    /* 2C7F8 8003BFF8 1400A2AF */   sw        $v0, 0x14($sp)
    /* 2C7FC 8003BFFC 21184000 */  addu       $v1, $v0, $zero
    /* 2C800 8003C000 2A107400 */  slt        $v0, $v1, $s4
    /* 2C804 8003C004 03004010 */  beqz       $v0, .L8003C014
    /* 2C808 8003C008 00000000 */   nop
    /* 2C80C 8003C00C 21B00002 */  addu       $s6, $s0, $zero
    /* 2C810 8003C010 21A06000 */  addu       $s4, $v1, $zero
  .L8003C014:
    /* 2C814 8003C014 01006292 */  lbu        $v0, 0x1($s3)
    /* 2C818 8003C018 01003126 */  addiu      $s1, $s1, 0x1
    /* 2C81C 8003C01C 2A102202 */  slt        $v0, $s1, $v0
    /* 2C820 8003C020 D6FF4014 */  bnez       $v0, .L8003BF7C
    /* 2C824 8003C024 1C005226 */   addiu     $s2, $s2, 0x1C
    /* 2C828 8003C028 B1F00008 */  j          .L8003C2C4
    /* 2C82C 8003C02C 00000000 */   nop
  .L8003C030:
    /* 2C830 8003C030 21A00000 */  addu       $s4, $zero, $zero
    /* 2C834 8003C034 01006292 */  lbu        $v0, 0x1($s3)
    /* 2C838 8003C038 00000000 */  nop
    /* 2C83C 8003C03C A1004018 */  blez       $v0, .L8003C2C4
    /* 2C840 8003C040 21880000 */   addu      $s1, $zero, $zero
    /* 2C844 8003C044 0C001224 */  addiu      $s2, $zero, 0xC
  .L8003C048:
    /* 2C848 8003C048 21807202 */  addu       $s0, $s3, $s2
    /* 2C84C 8003C04C 7000A68F */  lw         $a2, 0x70($sp)
    /* 2C850 8003C050 0800028E */  lw         $v0, 0x8($s0)
    /* 2C854 8003C054 0000C48C */  lw         $a0, 0x0($a2)
    /* 2C858 8003C058 00000000 */  nop
    /* 2C85C 8003C05C 23208200 */  subu       $a0, $a0, $v0
    /* 2C860 8003C060 1000A4AF */  sw         $a0, 0x10($sp)
    /* 2C864 8003C064 0400C38C */  lw         $v1, 0x4($a2)
    /* 2C868 8003C068 0C00028E */  lw         $v0, 0xC($s0)
    /* 2C86C 8003C06C 00000000 */  nop
    /* 2C870 8003C070 23186200 */  subu       $v1, $v1, $v0
    /* 2C874 8003C074 1400A3AF */  sw         $v1, 0x14($sp)
    /* 2C878 8003C078 0000028E */  lw         $v0, 0x0($s0)
    /* 2C87C 8003C07C 00000000 */  nop
    /* 2C880 8003C080 18004300 */  mult       $v0, $v1
    /* 2C884 8003C084 12180000 */  mflo       $v1
    /* 2C888 8003C088 0400028E */  lw         $v0, 0x4($s0)
    /* 2C88C 8003C08C 00000000 */  nop
    /* 2C890 8003C090 18004400 */  mult       $v0, $a0
    /* 2C894 8003C094 12380000 */  mflo       $a3
    /* 2C898 8003C098 23106700 */  subu       $v0, $v1, $a3
    /* 2C89C 8003C09C 83004018 */  blez       $v0, .L8003C2AC
    /* 2C8A0 8003C0A0 00000000 */   nop
    /* 2C8A4 8003C0A4 1000048E */  lw         $a0, 0x10($s0)
    /* 2C8A8 8003C0A8 0000C58C */  lw         $a1, 0x0($a2)
    /* 2C8AC 8003C0AC 00000000 */  nop
    /* 2C8B0 8003C0B0 18008500 */  mult       $a0, $a1
    /* 2C8B4 8003C0B4 1400038E */  lw         $v1, 0x14($s0)
    /* 2C8B8 8003C0B8 12380000 */  mflo       $a3
    /* 2C8BC 8003C0BC 0400C28C */  lw         $v0, 0x4($a2)
    /* 2C8C0 8003C0C0 00000000 */  nop
    /* 2C8C4 8003C0C4 18006200 */  mult       $v1, $v0
    /* 2C8C8 8003C0C8 1800038E */  lw         $v1, 0x18($s0)
    /* 2C8CC 8003C0CC 12480000 */  mflo       $t1
    /* 2C8D0 8003C0D0 2110E900 */  addu       $v0, $a3, $t1
    /* 2C8D4 8003C0D4 21186200 */  addu       $v1, $v1, $v0
    /* 2C8D8 8003C0D8 831A0300 */  sra        $v1, $v1, 10
    /* 2C8DC 8003C0DC 18006400 */  mult       $v1, $a0
    /* 2C8E0 8003C0E0 12380000 */  mflo       $a3
    /* 2C8E4 8003C0E4 83120700 */  sra        $v0, $a3, 10
    /* 2C8E8 8003C0E8 2328A200 */  subu       $a1, $a1, $v0
    /* 2C8EC 8003C0EC 1800A5AF */  sw         $a1, 0x18($sp)
    /* 2C8F0 8003C0F0 1400028E */  lw         $v0, 0x14($s0)
    /* 2C8F4 8003C0F4 00000000 */  nop
    /* 2C8F8 8003C0F8 18006200 */  mult       $v1, $v0
    /* 2C8FC 8003C0FC 0400C38C */  lw         $v1, 0x4($a2)
    /* 2C900 8003C100 12380000 */  mflo       $a3
    /* 2C904 8003C104 83120700 */  sra        $v0, $a3, 10
    /* 2C908 8003C108 23186200 */  subu       $v1, $v1, $v0
    /* 2C90C 8003C10C 1C00A3AF */  sw         $v1, 0x1C($sp)
    /* 2C910 8003C110 0800048E */  lw         $a0, 0x8($s0)
    /* 2C914 8003C114 00000000 */  nop
    /* 2C918 8003C118 2A108500 */  slt        $v0, $a0, $a1
    /* 2C91C 8003C11C 07004010 */  beqz       $v0, .L8003C13C
    /* 2C920 8003C120 2A10A400 */   slt       $v0, $a1, $a0
    /* 2C924 8003C124 0000028E */  lw         $v0, 0x0($s0)
    /* 2C928 8003C128 00000000 */  nop
    /* 2C92C 8003C12C 21108200 */  addu       $v0, $a0, $v0
    /* 2C930 8003C130 2A104500 */  slt        $v0, $v0, $a1
    /* 2C934 8003C134 1D004014 */  bnez       $v0, .L8003C1AC
    /* 2C938 8003C138 2A10A400 */   slt       $v0, $a1, $a0
  .L8003C13C:
    /* 2C93C 8003C13C 07004010 */  beqz       $v0, .L8003C15C
    /* 2C940 8003C140 00000000 */   nop
    /* 2C944 8003C144 0000028E */  lw         $v0, 0x0($s0)
    /* 2C948 8003C148 00000000 */  nop
    /* 2C94C 8003C14C 21108200 */  addu       $v0, $a0, $v0
    /* 2C950 8003C150 2A10A200 */  slt        $v0, $a1, $v0
    /* 2C954 8003C154 14004014 */  bnez       $v0, .L8003C1A8
    /* 2C958 8003C158 00000000 */   nop
  .L8003C15C:
    /* 2C95C 8003C15C 0C00048E */  lw         $a0, 0xC($s0)
    /* 2C960 8003C160 00000000 */  nop
    /* 2C964 8003C164 2A108300 */  slt        $v0, $a0, $v1
    /* 2C968 8003C168 07004010 */  beqz       $v0, .L8003C188
    /* 2C96C 8003C16C 2A106400 */   slt       $v0, $v1, $a0
    /* 2C970 8003C170 0400028E */  lw         $v0, 0x4($s0)
    /* 2C974 8003C174 00000000 */  nop
    /* 2C978 8003C178 21108200 */  addu       $v0, $a0, $v0
    /* 2C97C 8003C17C 2A104300 */  slt        $v0, $v0, $v1
    /* 2C980 8003C180 09004014 */  bnez       $v0, .L8003C1A8
    /* 2C984 8003C184 2A106400 */   slt       $v0, $v1, $a0
  .L8003C188:
    /* 2C988 8003C188 54004010 */  beqz       $v0, .L8003C2DC
    /* 2C98C 8003C18C 21100002 */   addu      $v0, $s0, $zero
    /* 2C990 8003C190 0400028E */  lw         $v0, 0x4($s0)
    /* 2C994 8003C194 00000000 */  nop
    /* 2C998 8003C198 21108200 */  addu       $v0, $a0, $v0
    /* 2C99C 8003C19C 2A106200 */  slt        $v0, $v1, $v0
    /* 2C9A0 8003C1A0 4E004010 */  beqz       $v0, .L8003C2DC
    /* 2C9A4 8003C1A4 21100002 */   addu      $v0, $s0, $zero
  .L8003C1A8:
    /* 2C9A8 8003C1A8 0800048E */  lw         $a0, 0x8($s0)
  .L8003C1AC:
    /* 2C9AC 8003C1AC 0000028E */  lw         $v0, 0x0($s0)
    /* 2C9B0 8003C1B0 21388000 */  addu       $a3, $a0, $zero
    /* 2C9B4 8003C1B4 21188200 */  addu       $v1, $a0, $v0
    /* 2C9B8 8003C1B8 2A106700 */  slt        $v0, $v1, $a3
    /* 2C9BC 8003C1BC 02004010 */  beqz       $v0, .L8003C1C8
    /* 2C9C0 8003C1C0 21288000 */   addu      $a1, $a0, $zero
    /* 2C9C4 8003C1C4 21386000 */  addu       $a3, $v1, $zero
  .L8003C1C8:
    /* 2C9C8 8003C1C8 2A10A300 */  slt        $v0, $a1, $v1
    /* 2C9CC 8003C1CC 02004010 */  beqz       $v0, .L8003C1D8
    /* 2C9D0 8003C1D0 00000000 */   nop
    /* 2C9D4 8003C1D4 21286000 */  addu       $a1, $v1, $zero
  .L8003C1D8:
    /* 2C9D8 8003C1D8 0C00048E */  lw         $a0, 0xC($s0)
    /* 2C9DC 8003C1DC 0400028E */  lw         $v0, 0x4($s0)
    /* 2C9E0 8003C1E0 21308000 */  addu       $a2, $a0, $zero
    /* 2C9E4 8003C1E4 21188200 */  addu       $v1, $a0, $v0
    /* 2C9E8 8003C1E8 2A106600 */  slt        $v0, $v1, $a2
    /* 2C9EC 8003C1EC 02004010 */  beqz       $v0, .L8003C1F8
    /* 2C9F0 8003C1F0 2A108300 */   slt       $v0, $a0, $v1
    /* 2C9F4 8003C1F4 21306000 */  addu       $a2, $v1, $zero
  .L8003C1F8:
    /* 2C9F8 8003C1F8 02004010 */  beqz       $v0, .L8003C204
    /* 2C9FC 8003C1FC 00000000 */   nop
    /* 2CA00 8003C200 21206000 */  addu       $a0, $v1, $zero
  .L8003C204:
    /* 2CA04 8003C204 1800A28F */  lw         $v0, 0x18($sp)
    /* 2CA08 8003C208 1C00A38F */  lw         $v1, 0x1C($sp)
    /* 2CA0C 8003C20C 2000A2AF */  sw         $v0, 0x20($sp)
    /* 2CA10 8003C210 2A10A200 */  slt        $v0, $a1, $v0
    /* 2CA14 8003C214 02004010 */  beqz       $v0, .L8003C220
    /* 2CA18 8003C218 2400A3AF */   sw        $v1, 0x24($sp)
    /* 2CA1C 8003C21C 2000A5AF */  sw         $a1, 0x20($sp)
  .L8003C220:
    /* 2CA20 8003C220 2A108300 */  slt        $v0, $a0, $v1
    /* 2CA24 8003C224 02004010 */  beqz       $v0, .L8003C230
    /* 2CA28 8003C228 00000000 */   nop
    /* 2CA2C 8003C22C 2400A4AF */  sw         $a0, 0x24($sp)
  .L8003C230:
    /* 2CA30 8003C230 2000A28F */  lw         $v0, 0x20($sp)
    /* 2CA34 8003C234 00000000 */  nop
    /* 2CA38 8003C238 2A104700 */  slt        $v0, $v0, $a3
    /* 2CA3C 8003C23C 02004010 */  beqz       $v0, .L8003C248
    /* 2CA40 8003C240 00000000 */   nop
    /* 2CA44 8003C244 2000A7AF */  sw         $a3, 0x20($sp)
  .L8003C248:
    /* 2CA48 8003C248 2400A28F */  lw         $v0, 0x24($sp)
    /* 2CA4C 8003C24C 00000000 */  nop
    /* 2CA50 8003C250 2A104600 */  slt        $v0, $v0, $a2
    /* 2CA54 8003C254 02004010 */  beqz       $v0, .L8003C260
    /* 2CA58 8003C258 00000000 */   nop
    /* 2CA5C 8003C25C 2400A6AF */  sw         $a2, 0x24($sp)
  .L8003C260:
    /* 2CA60 8003C260 7000A58F */  lw         $a1, 0x70($sp)
    /* 2CA64 8003C264 DB6F000C */  jal        OctDistance
    /* 2CA68 8003C268 2000A427 */   addiu     $a0, $sp, 0x20
    /* 2CA6C 8003C26C 2D014228 */  slti       $v0, $v0, 0x12D
    /* 2CA70 8003C270 0F004010 */  beqz       $v0, .L8003C2B0
    /* 2CA74 8003C274 00000000 */   nop
    /* 2CA78 8003C278 01006292 */  lbu        $v0, 0x1($s3)
    /* 2CA7C 8003C27C 00000000 */  nop
    /* 2CA80 8003C280 FFFF4224 */  addiu      $v0, $v0, -0x1
    /* 2CA84 8003C284 03002216 */  bne        $s1, $v0, .L8003C294
    /* 2CA88 8003C288 21B00002 */   addu      $s6, $s0, $zero
    /* 2CA8C 8003C28C 1300A016 */  bnez       $s5, .L8003C2DC
    /* 2CA90 8003C290 2110C002 */   addu      $v0, $s6, $zero
  .L8003C294:
    /* 2CA94 8003C294 11008016 */  bnez       $s4, .L8003C2DC
    /* 2CA98 8003C298 2110C002 */   addu      $v0, $s6, $zero
    /* 2CA9C 8003C29C 04002016 */  bnez       $s1, .L8003C2B0
    /* 2CAA0 8003C2A0 01001424 */   addiu     $s4, $zero, 0x1
    /* 2CAA4 8003C2A4 ACF00008 */  j          .L8003C2B0
    /* 2CAA8 8003C2A8 01001524 */   addiu     $s5, $zero, 0x1
  .L8003C2AC:
    /* 2CAAC 8003C2AC 21A00000 */  addu       $s4, $zero, $zero
  .L8003C2B0:
    /* 2CAB0 8003C2B0 01006292 */  lbu        $v0, 0x1($s3)
    /* 2CAB4 8003C2B4 01003126 */  addiu      $s1, $s1, 0x1
    /* 2CAB8 8003C2B8 2A102202 */  slt        $v0, $s1, $v0
    /* 2CABC 8003C2BC 62FF4014 */  bnez       $v0, .L8003C048
    /* 2CAC0 8003C2C0 1C005226 */   addiu     $s2, $s2, 0x1C
  .L8003C2C4:
    /* 2CAC4 8003C2C4 2800A88F */  lw         $t0, 0x28($sp)
    /* 2CAC8 8003C2C8 0100DE27 */  addiu      $fp, $fp, 0x1
    /* 2CACC 8003C2CC 2A10C803 */  slt        $v0, $fp, $t0
    /* 2CAD0 8003C2D0 F2FE4014 */  bnez       $v0, .L8003BE9C
    /* 2CAD4 8003C2D4 0400F726 */   addiu     $s7, $s7, 0x4
  .L8003C2D8:
    /* 2CAD8 8003C2D8 2110C002 */  addu       $v0, $s6, $zero
  .L8003C2DC:
    /* 2CADC 8003C2DC 6C00BF8F */  lw         $ra, 0x6C($sp)
    /* 2CAE0 8003C2E0 6800BE8F */  lw         $fp, 0x68($sp)
    /* 2CAE4 8003C2E4 6400B78F */  lw         $s7, 0x64($sp)
    /* 2CAE8 8003C2E8 6000B68F */  lw         $s6, 0x60($sp)
    /* 2CAEC 8003C2EC 5C00B58F */  lw         $s5, 0x5C($sp)
    /* 2CAF0 8003C2F0 5800B48F */  lw         $s4, 0x58($sp)
    /* 2CAF4 8003C2F4 5400B38F */  lw         $s3, 0x54($sp)
    /* 2CAF8 8003C2F8 5000B28F */  lw         $s2, 0x50($sp)
    /* 2CAFC 8003C2FC 4C00B18F */  lw         $s1, 0x4C($sp)
    /* 2CB00 8003C300 4800B08F */  lw         $s0, 0x48($sp)
    /* 2CB04 8003C304 7000BD27 */  addiu      $sp, $sp, 0x70
    /* 2CB08 8003C308 0800E003 */  jr         $ra
    /* 2CB0C 8003C30C 00000000 */   nop
endlabel func_8003BE50
