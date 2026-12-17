target:
	frcsr	a0
	fscsr	a1
	fscsr	a0, a1
	csrr	a0, fcsr
	csrw	fcsr, a0
	csrs	fcsr, a0
	csrc	fcsr, a0
	csrwi	fcsr, 1
	csrrw	a0, fcsr, a1
