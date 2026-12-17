target:
	frrm	a0
	fsrm	a1
	fsrm	a0, a1
	fsrmi	a0, 1
	fsrmi	1
	frflags	a0
	fsflags	a1
	fsflags	a0, a1
	fsflagsi	a0, 1
	fsflagsi	1
