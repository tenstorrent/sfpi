target:
	csrr	a0, fflags
	csrw	fflags, a0
	csrs	fflags, a0
	csrc	fflags, a0
	csrwi	fflags, 1
	csrsi	fflags, 1
	csrci	fflags, 1
	csrrw	a0, fflags, a1
	csrrs	a0, fflags, a1
	csrrc	a0, fflags, a1
	csrrwi	a0, fflags, 1
	csrrsi	a0, fflags, 1
	csrrci	a0, fflags, 1
	csrr	a0, frm
	csrw	frm, a0
	csrs	frm, a0
	csrc	frm, a0
	csrwi	frm, 1
	csrsi	frm, 1
	csrci	frm, 1
	csrrw	a0, frm, a1
	csrrs	a0, frm, a1
	csrrc	a0, frm, a1
	csrrwi	a0, frm, 1
	csrrsi	a0, frm, 1
	csrrci	a0, frm, 1
	csrr	a0, 1
	csrw	1, a0
	csrs	1, a0
	csrc	1, a0
	csrwi	1, 1
	csrsi	1, 1
	csrci	1, 1
	csrrw	a0, 1, a1
	csrrs	a0, 1, a1
	csrrc	a0, 1, a1
	csrrwi	a0, 1, 1
	csrrsi	a0, 1, 1
	csrrci	a0, 1, 1
	csrr	a0, 2
	csrw	2, a0
	csrs	2, a0
	csrc	2, a0
	csrwi	2, 1
	csrsi	2, 1
	csrci	2, 1
	csrrw	a0, 2, a1
	csrrs	a0, 2, a1
	csrrc	a0, 2, a1
	csrrwi	a0, 2, 1
	csrrsi	a0, 2, 1
	csrrci	a0, 2, 1
