// { dg-options "-mcpu=tt-qsr32-tensix -O2 -fno-exceptions -fno-rtti" }
// { dg-final { check-function-bodies "**" "" } }

// tt-metal #69849: the replay optimization must not form a sequence
// that spans an explicit REPLAY (or the insns it captures), else the
// compiler's capture records the user's REPLAY.

// Like calculate_gelu_appx (Quasar): it records its own 4-insn body
// in replay slots 0-3.
static inline __attribute__((always_inline)) void face ()
{
  auto k = __builtin_rvtt_sfploadi (nullptr, 16128, 0, 0, 0);
  __builtin_rvtt_sfpwritelreg (k, 0);
  auto half = __builtin_rvtt_sfpreadlreg (0);
  auto in = __builtin_rvtt_sfpload (nullptr, 0, 0, 0, 0, 7);
  auto r = __builtin_rvtt_sfpadd (__builtin_rvtt_sfpmul (in, half, 0),
				  __builtin_rvtt_sfplutfp32 (in, 2), 0);
  __builtin_rvtt_sfpwritelreg (r, 1);

  // Record the next 4.
  __builtin_rvtt_ttreplay (nullptr, 0, 4, 0, 0, 0, 1, 0, 0);
  auto half2 = __builtin_rvtt_sfpassign_lv (half, __builtin_rvtt_sfpreadlreg (0));
  auto result = __builtin_rvtt_sfpreadlreg (1);
  auto in2 = __builtin_rvtt_sfpassign_lv
    (in, __builtin_rvtt_sfpload (nullptr, 2, 0, 0, 0, 7));
  __builtin_rvtt_sfpstore (nullptr, result, 0, 0, 0, 0, 7);
  r = __builtin_rvtt_sfpadd (__builtin_rvtt_sfpmul (in2, half2, 0),
			     __builtin_rvtt_sfplutfp32 (in2, 2), 0);
  __builtin_rvtt_sfpwritelreg (r, 1);
  __builtin_rvtt_sfpwritelreg (half2, 0);
  // Replay them.
  __builtin_rvtt_ttreplay (nullptr, 0, 4, 0, 0, 0, 0, 0, 0);

  __builtin_rvtt_sfpstore (nullptr, __builtin_rvtt_sfpreadlreg (1), 0, 0, 0, 0, 7);
}

void two_faces ()
{
  face ();
  face ();
}
/*
**_Z9two_facesv:
**	TTREPLAY	4, 4, 0, 0, 0, 1
**	SFPLOADI	L0, 16128, 0
**	# WRITE L0
**	# READ L0
**	SFPLOAD	L3, 0, 0, 7, 0, 0
**	SFPLUTFP32	L1, 2	# R:L3
**	SFPMAD	L1, L3, L0, L1, 0
**	TTREPLAY	4, 4, 0, 0, 0, 0
**	# WRITE L1
**	TTREPLAY	0, 4, 0, 0, 0, 1
**	# READ L0
**	# READ L1
**	SFPLOAD	L3, 2, 0, 7, 0, 0
**	SFPSTORE	L1, 0, 0, 7, 0, 0
**	SFPLUTFP32	L1, 2	# R:L3
**	SFPMAD	L1, L3, L0, L1, 0
**	# WRITE L1
**	# WRITE L0
**	TTREPLAY	0, 4, 0, 0, 0, 0
**	# READ L1
**	SFPSTORE	L1, 0, 0, 7, 0, 0
**	TTREPLAY	4, 4, 0, 0, 0, 0
**	# WRITE L1
**	TTREPLAY	0, 4, 0, 0, 0, 1
**	# READ L0
**	# READ L1
**	SFPLOAD	L3, 2, 0, 7, 0, 0
**	SFPSTORE	L1, 0, 0, 7, 0, 0
**	SFPLUTFP32	L1, 2	# R:L3
**	SFPMAD	L1, L3, L0, L1, 0
**	# WRITE L1
**	# WRITE L0
**	TTREPLAY	0, 4, 0, 0, 0, 0
**	# READ L1
**	SFPSTORE	L1, 0, 0, 7, 0, 0
**	ret
*/
