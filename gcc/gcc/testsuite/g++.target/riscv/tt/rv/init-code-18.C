// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-wh" }

// The function is referred to but never called, so nothing
// initializes the objects.  One error, not one for each object.

[[gnu::rvtt_init_data]] void init_data ();

int counter = 5;
int other = 6;
void (*fp) () = init_data;

int
_start ()
{
  return counter + other;
}

// { dg-error "no call to the 'rvtt_init_data' function was expanded" "" { target *-*-* } 0 }
