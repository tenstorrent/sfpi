// { dg-do compile }
// { dg-options "-O2 -mcpu=tt-wh -mtt-init-code" }

// The attributes are for functions that return void.

[[gnu::rvtt_init_data]] int counter; // { dg-warning "only applies to functions that return 'void'" }
[[gnu::rvtt_init_data]] int init_value (); // { dg-warning "only applies to functions that return 'void'" }

int
_start ()
{
  return counter;
}
