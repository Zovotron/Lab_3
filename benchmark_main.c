#include "benchmark.h"
#include <locale.h>

int main(void)
{
    setlocale(LC_ALL, ".UTF8");

    runBenchmark();

    return 0;
}