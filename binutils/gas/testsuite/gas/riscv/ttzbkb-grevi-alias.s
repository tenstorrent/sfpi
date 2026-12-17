	.attribute arch, "rv32i2p0_zbb1p0_xttzbkb1p0"

	# grevi 7 is brev8 and grevi 24 is rev8 (with zbb or zbkb)
	grevi	a0, a1, 1
	grevi	a0, a1, 7
	grevi	a0, a1, 8
	grevi	a0, a1, 24
	grevi	a0, a1, 31
	brev8	a0, a1
	rev8	a0, a1
