/* The board integration owns device setup and the application lifetime. */
extern int firmware_stack_guard_ok(void);
extern int firmware_run(void);

int main(void)
{
    if (!firmware_stack_guard_ok()) return 16;
    return firmware_run();
}
