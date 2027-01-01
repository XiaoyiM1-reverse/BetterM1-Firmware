#include <stdint.h>

volatile uint32_t boot_cp15[3], previous_fault[4], retention_status;
volatile uint32_t retained[8] __attribute__((section(".retained"),aligned(32)));

static uint32_t ror32(uint32_t v, unsigned n) { return (v>>n)|(v<<(32-n)); }

/* A direct software restart keeps RAM. A new ELF load zeroes the RW tail. */
void boot_diagnostics(void)
{
    uint32_t gen=retained[1], vector=retained[4], lr=retained[5], psr=retained[6];
    int epoch_ok=gen && retained[2]==~gen;
    uint32_t check=~(gen ^ ror32(vector,7) ^ ror32(lr,13) ^ ror32(psr,19));
    if (retained[0]==0x52455431u && epoch_ok && retained[3]==gen &&
        vector>=1 && vector<=7 && retained[7]==check) {
        previous_fault[1]=vector; previous_fault[2]=lr; previous_fault[3]=psr;
        previous_fault[0]=1; retention_status=1;
    } else if (retained[0] || retained[3]) retention_status=2;
    retained[0]=0; retained[3]=0;
    gen=epoch_ok && gen!=UINT32_MAX ? gen+1u : 1u;
    retained[1]=gen; retained[2]=~gen;
}

extern volatile const uint32_t __stack_guard[8];
int firmware_stack_guard_ok(void)
{
    for (unsigned i = 0; i < 8; ++i)
        if (__stack_guard[i] != 0xa6a6a6a6u) return 0;
    return 1;
}
