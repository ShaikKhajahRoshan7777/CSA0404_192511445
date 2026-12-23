__attribute__((noinline)) static int f(int x) { __asm__ volatile(""); return x + 1; }
int main(void)
{
    volatile int s = 0;
    for (int i = 0; i < 1000000; i++) s = f(s);
    return 0;
}
