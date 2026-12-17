#include <stdio.h>
#include "unity_config.h"

/** @brief Unity hook called before test output starts. */
void unityOutputStart()
{
}

/** @brief Write one Unity output character to stdout. */
void unityOutputChar(char c)
{
    putchar(c);
}

/** @brief Flush buffered Unity output. */
void unityOutputFlush()
{
   fflush(stdout);
}

/** @brief Unity hook called after test output completes. */
void unityOutputComplete()
{
}
