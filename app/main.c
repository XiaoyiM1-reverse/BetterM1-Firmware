#include <bsp/m1_timer.h>

/* Offline smoke test: prove the SDK is linked without touching hardware. */
volatile uint32_t boot_marker;

int main(void)
{
    boot_marker = m1_timer_elapsed(UINT32_MAX, 0u);
    return 0;
}
