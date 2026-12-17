#as: -march=rv32i_zfinx_xttfcsr
#source: xttfcsr.s
#objdump: -d

.*:[ 	]+file format .*


Disassembly of section .text:

0+000 <target>:
[ 	]+[0-9a-f]+:[ 	]+00302573[ 	]+frcsr[ 	]+a0
[ 	]+[0-9a-f]+:[ 	]+00359073[ 	]+fscsr[ 	]+a1
[ 	]+[0-9a-f]+:[ 	]+00359573[ 	]+fscsr[ 	]+a0,a1
[ 	]+[0-9a-f]+:[ 	]+00302573[ 	]+frcsr[ 	]+a0
[ 	]+[0-9a-f]+:[ 	]+00351073[ 	]+fscsr[ 	]+a0
[ 	]+[0-9a-f]+:[ 	]+00352073[ 	]+csrs[ 	]+fcsr,a0
[ 	]+[0-9a-f]+:[ 	]+00353073[ 	]+csrc[ 	]+fcsr,a0
[ 	]+[0-9a-f]+:[ 	]+0030d073[ 	]+csrwi[ 	]+fcsr,1
[ 	]+[0-9a-f]+:[ 	]+00359573[ 	]+fscsr[ 	]+a0,a1
