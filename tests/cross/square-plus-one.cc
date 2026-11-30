// A small SFPU kernel: conditional negate, multiply-add, dst_reg stepping.
namespace ckernel { unsigned long *instrn_buffer; }
#include <sfpi.h>
using namespace sfpi;

__attribute__((noinline)) void square_plus_one() {
    vFloat a = dst_reg[0];
    v_if (a < 0.0f) { a = -a; }
    v_endif;
    dst_reg[0] = a * a + 1.0f;
    dst_reg++;
}

int main() {
    for (int i = 0; i < 8; i++)
        square_plus_one();
    return 0;
}
